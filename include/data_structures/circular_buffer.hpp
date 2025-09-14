#pragma once

#include <cstdint>
#include <optional>
#include <type_traits>
#include <concepts>
#include <iostream>
#include <initializer_list>

#include <types/index.hpp>


namespace l2e{

    /**
     * @brief Priority level for insertions in the circular buffer in case the buffer is full.
    */
    enum class PRIORITY_LEVEL: uint8_t { 
        NONE,   ///< No special priority, when the buffer is full it does not insert other elements.
        FRONT,  ///< Always insert at the front, overwritten the back element when the buffer is full.
        BACK    ///< Always insert at the back, overwritten the front element when the buffer is full.
    };

    /**
     * @brief Fixed-capacity circular buffer.
     *
     * This data structure provides O(1) push/pop operations at both ends,
     * using modular arithmetic over a bounded array.
     *
     * @tparam T Element type.
     * @tparam MAX_CAPACITY Maximum number of elements that can be stored.
     * @tparam PRIORITY Priority policy for insertion (front/back/none).
     *
     * @note The @c index type is heavily optimized for certain powers of two:
     *       - For 2^8 and 2^16, it uses uint8_t and uint16_t internally,
     *         avoiding any arithmetic overhead.
     *       - For other powers of two, it performs modulo operations using bit shifts.
     *       - For arbitrary sizes of @c MAX_CAPACITY, it falls back to the standard modulo.
    */
    template<
                typename T, 
                std::size_t MAX_CAPACITY = 256, 
                PRIORITY_LEVEL PRIORITY = PRIORITY_LEVEL::NONE
            >
    class circular_buffer{
    protected:
    
        index<MAX_CAPACITY> begin   = {0};
        index<MAX_CAPACITY> end     = {0};

        T data[MAX_CAPACITY];
    
    public:

        circular_buffer() = default;

        circular_buffer(std::initializer_list<T> init) {
            for (auto&& v : init) push(std::move(v));
        }

        circular_buffer(const circular_buffer& other) = delete;
        circular_buffer(circular_buffer&& other) = delete;
        circular_buffer& operator =(const circular_buffer& other) = delete;
        circular_buffer& operator =(circular_buffer&& other) = delete;        

        ~circular_buffer() noexcept {
            clear();
        }
        
        template<typename U>
        requires std::same_as<std::decay_t<U>, std::decay_t<T>>
        void push_back(U&& obj);
        template<typename U>
        requires std::same_as<std::decay_t<U>, std::decay_t<T>>
        void push_front(U&& obj);

        void pop_front();
        void pop_back();

        bool grow_front(int64_t n);
        bool grow_back(int64_t n);
        
        T& front();
        T& back();
        bool empty() const;
        bool full() const;
        void clear();
        uint64_t size() const;

        T& operator[](uint32_t index);

        friend std::ostream& operator<<(std::ostream& os, circular_buffer& cb) {
            os << "[ ";
            for(index<MAX_CAPACITY> idx = cb.begin; idx != cb.end; idx++ ) {
                os << cb.data[idx] << " ";    
            }
            os << "]";
            return os;
        }
    };

}

#include "circular_buffer.inl"