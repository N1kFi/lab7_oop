#pragma once

#include <vector>
#include <memory>
#include <atomic>
#include <coroutine>
#include <mutex>
#include "npc.h"
#include "observer.h"

struct Task {
    struct promise_type {
        Task get_return_object() {
            return Task(std::coroutine_handle<promise_type>::from_promise(*this));
        }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() { std::terminate(); }
    };

    std::coroutine_handle<promise_type> h;

    Task(std::coroutine_handle<promise_type> h = nullptr) : h(h) {}
    Task(const Task&) = delete;
    Task(Task&& other) noexcept : h(other.h) { other.h = nullptr; }
    ~Task() { if (h) h.destroy(); }

    void resume() { if (h && !h.done()) h.resume(); }
    bool done() const { return !h || h.done(); }
};

Task gameLoop(std::vector<std::shared_ptr<NPC>>& npcs,
              Observable& obs,
              std::atomic<bool>& stopFlag,
              std::mutex& npc_mutex);