#pragma once
#include "npc.h"

class NPCVisitor {
public:
    virtual void Visit(Orc&) = 0;
    virtual void Visit(Bear&) = 0;
    virtual void Visit(Knight&) = 0;
};
