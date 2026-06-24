#include <queue>
#include <mutex>
#include <chrono>
#include <optional>
#include <condition_variable>

template <typename T>
class MessageQueue {
public:
    MessageQueue() = default;
    ~MessageQueue() = default;

    MessageQueue(MessageQueue const&) = delete;
    MessageQueue& operator=(MessageQueue const&) = delete;

    void Push(T message) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(std::move(message));
        cond_.notify_one();
    }

    std::optional<T> Pop(int timeout_sec = 0) {
        std::unique_lock<std::mutex> lock(mutex_);

        if(timeout_sec > 0) {
            bool success = cond_.wait_for(lock, std::chrono::seconds(timeout_sec), [this]() { return !queue_.empty(); });

            if(!success) {
                return std::nullopt;
            }
        }
        else {
            cond_.wait(lock, [this]() { return !queue_.empty(); });
        }

        T message = std::move(queue_.front());
        queue_.pop();

        return message;
    }

private:
    std::queue<T> queue_;
    std::mutex mutex_;
    std::condition_variable cond_;
};
