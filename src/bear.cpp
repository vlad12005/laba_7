#include "Bear.h"
#include "Ork.h"
#include "Squirrel.h"
#include <iostream>

Bear::Bear(int x, int y, const std::string& name)
    : NPC(Type::Bear, x, y, name) {}



bool Bear::accept(std::shared_ptr<NPC> attacker) {
    return attacker->fight(std::static_pointer_cast<Bear>(shared_from_this()));
}


bool Bear::fight(std::shared_ptr<Squirrel> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), true);
    return true;
}

bool Bear::fight(std::shared_ptr<Orc> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), false);
    return false;
}

bool Bear::fight(std::shared_ptr<Bear> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), false);
    return false;
}

void Bear::print() {
    std::cout << "Bear '" << name << "' [" << x << "," << y << "]" << std::endl;
}


