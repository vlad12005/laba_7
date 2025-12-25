#pragma once
#include "npc.h"
#include "Ork.h"
#include "Squirrel.h"
#include "Bear.h"
#include <memory>
#include <istream>

class NPCFactory {
public:
    static std::shared_ptr<NPC> create(int type, int x, int y, const std::string &name) {
        switch (type) {
            case 1: return std::make_shared<Squirrel>(x, y, name);
            case 2: return std::make_shared<Orc>(x, y, name);
            case 3: return std::make_shared<Bear>(x, y, name);
            default: return nullptr;
        }
    }

    static std::shared_ptr<NPC> load(std::istream &is) {
        int type;
        is >> type;
        int x, y;
        std::string name;
        is >> x >> y >> name;
        return create(type, x, y, name);
    }
};
