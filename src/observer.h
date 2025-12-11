#pragma once
#include <iostream>
#include <fstream>
#include <vector>
#include <memory>
#include <mutex>

class Observer {
public:
    virtual void onFight(const std::string& killer, const std::string& victim,
                         double x, double y) = 0;
    virtual ~Observer() = default;
};

class FileObserver : public Observer {
    std::ofstream file;
    std::mutex mtx;
public:
    FileObserver() : file("log.txt", std::ios::app) {}
    void onFight(const std::string& killer, const std::string& victim,
                 double x, double y) override
    {
        std::lock_guard<std::mutex> lk(mtx);
        file << killer << " killed " << victim
             << " at (" << x << "," << y << ")\n";
    }
};

class ConsoleObserver : public Observer {
    std::mutex mtx;
public:
    void onFight(const std::string& killer, const std::string& victim,
                 double x, double y) override
    {
        std::lock_guard<std::mutex> lk(mtx);
        std::cout << "[BATTLE] " << killer << " killed " << victim
                  << " at (" << x << ", " << y << ")\n";
    }
};

class Observable {
    std::vector<std::shared_ptr<Observer>> obs;
public:
    void addObserver(std::shared_ptr<Observer> o) { obs.push_back(o); }

    void notifyFight(const std::string& killer, const std::string& victim,
                     double x, double y)
    {
        for (auto& o : obs)
            o->onFight(killer, victim, x, y);
    }
};
