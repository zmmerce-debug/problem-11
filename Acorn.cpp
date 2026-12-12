#include "Acorn.hpp"
#include <algorithm>

const int Acorn::PHOTO_ENERGY = 5;
const int Acorn::GROW_ENERGY = 20;
const int Acorn::MOVES = 4;

static const Direction ACORN_DIRS[4] = {LEFT, UP, RIGHT, DOWN};

Acorn::Acorn() : Acorn(5) {}

Acorn::Acorn(int e) : energy(e), dir_index(0) {}

AgentType Acorn::get_type() const
{
    return ACORN;
}

int Acorn::get_energy() const
{
    return energy;
}

void Acorn::energize(int e)
{
    energy += e;
}

Direction Acorn::action() const
{
    return ACORN_DIRS[dir_index];
}

Direction Acorn::next_action()
{
    dir_index = (dir_index + 1) % MOVES;
    return action();
}

bool Acorn::can_act() const
{
    return energy >= GROW_ENERGY;
}

bool Acorn::act()
{
    if (can_act())
    {
        energy -= GROW_ENERGY;
        return true;
    }
    energy = std::min(energy + PHOTO_ENERGY, GROW_ENERGY);
    return false;
}