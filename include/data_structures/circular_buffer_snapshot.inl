
#include "circular_buffer_snapshot.hpp"

namespace gume{

    template<typename T, std::size_t MAX_CAPACITY, int64_t TIMESTAMP_MARGIN>
    template<bool LOG>
    inline void circular_buffer_snapshot<T, MAX_CAPACITY, TIMESTAMP_MARGIN>::pop(uint64_t timestamp) {
        if constexpr (LOG && TIMESTAMP_MARGIN != -1) {
            if(inside_timestamp_range(timestamp)) {
                this->cur_time = timestamp;
                this->pop<false>(0);
            } else {
                log.push_back(std::tuple<uint64_t, OP, std::optional<T>>(timestamp, OP::POP, std::nullopt));
            }
        } else {
            this->circular_buffer<T, MAX_CAPACITY>::pop_front();
        }
    }

    template<typename T, std::size_t MAX_CAPACITY, int64_t TIMESTAMP_MARGIN>
    template<typename U, bool LOG>
    requires std::same_as<std::decay_t<U>, std::decay_t<T>>
    inline void circular_buffer_snapshot<T, MAX_CAPACITY,TIMESTAMP_MARGIN>::push(U&& obj, uint64_t timestamp) {
        if constexpr (LOG && TIMESTAMP_MARGIN != -1) {
            if(inside_timestamp_range(timestamp)) {
                this->cur_time = timestamp;
                this->push<U, false>(std::forward<U>(obj), 0);
            } else {
                log.push_back(std::tuple<uint64_t, OP, std::optional<T>>(timestamp, OP::PUSH, std::move(obj)));
            }
        } else {
            this->circular_buffer<T, MAX_CAPACITY>::push_back(std::forward<U>(obj));
        }
    }

    template<typename T, std::size_t MAX_CAPACITY, int64_t TIMESTAMP_MARGIN>
    inline void circular_buffer_snapshot<T, MAX_CAPACITY, TIMESTAMP_MARGIN>::recover_from_snapshot(const std::vector<T>& snapshot, uint64_t timestamp)
    {

        // clear
        this->clear();
        
        // Apply snapshot
        for(const auto& obj: snapshot){
            this->push<decltype(obj), false>(obj, 0);
        }
        this->cur_time = timestamp;

        if constexpr(TIMESTAMP_MARGIN != -1) {
            // remove operations from log
            while(!log.empty() && std::get<0>(log.front().value()) <= this->cur_time) {
                log.pop_front();
            }
    
            // apply from log
            while(!log.empty() && inside_timestamp_range(std::get<0>(log.front().value()))) {
                const auto [time, op, target] = log.front().value();
                if(op == OP::POP) {
                    this->pop<false>(0);
                } else {
                    this->push<decltype(*target), false>(*target, 0);
                }
                this->cur_time = std::get<0>(log.front().value());
                log.pop_back();
            }
        }
    }
}