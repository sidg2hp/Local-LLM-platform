#pragma once

#include <vector>
#include <mutex>
#include <optional>

namespace tracer {

template <typename T>
class RingBuffer {
public:
    explicit RingBuffer(size_t capacity) : buffer_(capacity), head_(0), size_(0) {}

    void push(const T& item) {
        std::lock_guard<std::mutex> lock(mutex_);
        buffer_[head_] = item;
        head_ = (head_ + 1) % buffer_.size();
        if (size_ < buffer_.size()) {
            size_++;
        }
    }

    std::vector<T> get_all() const {
        std::lock_guard<std::mutex> lock(mutex_);
        std::vector<T> result;
        result.reserve(size_);
        size_t index = (head_ + buffer_.size() - size_) % buffer_.size();
        for (size_t i = 0; i < size_; ++i) {
            result.push_back(buffer_[index]);
            index = (index + 1) % buffer_.size();
        }
        return result;
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return size_;
    }

    size_t capacity() const {
        return buffer_.size();
    }

    void clear() {
        std::lock_guard<std::mutex> lock(mutex_);
        head_ = 0;
        size_ = 0;
    }

private:
    std::vector<T> buffer_;
    size_t head_;
    size_t size_;
    mutable std::mutex mutex_;
};

} // namespace tracer
