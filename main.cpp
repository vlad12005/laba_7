#include <set>
#include <queue>
#include <thread>
#include <shared_mutex>
#include <mutex>
#include <random>
#include <atomic>
#include <chrono>
#include <iostream>
#include "config.h"
#include "NPCFactory.h"
#include "Observer.h"

std::set<std::shared_ptr<NPC>> npcs;
std::queue<std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>>> fight_queue;
std::set<std::pair<NPC*, NPC*>> scheduled_fights;

std::shared_mutex npcs_mutex; 
std::mutex cout_mutex;       
std::atomic<bool> running{true};

int clamp(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

struct Stats {
    int move_dist;
    int kill_dist;
};

Stats get_stats(NPC::Type t) {
    switch (t) {
        case NPC::Type::Orc:      return {10, 10};
        case NPC::Type::Squirrel: return {5, 5};
        case NPC::Type::Bear:     return {5, 10};
        default:                  return {0, 0};
    }
}

int dice() {
    static thread_local std::mt19937 gen(std::random_device{}());
    return std::uniform_int_distribution<>(1, 6)(gen);
}

void movement_thread() {
    std::mt19937 gen(std::random_device{}());

    while (running) {
        {
            std::lock_guard<std::shared_mutex> lock(npcs_mutex); 
            for (auto& a : npcs) {
                if (!a->is_alive()) continue;

                auto st = get_stats(a->get_type());
                std::uniform_int_distribution<> d(-st.move_dist, st.move_dist);

                int nx = clamp(a->get_x() + d(gen), 0, MAP_W - 1);
                int ny = clamp(a->get_y() + d(gen), 0, MAP_H - 1);
                a->set_position(nx, ny);

                for (auto& b : npcs) {
                    if (a == b) continue;
                    if (!b->is_alive()) continue;

                    if (a->is_close(b, st.kill_dist)) {
                        auto key = std::make_pair(a.get(), b.get());
                        if (scheduled_fights.insert(key).second) {
                            fight_queue.push({a, b});
                        }
                        break; 
                    }
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
}

void fight_thread() {
    while (running) {
        std::pair<std::shared_ptr<NPC>, std::shared_ptr<NPC>> task;

        {
            std::shared_lock<std::shared_mutex> lock(npcs_mutex); 
            task = fight_queue.front();
        }

        {
            std::lock_guard<std::shared_mutex> lock(npcs_mutex); 
            fight_queue.pop();

            auto attacker = task.first;
            auto defender = task.second;

            if (!attacker->is_alive() || !defender->is_alive()) continue;

            if (dice() > dice()) {
                if (defender->is_alive()) {
                    defender->kill();
                    npcs.erase(defender);
                    attacker->fight_notify(defender, true);
                }
            }
            scheduled_fights.erase({attacker.get(), defender.get()});
        }
    }
}

int main() {
    std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<> pos(0, MAP_W - 1);
    std::uniform_int_distribution<> type(1, 3);

    auto obs = std::make_shared<ConsoleObserver>();

    for (int i = 0; i < MAX_NPC; ++i) {
        auto npc = NPCFactory::create(
            type(gen), pos(gen), pos(gen), "npc" + std::to_string(i)
        );
        npc->subscribe(obs);

        std::lock_guard<std::shared_mutex> lock(npcs_mutex); 
        npcs.insert(npc);
    }

    std::thread mover(movement_thread);
    std::thread fighter(fight_thread);

    auto start = std::chrono::steady_clock::now();

    while (std::chrono::steady_clock::now() - start < std::chrono::seconds(GAME_TIME)) {
        {
            std::shared_lock<std::shared_mutex> lock(npcs_mutex); 
            std::lock_guard<std::mutex> out(cout_mutex);          
            std::cout << "\n--- MAP ---\n";
            for (auto& n : npcs) n->print();
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }

    running = false;
    mover.join();
    fighter.join();

    std::lock_guard<std::mutex> out(cout_mutex);
    std::cout << "\nSURVIVORS:\n";
    for (auto& n : npcs) n->print();
}
