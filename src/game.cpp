#include "game.h"
#include <random>
#include <cmath>
#include <chrono>

extern std::mt19937 rng;

double rnd(double a, double b);
int roll6();

Task gameLoop(std::vector<std::shared_ptr<NPC>>& npcs,
              Observable& obs,
              std::atomic<bool>& stopFlag,
              std::mutex& npc_mutex)
{
    using namespace std::chrono_literals;

    constexpr double MAP_MIN = 0.0;
    constexpr double MAP_MAX = 100.0;

    while (!stopFlag) {
        {
            std::lock_guard<std::mutex> lk(npc_mutex);

            // === Перемещение ===
            for (auto& n : npcs) {
                if (!n->alive) continue;

                double a = rnd(0, 2*M_PI);
                double d = n->moveDistance();
                double nx = n->x + std::cos(a)*d;
                double ny = n->y + std::sin(a)*d;

                nx = std::max(MAP_MIN, std::min(MAP_MAX, nx));
                ny = std::max(MAP_MIN, std::min(MAP_MAX, ny));

                n->x = nx;
                n->y = ny;
            }

            // === Бои ===
            for (size_t i=0;i<npcs.size();++i) {
                if (!npcs[i]->alive) continue;

                for (size_t j=i+1;j<npcs.size();++j) {
                    if (!npcs[j]->alive) continue;

                    double dx = npcs[i]->x - npcs[j]->x;
                    double dy = npcs[i]->y - npcs[j]->y;
                    double dist = std::sqrt(dx*dx+dy*dy);

                    if (dist > npcs[i]->attackRange()) continue;

                    // правила
                    auto A = npcs[i];
                    auto B = npcs[j];

                    auto canKill = [&](const std::string& t1, const std::string& t2){
                        return (t1=="Orc"   && t2=="Bear") ||
                               (t1=="Bear"  && t2=="Knight") ||
                               (t1=="Knight"&& t2=="Orc");
                    };

                    if (A->alive && B->alive && canKill(A->type(), B->type())) {
                        int atk = roll6();
                        int def = roll6();
                        if (atk > def) {
                            B->alive = false;
                            obs.notifyFight(A->type()+" "+A->name,
                                            B->type()+" "+B->name,
                                            B->x, B->y);
                        }
                    }

                    if (A->alive && B->alive && canKill(B->type(), A->type())) {
                        int atk = roll6();
                        int def = roll6();
                        if (atk > def) {
                            A->alive = false;
                            obs.notifyFight(B->type()+" "+B->name,
                                            A->type()+" "+A->name,
                                            A->x, A->y);
                        }
                    }
                }
            }
        }

        co_await std::suspend_always{};
    }

    co_return;
}