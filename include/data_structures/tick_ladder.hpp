#pragma once

#include "circular_buffer.hpp"
#include "circular_buffer_snapshot.hpp"
#include "../types/tick_price.hpp"
#include "../types/orders.hpp"

#include <iostream>

namespace gume{

    template<typename COMPARE>
    struct compare_direction;

    template<typename T>
    struct compare_direction<std::less<T>> {
        static constexpr int direction = +1;
    };

    template<typename T>
    struct compare_direction<std::greater<T>> {
        static constexpr int direction = -1;
    };

    // [TODO] REMOVE SEG FAULT WHEN BUILDING WITH LADDER_SIZE = 1024
    template<
                uint64_t LADDER_SIZE        = 256, 
                uint64_t TICK_PRECISION     = 100,
                uint64_t TICK_QUEUE_SIZE    = 256,
                int64_t  TIMESTAMP_MARGIN   = -1,
                typename COMPARE            = std::less<tick_price<TICK_PRECISION>>
            >
    class tick_ladder {
        circular_buffer<circular_buffer_snapshot<book_order, TICK_QUEUE_SIZE, TIMESTAMP_MARGIN>, LADDER_SIZE, PRIORITY_LEVEL::FRONT> ladder;
        tick_price<TICK_PRECISION> top_tick = tick_price<TICK_PRECISION>(0);
        std::bitset<LADDER_SIZE> usage_mask = {0};

        inline int64_t tick_to_index(const tick_price<TICK_PRECISION>& tick) const {
            return static_cast<int64_t>(tick.tick - top_tick.tick) * compare_direction<COMPARE>::direction;
        }
 
        bool grow_to_fit_tick(const tick_price<TICK_PRECISION>& tick) {
            if(ladder.empty()) top_tick = tick;

            int64_t const index         = tick_to_index(tick);
            int64_t const ladder_size   = ladder.size();

            if(index < 0) {                
                ladder.grow_front(-index);
                usage_mask >>= index;
                top_tick = tick;
                
            } else if (index >= ladder_size) {                
                if(ladder.grow_back(index-ladder_size + 1)) {
                    usage_mask <<= index-ladder_size + 1;
                } else {
                    return false;
                }

            }

            return true;
        }

    public:

        bool push_order(const tick_price<TICK_PRECISION>& tick, const book_order& order) {
            if(grow_to_fit_tick(tick)) {
                auto index = tick_to_index(tick);
                // [TODO] move order
                ladder[index].push(order, 0);
                usage_mask.set(index, true);
                return true;
            }

            return false;
        }

        uint64_t pop_order(uint64_t quantity) {
            uint64_t filled = 0;

            while(quantity && !ladder.empty()) {
                
                auto level = ladder.front();
                while(quantity && !level.empty()) {
                    auto& order = level.front();
                    uint64_t take = std::min(order.quantity, quantity);

                    quantity        -= take;
                    order.quantity  -= take;
                    filled          += take;

                    if(!quantity) {
                        // [TODO] Alert an order was completed!
                        level.pop();
                    }
                }

                // [TODO] remove in O(1)-ish
                while(!ladder.empty() && ladder.front().empty()) {
                    ladder.pop();
                    usage_mask <<= 1;
                }
            }

            return filled;
        }

        bool snapshot(const tick_price<TICK_PRECISION>& tick, const std::vector<book_order>& snapshot) {
            if(grow_to_fit_tick(tick)) {
                auto index = tick_to_index(tick);
                ladder[index].recover_from_snapshot(snapshot, 0);
                usage_mask.set(index, !ladder[index].empty());
                return true;
            }

            return false;
        }

        inline tick_price<TICK_PRECISION> top_price() const {
            return top_tick;
        }

        inline bool empty() const {
            return ladder.empty();
        }

        friend std::ostream& operator<<(std::ostream& os, tick_ladder& tl) {
            
            tick_price<TICK_PRECISION> price = tl.top_price();

            // [TODO] Corrigir, parece que o begin ta crescendo pro lado errado???
            for(uint64_t idx = 0; idx < tl.ladder.size(); idx++){
                os << price << ": " << tl.ladder[idx] << std::endl;
                price += tick_price<TICK_PRECISION>(0.01) *compare_direction<COMPARE>::direction;
            }
            return os;
        }

    };
}