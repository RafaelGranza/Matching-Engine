#pragma once

#include "tick_ladder.hpp"

namespace gume {

    // [TODO] deal with erasing order
    // [TODO] add templates
    class order_book {
        tick_ladder<> asks;
        tick_ladder<256, 100, 256, -1, std::greater<tick_price<100>>> bids;
        circular_buffer<book_order, 128> market_asks, market_bids;
        
    public:
        bool bids_snapshot(std::vector<std::pair<tick_price<100>, std::vector<book_order>>> snapshot);
        bool asks_snapshot(std::vector<std::pair<tick_price<100>, std::vector<book_order>>> snapshot);
        
        bool push_ask(const tick_price<100>& tick, const book_order& order);
        bool push_bid(const tick_price<100>& tick, const book_order& order);
        
        // [TODO] esses pushes de mercado e acertar os livros de venda
        bool push_market_ask(const tick_price<100>& tick, const book_order& order);
        bool push_market_bid(const tick_price<100>& tick, const book_order& order);

        bool match_ask(const tick_price<100>& tick, const book_order& order);
        bool match_bid(const tick_price<100>& tick, const book_order& order);

        constexpr tick_price<100> spread() const;

        friend std::ostream& operator<<(std::ostream& os, order_book& tl) {
            os << "ASKS:" << std::endl << tl.asks << std::endl << "BIDS:" << std::endl << tl.bids;
            return os;
        }
        
    };
    
}

#include "order_book.inl"
