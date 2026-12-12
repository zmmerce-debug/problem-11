#include "Fox.hpp"

#include <algorithm>

const int Fox::MOVES = 4;
const int Fox::MOVE_ENERGY = 7;

// UP repeats, so the fox must remember its position in the sequence, not just a Direction.
static const Direction FOX_DIRS[4] = {UP, UP, UP, LEFT};

Fox::Fox() : energy(7 * MOVE_ENERGY), dir_index(0) {}

Fox::Fox(int e) : energy(e), dir_index(0) {}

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
  return FOX_DIRS[dir_index];
}

Direction Fox::next_action()
{
  dir_index = (dir_index + 1) % MOVES;
  return action();
}

bool Fox::can_act() const
{
  return energy > 0;
}

bool Fox::act()
{
  if (!can_act())
  {
    return false;
  }
  energy = std::max(0, energy - MOVE_ENERGY);
  next_action();
  return true;
}