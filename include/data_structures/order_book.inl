#include "order_book.hpp"

namespace gume {

    inline bool order_book::push_ask(const tick_price<100> &tick, const book_order &order)
    {
        if(!bids.empty() && tick <= bids.top_price()) {
            return match_ask(tick, order);
        }
        return asks.push_order(std::forward<const tick_price<100>&>(tick), std::forward<const book_order&>(order));
    }

    inline bool order_book::push_bid(const tick_price<100> &tick, const book_order &order)
    {
        if(!asks.empty() && tick >= asks.top_price()) {
            return match_bid(tick, order);
        }
        return bids.push_order(std::forward<const tick_price<100>&>(tick), std::forward<const book_order&>(order));
    }

    inline bool order_book::push_market_ask(const tick_price<100> &tick, const book_order &order)
    {
        if(!bids.empty() && tick <= bids.top_price()) {
            return match_ask(tick, order);
        }
        market_asks.push_front(std::forward<const book_order&>(order));
        return true;
    }

    inline bool order_book::push_market_bid(const tick_price<100> &tick, const book_order &order)
    {
        // [TODO] to be done
        return false;
    }

    inline bool order_book::match_ask(const tick_price<100> &tick, const book_order &order)
    {
        // [TODO] to be done
        return false;
    }

    inline bool order_book::match_bid(const tick_price<100> &tick, const book_order &order)
    {
        // [TODO] to be done
        return false;
    }

    inline constexpr tick_price<100> order_book::spread() const
    {
        return asks.top_price() - bids.top_price();
    }

}