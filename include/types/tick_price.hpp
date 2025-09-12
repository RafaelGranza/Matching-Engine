#pragma once

#include <cstdint>
#include <iomanip>

namespace gume{

    template <uint64_t TICK_PRECISION = 100>
    struct tick_price {
        uint64_t tick;

        tick_price() = default;
        explicit tick_price(double p): tick(static_cast<uint64_t>(p * TICK_PRECISION)) {}

        constexpr double price() const noexcept {
            return static_cast<double>(*this);
        }

        explicit constexpr operator double() const noexcept {
            return static_cast<double>(tick) / static_cast<double>(TICK_PRECISION);
        }

        constexpr tick_price& operator+=(const tick_price& other) noexcept {
            tick += other.tick;
            return *this;
        }
        constexpr tick_price& operator-=(const tick_price& other) noexcept {
            tick -= other.tick;
            return *this;
        }

        friend constexpr tick_price operator+(tick_price lhs, const tick_price& rhs) noexcept {
            lhs += rhs;
            return lhs;
        }
        friend constexpr tick_price operator-(tick_price lhs, const tick_price& rhs) noexcept {
            lhs -= rhs;
            return lhs;
        }

        friend constexpr tick_price operator+(tick_price lhs, const double& rhs) noexcept {
            lhs.tick += static_cast<uint64_t>(rhs * TICK_PRECISION);
            return lhs;
        }
        friend constexpr tick_price operator-(tick_price lhs, const double& rhs) noexcept {
            lhs.tick -= static_cast<uint64_t>(rhs * TICK_PRECISION);
            return lhs;
        }

        friend constexpr tick_price operator*(tick_price lhs, uint64_t factor) noexcept {
            lhs.tick *= factor;
            return lhs;
        }
        friend constexpr tick_price operator/(tick_price lhs, uint64_t divisor) noexcept {
            lhs.tick /= divisor;
            return lhs;
        }

        friend constexpr bool operator==(const tick_price& a, const tick_price& b) noexcept {
            return a.tick == b.tick;
        }
        friend constexpr bool operator!=(const tick_price& a, const tick_price& b) noexcept {
            return a.tick != b.tick;
        }
        friend constexpr bool operator<(const tick_price& a, const tick_price& b) noexcept {
            return a.tick < b.tick;
        }
        friend constexpr bool operator>(const tick_price& a, const tick_price& b) noexcept {
            return a.tick > b.tick;
        }
        friend constexpr bool operator<=(const tick_price& a, const tick_price& b) noexcept {
            return a.tick <= b.tick;
        }
        friend constexpr bool operator>=(const tick_price& a, const tick_price& b) noexcept {
            return a.tick >= b.tick;
        }

        friend std::ostream& operator<<(std::ostream& os, const tick_price& t) {
            os << std::fixed << std::setprecision(static_cast<int>(std::log10(TICK_PRECISION)))
            << static_cast<double>(t);
            return os;
        }
    };

}