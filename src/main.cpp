#include <iostream>
#include <vector>
#include <memory>
#include <thread>
#include <random>
#include <chrono>
#include <mutex>
#include <cmath>
#include <atomic>

#include "npc.h"
#include "factory.h"
#include "observer.h"
#include "game.h"

constexpr double MAP_MIN = 0.0;
constexpr double MAP_MAX = 100.0;
constexpr int NPC_COUNT = 50;
constexpr int RUN_SECONDS = 30;

std::mutex npc_mutex;
std::mutex cout_mutex;

std::mt19937 rng(std::random_device{}());

double rnd(double a, double b) {
    std::uniform_real_distribution<double> d(a, b);
    return d(rng);
}

int roll6() {
    std::uniform_int_distribution<int> d(1,6);
    return d(rng);
}

int main() {
    std::vector<std::shared_ptr<NPC>> npcs;
    Observable obs;

    obs.addObserver(std::make_shared<ConsoleObserver>());
    obs.addObserver(std::make_shared<FileObserver>());

    // создание 50 npc
    std::vector<std::string> types={"Orc","Bear","Knight"};
    for (int i=0;i<NPC_COUNT;i++) {
        std::string t = types[rng()%types.size()];
        std::string name = t+std::to_string(i);
        double x=rnd(0,100), y=rnd(0,100);
        npcs.push_back(NPCFactory::create(t,name,x,y));
    }

    std::atomic<bool> stop=false;
    Task tk = gameLoop(npcs, obs, stop, npc_mutex);

    // поток, который resume корутину
    std::thread worker([&](){
        using namespace std::chrono_literals;
        while (!tk.done()) {
            tk.resume();
            std::this_thread::sleep_for(100ms);
        }
    });

    auto start = std::chrono::steady_clock::now();

    // основной поток печатает карту
    while (true) {
        {
            std::lock_guard<std::mutex> lk(npc_mutex);
            std::lock_guard<std::mutex> ck(cout_mutex);

            std::cout << "\n=== MAP ===\n";
            for (auto& n: npcs)
                if (n->alive)
                    std::cout << n->type()<<" "<<n->name
                              <<" at ("<<n->x<<","<<n->y<<")\n";
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));

        auto now = std::chrono::steady_clock::now();
        if (std::chrono::duration_cast<std::chrono::seconds>(now-start).count() >= RUN_SECONDS)
            break;
    }

    stop = true;
    tk.resume();

    if (worker.joinable())
        worker.join();

    {
        std::lock_guard<std::mutex> lk(npc_mutex);
        std::lock_guard<std::mutex> ck(cout_mutex);
        std::cout << "\n=== SURVIVORS ===\n";
        for (auto& n: npcs)
            if (n->alive)
                std::cout << n->type()<<" "<<n->name
                          <<" at ("<<n->x<<","<<n->y<<")\n";
    }

    return 0;
}