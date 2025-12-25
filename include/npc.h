#pragma once
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <cmath>

class NPC;

struct IFightObserver {
    virtual void on_fight(
        const std::shared_ptr<NPC> attacker,
        const std::shared_ptr<NPC> defender,
        bool win) = 0;
    virtual ~IFightObserver() = default;
};

class NPC : public std::enable_shared_from_this<NPC> {
public:
    enum class Type { Unknown, Squirrel, Orc, Bear };

protected:
    Type type;
    int x, y;
    bool alive{true};
    std::string name;
    std::vector<std::shared_ptr<IFightObserver>> observers;

public:
    NPC(Type t, int _x, int _y, const std::string& n);
    virtual ~NPC() = default;

    virtual bool accept(std::shared_ptr<NPC>) = 0;
    virtual bool fight(std::shared_ptr<class Squirrel>) = 0;
    virtual bool fight(std::shared_ptr<class Orc>) = 0;
    virtual bool fight(std::shared_ptr<class Bear>) = 0;

    void subscribe(std::shared_ptr<IFightObserver>);
    void fight_notify(std::shared_ptr<NPC>, bool);

    bool is_close(const std::shared_ptr<NPC>&, size_t) const;

    void set_position(int nx, int ny);
    bool is_alive() const { return alive; }
    void kill() { alive = false; }

    Type get_type() const { return type; }
    int get_x() const { return x; }
    int get_y() const { return y; }
    std::string get_name() const { return name; }

    virtual void print() = 0;
};
