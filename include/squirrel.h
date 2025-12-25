#pragma once
#include "npc.h"

class Squirrel : public NPC {
public:
    Squirrel(int x, int y, const std::string& n);
    bool accept(std::shared_ptr<NPC>) override;
    bool fight(std::shared_ptr<Squirrel>) override;
    bool fight(std::shared_ptr<Orc>) override;
    bool fight(std::shared_ptr<Bear>) override;
    void print() override;
};
