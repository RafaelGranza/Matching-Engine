#pragma once

#include "tick_price.hpp"
#include <iostream>


namespace gume {

    struct book_order {
        uint64_t id;
        uint64_t quantity;

        friend std::ostream& operator<<(std::ostream& os, const book_order& bo) {
            os << "{ " << bo.id << ", " << bo.quantity << " }";
            return os;
        }
    };

    struct engine_order {
        uint64_t id;
        uint64_t quantity;
    };

}