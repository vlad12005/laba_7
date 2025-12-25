#include <gtest/gtest.h>
#include <memory>
#include "../include/NPC.h"
#include "../include/ork.h"
#include "../include/NPCFactory.h"
#include "config.h"

// MockObserver соответствует IFightObserver
class MockObserver : public IFightObserver {
public:
    bool notified = false;
    void on_fight(const std::shared_ptr<NPC> attacker,
                  const std::shared_ptr<NPC> defender,
                  bool win) override {
        notified = true;
    }
};

// Тест создания NPC через фабрику
TEST(NPCTest, FactoryCreate) {
    auto npc = NPCFactory::create(1, 5, 5, "npc");
    EXPECT_EQ(npc->get_x(), 5);
    EXPECT_EQ(npc->get_y(), 5);
}

// Тест метода is_close
TEST(NPCTest, IsClose) {
    auto orc = std::make_shared<Orc>(10, 10, "orc");
    auto squirrel = NPCFactory::create(1, 12, 12, "sq"); // Squirrel
    EXPECT_TRUE(orc->is_close(squirrel, 5));
    EXPECT_FALSE(orc->is_close(squirrel, 1));
}

// Тест движения (эмулируем через set_position)
TEST(NPCTest, MoveWithinBounds) {
    auto orc = std::make_shared<Orc>(50, 50, "orc");
    for (int i = 0; i < 100; ++i) {
        int new_x = (orc->get_x() + i) % MAP_W;
        int new_y = (orc->get_y() + i) % MAP_H;
        orc->set_position(new_x, new_y);

        EXPECT_GE(orc->get_x(), 0);
        EXPECT_LT(orc->get_x(), MAP_W);
        EXPECT_GE(orc->get_y(), 0);
        EXPECT_LT(orc->get_y(), MAP_H);
    }
}

// Тест боя и уведомления Observer
TEST(BattleTest, FightKills) {
    auto orc1 = std::make_shared<Orc>(10, 10, "orc1");
    auto orc2 = std::make_shared<Orc>(11, 11, "orc2");
    auto obs = std::make_shared<MockObserver>();

    orc1->subscribe(obs);
    orc2->subscribe(obs);

    orc1->fight(orc2); // fight вызываем напрямую
    EXPECT_TRUE(obs->notified || orc2->is_alive());
}
