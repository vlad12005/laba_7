#pragma once
#include "npc.h"

class Bear : public NPC {
public:
    Bear(int x, int y, const std::string& name);
    Bear(std::istream &is);

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Squirrel> other) override;
    bool fight(std::shared_ptr<Orc> other) override;
    bool fight(std::shared_ptr<Bear> other) override;

    void print() override;
  
};
