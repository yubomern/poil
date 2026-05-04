#pragma once
#include "Include.h"

class ThreadPool {

private:

    std::vector<std::thread> workers;
    std::queue<std::function<void()>> tasks;

    std::mutex mtx;
    std::condition_variable cv_;

    std::atomic<bool> stop;

public:

    ThreadPool(size_t n = std::thread::hardware_concurrency()) : stop(false) {

        for (size_t i = 0; i < n; i++) {

            workers.emplace_back([this]() {

                while (true) {

                    std::function<void()> task;

                    {
                        std::unique_lock<std::mutex> lk(mtx);

                        // ✅ BUG FIXED: wait until stop OR there is a task
                        cv_.wait(lk, [this]() {
                            return this->stop == true || !this->tasks.empty();
                            });

                        if (stop && tasks.empty()) return;

                        task = std::move(tasks.front());
                        tasks.pop();
                    }

                    // ✅ BUG FIXED: Execute the task
                    task();
                }
                });
        }
    }

    void enqueue(std::function<void()> fn) {
        {
            std::lock_guard<std::mutex> lk(mtx);
            tasks.push(fn);
        }
        cv_.notify_one();
    }

    ~ThreadPool() {
        stop = true;
        cv_.notify_all();
        for (std::thread& t : workers) {
            if (t.joinable()) t.join();
        }
    }
};