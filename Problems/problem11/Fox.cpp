// Citation notes: templates, inheritance, polymorphism and virtual functions follow the lecture
// notes and in-class code examples and REVEL. Starter code (Agent, Grid, Simulator drawing code)
// provided by the course. Claude (Anthropic) assisted with attempts after the first.
#include "Fox.hpp"

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

// UP repeats, so the position in the sequence has to be remembered, not just the direction.
static const Direction MOVEMENT[4] = {UP, UP, UP, LEFT};

Fox::Fox() : energy(7 * MOVE_ENERGY), step(0)
{
}

Fox::Fox(int e) : energy(e), step(0)
{
}

AgentType Fox::get_type() const
{
  return FOX;
}

int Fox::get_energy() const
{
  return energy;
}

void Fox::energize(int e)
{
  energy += e;
}

Direction Fox::action() const
{
  return MOVEMENT[step];
}

// Advance to the next direction in the sequence, wrapping around.
Direction Fox::next_action()
{
  step = (step + 1) % MOVES;
  return action();
}

bool Fox::can_act() const
{
  return energy > 0;
}

// Moving costs MOVE_ENERGY (never below 0) and moves on to the next direction.
bool Fox::act()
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
