#include "npc.h"

NPC::NPC(Type t, int _x, int _y, const std::string& n)
    : type(t), x(_x), y(_y), name(n) {}

void NPC::subscribe(std::shared_ptr<IFightObserver> o) {
    observers.push_back(o);
}

void NPC::fight_notify(std::shared_ptr<NPC> def, bool win) {
    for (auto& o : observers)
        o->on_fight(shared_from_this(), def, win);
}

bool NPC::is_close(const std::shared_ptr<NPC>& other, size_t dist) const {
    int dx = x - other->x;
    int dy = y - other->y;
    return dx*dx + dy*dy <= int(dist*dist);
}

void NPC::set_position(int nx, int ny) {
    x = nx;
    y = ny;
}
