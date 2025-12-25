#include "Ork.h"
#include "Squirrel.h"
#include "Bear.h"
#include <iostream>

Orc::Orc(int x, int y, const std::string& name)
    : NPC(Type::Orc, x, y, name) {}



bool Orc::accept(std::shared_ptr<NPC> attacker) {
    return attacker->fight(std::static_pointer_cast<Orc>(shared_from_this()));
}

// Орки не убивают Белок
bool Orc::fight(std::shared_ptr<Squirrel> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), false);
    return false;
}

// Орки убивают других Орков
bool Orc::fight(std::shared_ptr<Orc> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), true);
    return true;
}

// Орки убивают Медведей
bool Orc::fight(std::shared_ptr<Bear> other) {
    fight_notify(std::static_pointer_cast<NPC>(other), true);
    return true;
}

void Orc::print() {
    std::cout << "Orc '" << name << "' [" << x << "," << y << "]" << std::endl;
}

