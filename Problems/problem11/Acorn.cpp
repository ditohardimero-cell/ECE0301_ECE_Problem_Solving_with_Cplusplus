// Citation notes: templates, inheritance, polymorphism and virtual functions follow the lecture
// notes and in-class code examples and REVEL. Starter code (Agent, Grid, Simulator drawing code)
// provided by the course. Claude (Anthropic) assisted with attempts after the first.
#include "Acorn.hpp"

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

// The growth sequence; the enum order (LEFT, RIGHT, UP, DOWN) is not the sequence order.
static const Direction GROWTH[4] = {LEFT, UP, RIGHT, DOWN};

Acorn::Acorn() : energy(PHOTO_ENERGY), step(0)
{
}

Acorn::Acorn(int e) : energy(e), step(0)
{
}

AgentType Acorn::get_type() const
{
    return ACORN;
}

int Acorn::get_energy() const
{
    return energy;
}

// Photosynthesis always adds PHOTO_ENERGY, plus any extra energy given.
void Acorn::energize(int e)
{
    energy += PHOTO_ENERGY + e;
}

Direction Acorn::action() const
{
    return GROWTH[step];
}

// Advance to the next direction in the sequence, wrapping around.
Direction Acorn::next_action()
{
    step = (step + 1) % MOVES;
    return action();
}

bool Acorn::can_act() const
{
    return energy >= GROW_ENERGY;
}

// Growing costs GROW_ENERGY and moves on to the next direction.
bool Acorn::act()
{
    if (!can_act())
    {
        return false;
    }
    energy -= GROW_ENERGY;
    next_action();
    return true;
}
