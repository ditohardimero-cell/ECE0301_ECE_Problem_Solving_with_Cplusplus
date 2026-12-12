// Citation notes: templates, inheritance, polymorphism and virtual functions follow the lecture
// notes and in-class code examples and REVEL. Starter code (Agent, Grid, Simulator drawing code)
// provided by the course. Claude (Anthropic) assisted with attempts after the first.
#include "Squirrel.hpp"

const int Squirrel::MOVES = 2;
const int Squirrel::MOVE_ENERGY = 5;

// The movement sequence.
static const Direction MOVEMENT[2] = {UP, LEFT};

Squirrel::Squirrel() : energy(4 * MOVE_ENERGY), step(0)
{
}

Squirrel::Squirrel(int e) : energy(e), step(0)
{
}

AgentType Squirrel::get_type() const
{
  return SQUL;
}

int Squirrel::get_energy() const
{
  return energy;
}

void Squirrel::energize(int e)
{
  energy += e;
}

Direction Squirrel::action() const
{
  return MOVEMENT[step];
}

// Advance to the next direction in the sequence, wrapping around.
Direction Squirrel::next_action()
{
  step = (step + 1) % MOVES;
  return action();
}

// A squirrel can move with any energy above 0, even below MOVE_ENERGY.
bool Squirrel::can_act() const
{
  return energy > 0;
}

// Moving costs MOVE_ENERGY (never below 0) and moves on to the next direction.
bool Squirrel::act()
{
  if (!can_act())
  {
    return false;
  }
  energy -= MOVE_ENERGY;
  if (energy < 0)
  {
    energy = 0;
  }
  next_action();
  return true;
}
