#include "circular_buffer.hpp"

namespace gume{

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline void circular_buffer<T, MAX_CAPACITY, PRIORITY>::pop_front() {
        if(!this->empty()) {
            this->front().~T();
            ++begin;
        }
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline void circular_buffer<T, MAX_CAPACITY, PRIORITY>::pop_back() {
        if(!this->empty()) {
            this->front().~T();
            --end;
        }
    }

    template <typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline bool circular_buffer<T, MAX_CAPACITY, PRIORITY>::grow_front(int64_t n) {
        if constexpr (!std::is_trivially_destructible_v<T>) {
            while((!this->full() || PRIORITY == PRIORITY_LEVEL::FRONT) && n--){
                data[--begin].~T();
                if(size() >= MAX_CAPACITY){
                    data[--end].~T();
                }
            }
            return n == -1;
        }

        if( (MAX_CAPACITY - size() - 1) >= n) {
            begin -= n;
            return true;
        } else if(PRIORITY == PRIORITY_LEVEL::FRONT) {
            begin -= n;
            end -= n;
            return true;
        } else {
            return false;
        }
    }

    template <typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline bool circular_buffer<T, MAX_CAPACITY, PRIORITY>::grow_back(int64_t n) {
        if constexpr (!std::is_trivially_destructible_v<T>) {
            while((!this->full() || PRIORITY == PRIORITY_LEVEL::BACK) && n--){
                data[end++].~T();
                if(size() >= MAX_CAPACITY){
                    data[begin++].~T();
                }
            }
            return n == -1;
        }



        if( (MAX_CAPACITY - size() - 1) >= n) {
            end += n;
            return true;
        } else if(PRIORITY == PRIORITY_LEVEL::BACK) {
            end += n;
            begin += n;
            return true;
        }else {
            return false;
        }
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    template<typename U>
    requires std::same_as<std::decay_t<U>, std::decay_t<T>>
    inline void circular_buffer<T, MAX_CAPACITY, PRIORITY>::push_back(U&& obj) {
        if(!this->full() || PRIORITY == PRIORITY_LEVEL::BACK) {
            data[end++] = std::forward<U>(obj);
        }
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    template<typename U>
    requires std::same_as<std::decay_t<U>, std::decay_t<T>>
    inline void circular_buffer<T, MAX_CAPACITY, PRIORITY>::push_front(U&& obj) {
        if(!this->full() || PRIORITY == PRIORITY_LEVEL::FRONT) {
            data[++begin] = std::forward<U>(obj);
        }
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline T& circular_buffer<T, MAX_CAPACITY, PRIORITY>::front() {
        return data[begin];
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline T& circular_buffer<T, MAX_CAPACITY, PRIORITY>::back() {
        return data[end.sub(1)];
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline bool circular_buffer<T, MAX_CAPACITY, PRIORITY>::empty() const{
        return end == begin;
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline bool circular_buffer<T, MAX_CAPACITY, PRIORITY>::full() const {
        return end.add(1) == begin;
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline void circular_buffer<T, MAX_CAPACITY, PRIORITY>::clear() {

        if constexpr (!std::is_trivially_destructible_v<T>) {
            while (!empty()) {
                data[begin++].~T();
            }
        }
        
        begin   = {0};
        end     = {0};
    }

    template<typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline uint64_t circular_buffer<T, MAX_CAPACITY, PRIORITY>::size() const{
        return end.sub(begin);
    }

    template <typename T, std::size_t MAX_CAPACITY, PRIORITY_LEVEL PRIORITY>
    inline T &circular_buffer<T, MAX_CAPACITY, PRIORITY>::operator[](uint32_t index)
    {
        return data[begin.add(index)];
    }
}