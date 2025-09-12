#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <utility>

#include "circular_buffer.hpp"

#include <iostream>


namespace gume{

    enum class OP : bool {PUSH, POP};
    //  [TODO] REMOVE LOG IF TIMESTAMP_MARGIN == -1;
    template<typename T, std::size_t MAX_CAPACITY = 256, int64_t TIMESTAMP_MARGIN = -1>
    class circular_buffer_snapshot: public circular_buffer<T, MAX_CAPACITY> {

        uint64_t cur_time    = 0;
        circular_buffer<std::tuple<uint64_t, OP, std::optional<T>>, 256> log;

        inline bool inside_timestamp_range(uint64_t const timestamp) const{
            if constexpr (TIMESTAMP_MARGIN == -1) return true;
            return timestamp <= TIMESTAMP_MARGIN + cur_time;
        }
    
    public:
    
        circular_buffer_snapshot() = default;
        explicit inline circular_buffer_snapshot(uint64_t timestamp): cur_time(timestamp){};

        template<typename U, bool LOG = true>
        requires std::same_as<std::decay_t<U>, std::decay_t<T>>
        void push(U&& obj,  uint64_t timestamp);
        
        template<bool LOG = true>
        void pop(uint64_t timestamp);
        
        void recover_from_snapshot(const std::vector<T>& snapshot, uint64_t timestamp);        
    };
}

#include "circular_buffer_snapshot.inl"