#pragma once
#include <memory>
#include <iostream>
#include "npc.h"

class NPCFactory {
public:
    static std::shared_ptr<NPC> create(const std::string& type,
                                       const std::string& name,
                                       double x, double y)
    {
        if (x < 0 || x > 100 || y < 0 || y > 100) {
            std::cout << "Coordinates out of range 0..100\n";
            return nullptr;
        }

        if (type == "Orc") return std::make_shared<Orc>(name, x, y);
        if (type == "Bear") return std::make_shared<Bear>(name, x, y);
        if (type == "Knight") return std::make_shared<Knight>(name, x, y);
        return nullptr;
    }
};
