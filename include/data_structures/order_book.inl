#include "order_book.hpp"

namespace l2e {

    inline bool order_book::push_ask(const price<100> &tick, const raw_order &order)
    {
        if(!bids.empty() && tick <= bids.get_top_price()) {
            return match_ask(tick, order);
        }
        return asks.push_order(std::forward<const price<100>&>(tick), std::forward<const raw_order&>(order));
    }

    inline bool order_book::push_bid(const price<100> &tick, const raw_order &order)
    {
        if(!asks.empty() && tick >= asks.get_top_price()) {
            return match_bid(tick, order);
        }
        return bids.push_order(std::forward<const price<100>&>(tick), std::forward<const raw_order&>(order));
    }

    inline bool order_book::push_market_ask(const price<100> &tick, const raw_order &order)
    {
        if(!bids.empty() && tick <= bids.get_top_price()) {
            return match_ask(tick, order);
        }
        market_asks.push_front(std::forward<const raw_order&>(order));
        return true;
    }

    inline bool order_book::push_market_bid(const price<100> &tick, const raw_order &order)
    {
        // [TODO] to be done
        return false;
    }

    inline bool order_book::match_ask(const price<100> &tick, const raw_order &order)
    {
        // [TODO] to be done
        return false;
    }

    inline bool order_book::match_bid(const price<100> &tick, const raw_order &order)
    {
        // [TODO] to be done
        return false;
    }

    inline constexpr price<100> order_book::spread() const
    {
        return asks.get_top_price() - bids.get_top_price();
    }

}