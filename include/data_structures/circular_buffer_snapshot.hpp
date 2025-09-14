#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <utility>

#include "circular_buffer.hpp"

#include <iostream>


namespace l2e{

    enum class OP : bool {PUSH, POP};
    /**
     * @brief Circular buffer with snapshot/log capability.
     *
     * This class extends @c circular_buffer by keeping a log of recent updates
     * and optionally applying updates only if they fall within a timestamp margin.
     *
     * @tparam T Element type.
     * @tparam MAX_CAPACITY Maximum number of elements in the buffer.
     * @tparam TIMESTAMP_MARGIN Timestamp margin for applying updates.
     *        - If -1, the log feature is disabled and all updates are applied immediately.
     *        - If >=0, updates are kept in the log and applied only if timestamp <= cur_time + TIMESTAMP_MARGIN.
     *
     * @note The log keeps the latest non-applied updates to the buffer.
     *       This allows replaying missed updates or recovering the buffer to a consistent state.
    */
    template<typename T, std::size_t MAX_CAPACITY = 256, int64_t TIMESTAMP_MARGIN = -1>
    class circular_buffer_snapshot: public circular_buffer<T, MAX_CAPACITY> {

        uint64_t cur_time    = 0;
        circular_buffer<std::tuple<uint64_t, OP, std::optional<T>>, 256, PRIORITY_LEVEL::BACK> log;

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