#pragma once
#include "npc.h"
#include <mutex>

extern std::mutex cout_mutex;

class ConsoleObserver : public IFightObserver {
public:
    void on_fight(
        const std::shared_ptr<NPC> a,
        const std::shared_ptr<NPC> d,
        bool win) override {
        if (win) {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << a->get_name()
                      << " killed "
                      << d->get_name() << "\n";
        }
    }
};
