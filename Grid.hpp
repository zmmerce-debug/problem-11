#ifndef GRID_HPP
#define GRID_HPP

struct Location
{
  int row;
  int col;
};

template <typename T>
class Grid
{
private:
  int size;
  T **data;          // was int **

public:
  static const int DEFAULT_SIZE;
  Grid();
  Grid(int start_size);
  // Copying a grid of owning pointers is not supported.
  Grid(const Grid &gcopy) = delete;
  Grid operator=(const Grid &g) = delete;
  ~Grid();
  int get_size() const;
  T *get_cell(Location loc) const;       // was int *
  void set_cell(Location loc, T *val);   // was int *
  bool move(Location from, Location to);
  void clear();
  void resize(int new_size);
};

#include "Grid.tpp"   // just above #endif

#endif