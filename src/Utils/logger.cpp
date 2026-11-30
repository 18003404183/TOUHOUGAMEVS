#include "logger.h"
#include <utility>

void Logger::process_logs()
{
    while (true)
    {
        std::string info;
        {
            std::unique_lock<std::mutex> lock(this->queue_mutex_);
            queue_cv_.wait(lock, [this] {
                return stopping_ || !log_queue_.empty();
            });
            if(stopping_ && !log_queue_.empty()){
                return;
            }

            info = std::move(this->log_queue_.front());
            log_queue_.pop();
        }
        std::cout << info <<"\n";
    }
    
}

void Logger::log(std::string &&text)
{
    {
        std::lock_guard<std::mutex> guard(this->queue_mutex_);
        this->log_queue_.push(std::move(text));
    }
    this->queue_cv_.notify_one();
}