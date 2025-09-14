#pragma once

#include <cstdint>
#include <iomanip>

namespace l2e{

    /**
     * @brief Represents a price as an integer tick for fast computations.
     * 
     * Stores the price internally as a discrete tick value, allowing precise
     * and fast arithmetic for order book operations.
     * 
     * Template parameter `PRICE_PRECISION` defines the granularity of the price.
     * For example, PRICE_PRECISION = 100 means each tick represents 0.01 in actual price units.
     * 
     * @tparam PRICE_PRECISION Granularity of each tick (default 100)
    */
    template <uint64_t PRICE_PRECISION = 100>
    struct price {
        uint64_t tick;

        price() = default;
        explicit price(double p): tick(static_cast<uint64_t>(p * PRICE_PRECISION)) {}

        explicit constexpr operator double() const noexcept {
            return static_cast<double>(tick) / static_cast<double>(PRICE_PRECISION);
        }

        constexpr price& operator+=(const price& other) noexcept {
            tick += other.tick;
            return *this;
        }
        constexpr price& operator-=(const price& other) noexcept {
            tick -= other.tick;
            return *this;
        }

        constexpr price& operator++() noexcept {
            ++tick;
            return *this;
        }

        constexpr price operator++(int) noexcept {
            price tmp = *this;
            ++tick;
            return tmp;
        }

        constexpr price& operator--() noexcept {
            --tick;
            return *this;
        }

        constexpr price operator--(int) noexcept {
            price tmp = *this;
            --tick;
            return tmp;
        }

        friend constexpr price operator+(price lhs, const price& rhs) noexcept {
            lhs += rhs;
            return lhs;
        }
        friend constexpr price operator-(price lhs, const price& rhs) noexcept {
            lhs -= rhs;
            return lhs;
        }

        friend constexpr price operator+(price lhs, const double& rhs) noexcept {
            lhs.tick += static_cast<uint64_t>(rhs * PRICE_PRECISION);
            return lhs;
        }
        friend constexpr price operator-(price lhs, const double& rhs) noexcept {
            lhs.tick -= static_cast<uint64_t>(rhs * PRICE_PRECISION);
            return lhs;
        }

        friend constexpr price operator*(price lhs, uint64_t factor) noexcept {
            lhs.tick *= factor;
            return lhs;
        }
        friend constexpr price operator/(price lhs, uint64_t divisor) noexcept {
            lhs.tick /= divisor;
            return lhs;
        }

        friend constexpr bool operator==(const price& a, const price& b) noexcept {
            return a.tick == b.tick;
        }
        friend constexpr bool operator!=(const price& a, const price& b) noexcept {
            return a.tick != b.tick;
        }
        friend constexpr bool operator<(const price& a, const price& b) noexcept {
            return a.tick < b.tick;
        }
        friend constexpr bool operator>(const price& a, const price& b) noexcept {
            return a.tick > b.tick;
        }
        friend constexpr bool operator<=(const price& a, const price& b) noexcept {
            return a.tick <= b.tick;
        }
        friend constexpr bool operator>=(const price& a, const price& b) noexcept {
            return a.tick >= b.tick;
        }

        friend std::ostream& operator<<(std::ostream& os, const price& t) {
            os << std::fixed << std::setprecision(static_cast<int>(std::log10(PRICE_PRECISION)))
            << static_cast<double>(t);
            return os;
        }
    };

}