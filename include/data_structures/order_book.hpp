#pragma once

#include "price_ladder.hpp"

namespace l2e {

    /**
     * @brief A single symbol order book for managing bids and asks.
     * 
     * The order_book stores orders in two ladders:
     * - `asks`: ascending price ladder
     * - `bids`: descending price ladder
     * 
     * Market orders are kept separately in `market_asks` and `market_bids`.
     * 
     * Design notes:
     * - Each ladder is a `price_ladder` of `raw_order` snapshots, allowing fast
     *   access to price levels and order queues.
     * - Market orders are stored in small circular buffers for immediate execution.
     * - Spread can be computed as the difference between the top bid and ask.
     * - [TODO] Add templates for more flexibility.
     * - [TODO] Handling order erasure.
     * - [TODO] Integrating market order pushes with book updates.
    */
    class order_book {
        price_ladder<> asks;
        price_ladder<256, 100, 256, -1, std::greater<price<100>>> bids;
        circular_buffer<raw_order, 128> market_asks, market_bids;
        
    public:
        bool bids_snapshot(std::vector<std::pair<price<100>, std::vector<raw_order>>> snapshot);
        bool asks_snapshot(std::vector<std::pair<price<100>, std::vector<raw_order>>> snapshot);
        
        bool push_ask(const price<100>& tick, const raw_order& order);
        bool push_bid(const price<100>& tick, const raw_order& order);
        
        // [TODO] esses pushes de mercado e acertar os livros de venda
        bool push_market_ask(const price<100>& tick, const raw_order& order);
        bool push_market_bid(const price<100>& tick, const raw_order& order);

        bool match_ask(const price<100>& tick, const raw_order& order);
        bool match_bid(const price<100>& tick, const raw_order& order);

        constexpr price<100> spread() const;

        friend std::ostream& operator<<(std::ostream& os, order_book& tl) {
            os << "ASKS:" << std::endl << tl.asks << std::endl << "BIDS:" << std::endl << tl.bids;
            return os;
        }
        
    };
    
}

#include "order_book.inl"
