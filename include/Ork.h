#pragma once
#include "NPC.h"

class Orc : public NPC {
public:
    Orc(int x, int y, const std::string& name);
 

    bool accept(std::shared_ptr<NPC> attacker) override;
    bool fight(std::shared_ptr<Squirrel> other) override;
    bool fight(std::shared_ptr<Orc> other) override;
    bool fight(std::shared_ptr<Bear> other) override;

    void print() override;
   
};
