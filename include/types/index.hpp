#pragma once

#include <cstdint>

namespace l2e{

    /**
     * @brief Index type optimized for circular buffers.
     * 
     * The type used for indices depends on `MAX_CAPACITY`:
     * - `uint8_t` if MAX_CAPACITY <= 256
     * - `uint16_t` if MAX_CAPACITY <= 65536
     * - `uint32_t` otherwise
     * 
     * Design notes:
     * - `OPTIMIZED` is true when MAX_CAPACITY is 256 or 65536,
     *   allowing very fast modulo operations using uint8/uint16 arithmetic.
     * - `POWER_OF_TWO` is true when MAX_CAPACITY is a power of two,
     *   allowing bitmasking instead of modulo for any power-of-two size.
     * - Using a small underlying type reduces memory footprint in large arrays
     *   and improves cache efficiency.
     * 
     * @tparam MAX_CAPACITY Maximum size of the circular buffer.
    */
    template<uint64_t MAX_CAPACITY>
    struct index {
        using type = std::conditional_t<
            (MAX_CAPACITY <= 256), uint8_t,
            std::conditional_t<(MAX_CAPACITY <= 65536), uint16_t, uint32_t>
        >;

        static constexpr bool OPTIMIZED     = (MAX_CAPACITY == 256 || MAX_CAPACITY == 65536);
        static constexpr bool POWER_OF_TWO  = (MAX_CAPACITY && ((MAX_CAPACITY & (MAX_CAPACITY-1)) == 0));

        type value = 0;

        constexpr index& operator++() noexcept {
            if constexpr(OPTIMIZED)         ++value;
            else if constexpr(POWER_OF_TWO) value = (++value) & (MAX_CAPACITY - 1);
            else                            value = (++value) % MAX_CAPACITY;
            return *this;
        }

        constexpr index operator++(int) noexcept {
            index tmp = *this;
            if constexpr(OPTIMIZED)         ++(*this);
            else if constexpr(POWER_OF_TWO) (this->value) = (++(*this)) & (MAX_CAPACITY - 1);
            else                            (this->value) = (++(*this)) % MAX_CAPACITY;
            return tmp;
        }

        constexpr index& operator--() noexcept {
            if constexpr(OPTIMIZED)         --value;
            else if constexpr(POWER_OF_TWO) value = (--value) & (MAX_CAPACITY - 1);
            else                            value = (--value) % MAX_CAPACITY;
            return *this;
        }

        constexpr index operator--(int) noexcept {
            index tmp = *this;
            if constexpr(OPTIMIZED)         --(*this);
            else if constexpr(POWER_OF_TWO) (this->value) = (--(*this)) & (MAX_CAPACITY - 1);
            else                            (this->value) = (--(*this)) % MAX_CAPACITY;
            return tmp;
        }

        constexpr index& operator+=(type n) noexcept {
            value += n;
            if constexpr(!OPTIMIZED && POWER_OF_TWO)    value &= (MAX_CAPACITY - 1);
            else if constexpr(!OPTIMIZED)               value %= MAX_CAPACITY;
            return *this;
        }

        constexpr index& operator-=(type n) noexcept {
            value -= n;
            if constexpr(!OPTIMIZED && POWER_OF_TWO)    value &= (MAX_CAPACITY - 1);
            else if constexpr(!OPTIMIZED)               value %= MAX_CAPACITY;
            return *this;
        }

        constexpr index add(type n) const noexcept {
            index tmp = *this;
            tmp += n;
            return tmp;
        }

        constexpr index sub(type n) const noexcept {
            index tmp = *this;
            tmp -= n;
            return tmp;
        }

        constexpr operator type() const noexcept { return value; }
    };
}