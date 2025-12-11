#include "npc.h"
#include "visitor.h"

void Orc::accept(NPCVisitor& v) { v.Visit(*this); }
void Bear::accept(NPCVisitor& v) { v.Visit(*this); }
void Knight::accept(NPCVisitor& v) { v.Visit(*this); }
