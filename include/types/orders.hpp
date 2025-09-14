#pragma once

#include "price.hpp"
#include <iostream>


namespace l2e {

    /**
     * @brief Represents an order in the order book.
     * 
     * Stores minimal information about an order:
    */
    struct raw_order {
        uint64_t id;
        uint64_t quantity;

        friend std::ostream& operator<<(std::ostream& os, const raw_order& order) {
            os << "{ " << order.id << ", " << order.quantity << " }";
            return os;
        }
    };

   /**
     * @brief Full internal representation of an order used by the engine.
     * @note [TODO] To be incremented.
     * 
     * This struct stores all the data needed order processing:
     * - Unique order identifier
     * - Quantity remaining
     * - Price level
     * - Creation Timestamp
     * - Status flag
     * 
     * @tparam PRICE_PRECISION Precision of the price representation (default 100)
    */
    template<uint64_t PRICE_PRECISION = 100>
    struct engine_order {
        uint64_t id;                       
        uint64_t quantity;                 
        price<PRICE_PRECISION> price; 
        uint64_t timestamp;               
        bool active = true;
    };

}