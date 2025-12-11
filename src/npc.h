#pragma once
#include <string>

class NPCVisitor;

class NPC {
public:
    std::string name;
    double x, y;
    bool alive;

    NPC(std::string n, double xx, double yy)
        : name(n), x(xx), y(yy), alive(true) {}

    virtual ~NPC() = default;

    virtual std::string type() const = 0;
    virtual void accept(NPCVisitor& v) = 0;

    virtual double moveDistance() const = 0;
    virtual double attackRange() const = 0;
};

class Orc : public NPC {
public:
    Orc(std::string n, double xx, double yy) : NPC(n, xx, yy) {}

    std::string type() const override { return "Orc"; }
    void accept(NPCVisitor& v) override;

    double moveDistance() const override { return 20; }
    double attackRange() const override { return 10; }
};

class Bear : public NPC {
public:
    Bear(std::string n, double xx, double yy) : NPC(n, xx, yy) {}

    std::string type() const override { return "Bear"; }
    void accept(NPCVisitor& v) override;

    double moveDistance() const override { return 5; }
    double attackRange() const override { return 10; }
};

class Knight : public NPC {
public:
    Knight(std::string n, double xx, double yy) : NPC(n, xx, yy) {}

    std::string type() const override { return "Knight"; }
    void accept(NPCVisitor& v) override;

    double moveDistance() const override { return 30; }
    double attackRange() const override { return 10; }
};
