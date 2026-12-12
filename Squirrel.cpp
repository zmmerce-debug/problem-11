bool Simulator::in_bounds(Location loc) const
{
  return loc.row >= 0 && loc.col >= 0 &&
         loc.row < simgrid.get_size() && loc.col < simgrid.get_size();
}

AgentType Simulator::get_type(Location loc) const
{
  Agent *a = simgrid.get_cell(loc);
  return a == nullptr ? NONE : a->get_type();
}

bool Simulator::set(Location loc, AgentType type)
{
  if (type == NONE || simgrid.get_cell(loc) != nullptr)
    return false;
  Agent *a = nullptr;
  switch (type)
  {
  case ACORN: a = new Acorn(); break;
  case SQUL:  a = new Squirrel(); break;
  case FOX:   a = new Fox(); break;
  default:    return false;
  }
  simgrid.set_cell(loc, a);
  return true;
}

bool Simulator::done() const
{
  for (int r = 0; r < simgrid.get_size(); r++)
    for (int c = 0; c < simgrid.get_size(); c++)
    {
      Agent *a = simgrid.get_cell(Location{r, c});
      if (a != nullptr && a->get_type() != ACORN)
        return false;
    }
  return true;
}

void Simulator::update_acorn(Location loc)
{
  Agent *a = simgrid.get_cell(loc);
  if (!a->can_act())
  {
    a->energize(0);                      // photosynthesize
    return;
  }
  for (int i = 0; i < Acorn::MOVES; i++)
  {
    Location target = loc_from_direction(loc, a->action());
    if (in_bounds(target) && simgrid.get_cell(target) == nullptr)
    {
      set(target, ACORN);                // new acorn starts with 5
      a->act();                          // pays 20, advances direction
      return;
    }
    a->next_action();
  }
  // no free neighbor: do nothing, keep energy
}

void Simulator::update_mover(Location loc, AgentType food)
{
  Agent *a = simgrid.get_cell(loc);
  if (!a->can_act())                     // 0 energy: died
  {
    remove(loc);
    return;
  }
  int tries = (a->get_type() == FOX) ? Fox::MOVES : Squirrel::MOVES;
  for (int i = 0; i < tries; i++)
  {
    Location target = loc_from_direction(loc, a->action());
    if (in_bounds(target))
    {
      Agent *t = simgrid.get_cell(target);
      if (t == nullptr || t->get_type() == food)
      {
        if (t != nullptr)
        {
          a->energize(t->get_energy());  // eat first, then pay
          remove(target);
        }
        simgrid.move(loc, target);
        a->act();
        return;
      }
    }
    a->next_action();
  }
  a->act();                              // stuck: still pays
}

void Simulator::update_squirrel(Location loc) { update_mover(loc, ACORN); }
void Simulator::update_fox(Location loc)      { update_mover(loc, SQUL); }