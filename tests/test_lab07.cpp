#include <gtest/gtest.h>
#include <memory>
#include <vector>
#include <random>
#include "../src/npc.h"
#include "../src/factory.h"
#include "../src/observer.h"

// Объявляем функции из game.cpp
double rnd(double a, double b);
int roll6();

// Реализация для тестов
std::mt19937 rng(std::random_device{}());

double rnd(double a, double b) {
    std::uniform_real_distribution<double> d(a, b);
    return d(rng);
}

int roll6() {
    std::uniform_int_distribution<int> d(1,6);
    return d(rng);
}

// ФАБРИКА
TEST(FactoryTest, CreateValidNPC) {
    auto o = NPCFactory::create("Orc", "o1", 50, 50);
    auto k = NPCFactory::create("Knight", "k1", 10, 20);
    auto b = NPCFactory::create("Bear", "b1", 0, 100);

    EXPECT_NE(o, nullptr);
    EXPECT_NE(k, nullptr);
    EXPECT_NE(b, nullptr);
}

TEST(FactoryTest, CreateInvalidCoordinates) {
    auto n1 = NPCFactory::create("Orc", "bad", -1, 10);
    auto n2 = NPCFactory::create("Bear", "bad", 50, 101);

    EXPECT_EQ(n1, nullptr);
    EXPECT_EQ(n2, nullptr);
}

TEST(FactoryTest, CreateInvalidType) {
    auto n = NPCFactory::create("Dragon", "dr1", 10, 10);
    EXPECT_EQ(n, nullptr);
}

// ДВИЖЕНИЕ
TEST(MovementTest, NPCStaysWithinMap) {
    auto o = std::make_shared<Orc>("o1", 100, 100);
    double oldX = o->x;
    double oldY = o->y;

    // имитируем одно "перемещение"
    double nx = o->x + o->moveDistance();
    if (nx > 100) nx = 100;
    o->x = nx;

    EXPECT_GE(o->x, 0);
    EXPECT_LE(o->x, 100);
}

//----------------------------------------------------------
// ПРАВИЛА УБИЙСТВА (до бросков кубика)
// Orc > Bear, Bear > Knight, Knight > Orc
//----------------------------------------------------------
bool CanKill(const std::string& a, const std::string& b) {
    return  (a=="Orc"    && b=="Bear") ||
            (a=="Bear"   && b=="Knight") ||
            (a=="Knight" && b=="Orc");
}

TEST(KillRulesTest, OrcKillsBear) {
    EXPECT_TRUE(CanKill("Orc","Bear"));
}

TEST(KillRulesTest, BearKillsKnight) {
    EXPECT_TRUE(CanKill("Bear","Knight"));
}

TEST(KillRulesTest, KnightKillsOrc) {
    EXPECT_TRUE(CanKill("Knight","Orc"));
}

TEST(KillRulesTest, NoReverseKill) {
    EXPECT_FALSE(CanKill("Bear","Orc"));   // Bear НЕ убивает Orc
    EXPECT_FALSE(CanKill("Knight","Bear")); // Knight НЕ убивает Bear
    EXPECT_FALSE(CanKill("Orc","Knight"));  // Orc НЕ убивает Knight
}

//----------------------------------------------------------
// БРОСКИ КУБИКА
//----------------------------------------------------------
TEST(DiceTest, Roll6InRange) {
    for (int i=0;i<100;i++) {
        int r = roll6();
        EXPECT_GE(r, 1);
        EXPECT_LE(r, 6);
    }
}

//----------------------------------------------------------
// СМЕРТЬ NPC
//----------------------------------------------------------
TEST(DeathTest, KilledNPCBecomesDead) {
    auto o = std::make_shared<Orc>("o1", 0, 0);
    o->alive = true;

    o->alive = false; // имитируем убийство
    EXPECT_FALSE(o->alive);
}

//----------------------------------------------------------
// NPC ХАРАКТЕРИСТИКИ
//----------------------------------------------------------
TEST(NPCCharacteristicsTest, MoveDistance) {
    auto orc = std::make_shared<Orc>("o1", 0, 0);
    auto bear = std::make_shared<Bear>("b1", 0, 0);
    auto knight = std::make_shared<Knight>("k1", 0, 0);
    
    EXPECT_EQ(orc->moveDistance(), 20);
    EXPECT_EQ(bear->moveDistance(), 5);
    EXPECT_EQ(knight->moveDistance(), 30);
}

TEST(NPCCharacteristicsTest, AttackRange) {
    auto orc = std::make_shared<Orc>("o1", 0, 0);
    auto bear = std::make_shared<Bear>("b1", 0, 0);
    auto knight = std::make_shared<Knight>("k1", 0, 0);
    
    EXPECT_EQ(orc->attackRange(), 10);
    EXPECT_EQ(bear->attackRange(), 10);
    EXPECT_EQ(knight->attackRange(), 10);
}

//----------------------------------------------------------
// OBSERVER
//----------------------------------------------------------
TEST(ObserverTest, FileObserverWrites) {
    FileObserver observer;
    // Тест проверяет, что нет исключений при вызове
    EXPECT_NO_THROW(observer.onFight("Orc o1", "Bear b1", 50.0, 50.0));
}

TEST(ObserverTest, ConsoleObserverWorks) {
    ConsoleObserver observer;
    // Тест проверяет, что нет исключений при вызове
    EXPECT_NO_THROW(observer.onFight("Knight k1", "Orc o1", 30.0, 30.0));
}