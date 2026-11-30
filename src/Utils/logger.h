#pragma once

#include <queue>
#include <string>
#include <iostream>
#include <mutex>
#include <thread>
#include <condition_variable>

class Logger{
private:
    std::queue<std::string> log_queue_;
    std::mutex queue_mutex_;
    std::thread worker_thread_;
    std::condition_variable queue_cv_;
    bool stopping_ = false;
    
    void process_logs();

public:

    void log(std::string&& text);

};