#include "Squirrel.h"
#include "Ork.h"
#include "Bear.h"
#include <iostream>

Squirrel::Squirrel(int x, int y, const std::string& name)
    : NPC(Type::Squirrel, x, y, name) {}


// Белки не участвуют в боях
bool Squirrel::accept(std::shared_ptr<NPC> attacker) {
    return false;
}

bool Squirrel::fight(std::shared_ptr<Squirrel> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), false);
    return false;
}

bool Squirrel::fight(std::shared_ptr<Orc> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), false);
    return false;
}

bool Squirrel::fight(std::shared_ptr<Bear> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), false);
    return false;
}

void Squirrel::print() {
    std::cout << "Squirrel '" << name << "' [" << x << "," << y << "]" << std::endl;
}

