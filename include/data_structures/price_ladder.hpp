#pragma once

#include "circular_buffer.hpp"
#include "circular_buffer_snapshot.hpp"
#include "../types/price.hpp"
#include "../types/orders.hpp"

#include <iostream>

namespace l2e{

    /**
     * @brief Helper to determine comparison direction.
     * 
     * Maps `std::less` to +1 and `std::greater` to -1.
     * Useful for generic code that depends on sorting direction.
     * 
     * @tparam COMPARE Comparator type.
    */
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

    /**
     * @brief Ladder structure to organize raw orders by tick price.
     * 
     * This ladder stores a snapshot of raw orders (id + quantity) at each price level.
     * 
     * Design notes:
     * - The ladder is implemented as a continuous array (`circular_buffer`) of ticks.
     * - [TODO] A `bitset` (`usage_mask`) is used to quickly find the next occupied price level,
     *   avoiding iteration over empty ticks.
     * - Snapshots of orders per tick are kept in `circular_buffer_snapshot`, optionally
     *   using `TIMESTAMP_MARGIN` to take care of network hickups.
     * 
     * This design is optimized for HFT-style order books, minimizing memory allocation
     * and branch mispredictions.
     * 
     * @tparam LADDER_SIZE Number of price levels in the ladder.
     * @tparam PRICE_PRECISION Price granularity.
     * @tparam TICK_QUEUE_SIZE Maximum number of orders per price.
     * @tparam TIMESTAMP_MARGIN Optional timestamp margin for snapshots (-1 disables logging).
     * @tparam COMPARE Comparator to define ascending or descending price order.
    */
    template<
                uint64_t LADDER_SIZE        = 256, 
                uint64_t PRICE_PRECISION     = 100,
                uint64_t TICK_QUEUE_SIZE    = 256,
                int64_t  TIMESTAMP_MARGIN   = -1,
                typename COMPARE            = std::less<price<PRICE_PRECISION>>
            >
    class price_ladder {
        circular_buffer<circular_buffer_snapshot<raw_order, TICK_QUEUE_SIZE, TIMESTAMP_MARGIN>, LADDER_SIZE, PRIORITY_LEVEL::FRONT> ladder;
        price<PRICE_PRECISION> top_price = price<PRICE_PRECISION>(0);
        std::bitset<LADDER_SIZE> usage_mask = {0};

        inline int64_t price_to_index(const price<PRICE_PRECISION>& price) const {
            return static_cast<int64_t>(price.tick - top_price.tick) * compare_direction<COMPARE>::direction;
        }
 
        bool grow_to_fit_tick(const price<PRICE_PRECISION>& price) {
            if(ladder.empty()) top_price = price;

            int64_t const index         = price_to_index(price);
            int64_t const ladder_size   = ladder.size();

            if(index < 0) {                
                ladder.grow_front(-index);
                usage_mask >>= index;
                top_price= price;
                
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

        bool push_order(const price<PRICE_PRECISION>& price, const raw_order& order) {
            if(grow_to_fit_tick(price)) {
                auto index = price_to_index(price);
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

        bool snapshot(const price<PRICE_PRECISION>& price, const std::vector<raw_order>& snapshot) {
            if(grow_to_fit_tick(price)) {
                auto index = price_to_index(price);
                ladder[index].recover_from_snapshot(snapshot, 0);
                usage_mask.set(index, !ladder[index].empty());
                return true;
            }

            return false;
        }

        inline price<PRICE_PRECISION> get_top_price() const {
            return top_price;
        }

        inline bool empty() const {
            return ladder.empty();
        }

        friend std::ostream& operator<<(std::ostream& os, price_ladder& tl) {
            price<PRICE_PRECISION> price = tl.get_top_price();
            
            for(uint64_t idx = 0; idx < tl.ladder.size(); idx++){
                os << price << ": " << tl.ladder[idx] << std::endl;

                if constexpr(compare_direction<COMPARE>::direction == 1){
                    price++;
                } else {
                    price--;
                }

            }
            return os;
        }

    };
}