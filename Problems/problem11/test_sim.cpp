#define CATCH_CONFIG_MAIN
#include "catch.hpp"

#include <stdexcept>

#include "Agent.hpp"
#include "Acorn.hpp"
#include "Squirrel.hpp"
#include "Fox.hpp"
#include "Grid.hpp"
#include "Simulator.hpp"

#include <sstream>
#include <string>

// Returns what the Simulator holds at (row, col) as text: "." if empty, otherwise A, S or F
// followed by the energy (for example "S20"). Uses export_trace with 0 steps, so nothing advances.
static std::string cell(Simulator &si, int row, int col)
{
  std::ostringstream out;
  si.export_trace(out, 0);
  std::istringstream in(out.str());
  std::string line;
  while (std::getline(in, line))
  {
    std::istringstream fields(line);
    std::string tag, index, value;
    std::getline(fields, tag, '\t');
    std::getline(fields, index, '\t');
    if (tag == "ROW" && std::stoi(index) == row)
    {
      for (int c = 0; c <= col; c++)
      {
        std::getline(fields, value, '\t');
      }
      return value;
    }
  }
  return "";
}

// Provided test cases, in the order of the milestones: each group passes once that step is done.

// Milestone 1: Grid template
TEST_CASE("Simulator: Test Grid with ints", "[simulator]")
{
  Grid<int> g;
  REQUIRE(g.get_size() == Grid<int>::DEFAULT_SIZE);
  bool check = true;
  for (int r = 0; r < Grid<int>::DEFAULT_SIZE; r++)
  {
    for (int c = 0; c < Grid<int>::DEFAULT_SIZE; c++)
    {
      check = g.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  Location loc{5, 7};
  g.set_cell(loc, new int(5));
  REQUIRE(g.get_cell(Location{0, 0}) == nullptr);
  REQUIRE(*g.get_cell(loc) == 5);
}

TEST_CASE("Simulator: Test Grid with Agents", "[simulator]")
{
  Grid<Agent> g;
  REQUIRE(g.get_size() == Grid<Agent>::DEFAULT_SIZE);
  bool check = true;
  for (int r = 0; r < Grid<Agent>::DEFAULT_SIZE; r++)
  {
    for (int c = 0; c < Grid<Agent>::DEFAULT_SIZE; c++)
    {
      check = g.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // test get out of bounds
  REQUIRE_THROWS_AS(g.get_cell(Location{Grid<Agent>::DEFAULT_SIZE, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g.get_cell(Location{0, Grid<Agent>::DEFAULT_SIZE}), std::out_of_range);

  // test size constructor
  int size = 20;
  Grid<Agent> g2(size);
  REQUIRE(g2.get_size() == size);
  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);
  // test get out of bounds
  REQUIRE_THROWS_AS(g2.get_cell(Location{size, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g2.get_cell(Location{0, size}), std::out_of_range);

  // test set_cell
  Acorn *f = new Acorn();
  Location loc{10, 15};
  g2.set_cell(loc, f);
  REQUIRE(g2.get_cell(loc) == f);

  // test set out of bounds
  REQUIRE_THROWS_AS(g2.set_cell(Location{size, 0}, f), std::out_of_range);
  REQUIRE_THROWS_AS(g2.set_cell(Location{0, size}, f), std::out_of_range);

  // test move
  Location mov{11, 15};
  REQUIRE(g2.move(loc, mov));
  REQUIRE(g2.get_cell(mov) == f);
  // place a new agent at the "from" location, test that it can't move onto f
  Acorn *f2 = new Acorn();
  g2.set_cell(loc, f2);
  REQUIRE_FALSE(g2.move(loc, mov));

  // test clear
  g2.clear();
  for (int r = 0; r < size; r++)
  {
    for (int c = 0; c < size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // test resize
  int new_size = 30;
  g2.resize(new_size);
  for (int r = 0; r < new_size; r++)
  {
    for (int c = 0; c < new_size; c++)
    {
      check = g2.get_cell(Location{r, c}) == nullptr;
      if (!check)
      {
        break;
      }
    }
    if (!check)
    {
      break;
    }
  }
  REQUIRE(check);

  // Agents are deleted by clear() and resize().
}

// Milestone 1: Simulator construction (needs only Grid<Agent> simgrid)
TEST_CASE("Simulator: Test Simulator construction", "[simulator]")
{
  // default construction
  Simulator si;
  REQUIRE(si.size() == Grid<Agent>::DEFAULT_SIZE);

  // invalid size should throw due to grid
  REQUIRE_THROWS_AS(Simulator(-1), std::invalid_argument);
}

// Milestone 2, Step 2a: Acorn class
TEST_CASE("Simulator: Test Acorn energy", "[simulator]")
{
  Acorn a;
  REQUIRE(a.get_type() == ACORN);
  REQUIRE(a.get_energy() == Acorn::PHOTO_ENERGY);
  REQUIRE_FALSE(a.can_act());

  a.energize(0);
  REQUIRE(a.get_energy() == 2 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 3 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 4 * Acorn::PHOTO_ENERGY);
  a.energize(0);
  REQUIRE(a.get_energy() == 5 * Acorn::PHOTO_ENERGY);
}

TEST_CASE("Simulator: Test Acorn energy constructor", "[simulator]")
{

  int start = 5 * Acorn::PHOTO_ENERGY;
  Acorn a(start);
  REQUIRE(a.get_type() == ACORN);
  REQUIRE(a.get_energy() == start);
  REQUIRE(a.action() == LEFT);
  REQUIRE(a.act());
  REQUIRE(a.get_energy() == start - Acorn::GROW_ENERGY);
  REQUIRE(a.action() == UP);
  a.energize(0);
  REQUIRE(a.get_energy() == start - Acorn::GROW_ENERGY + Acorn::PHOTO_ENERGY);
}

TEST_CASE("Simulator: Test Acorn actions", "[simulator]")
{
  Acorn a;
  a.energize(4 * Acorn::GROW_ENERGY);
  // test actions
  REQUIRE(a.action() == LEFT);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == UP);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == RIGHT);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == DOWN);
  REQUIRE(a.can_act());
  REQUIRE(a.act());
  a.energize(Acorn::GROW_ENERGY);
  REQUIRE(a.action() == LEFT);

  // test next_action
  REQUIRE(a.next_action() == UP);
  REQUIRE(a.action() == UP);
  REQUIRE(a.next_action() == RIGHT);
  REQUIRE(a.action() == RIGHT);
  REQUIRE(a.next_action() == DOWN);
  REQUIRE(a.action() == DOWN);
  REQUIRE(a.next_action() == LEFT);
  REQUIRE(a.action() == LEFT);
}

// Milestone 2, Step 2b: Simulator with Acorns
TEST_CASE("Simulator: Test Simulator set Acorn", "[simulator]")
{
  Simulator si;
  // test done state, should be done if empty
  REQUIRE(si.done());

  // add acorn
  Location acorn_loc = Location{1, 1};
  REQUIRE(si.set(acorn_loc, ACORN));
  REQUIRE(si.get_type(acorn_loc) == ACORN);

  // cannot stack agents
  REQUIRE_FALSE(si.set(acorn_loc, ACORN));
  // cannot add invalid agent type
  REQUIRE_FALSE(si.set(Location{0, 0}, NONE));

  // test done - should be done if only acorn
  REQUIRE(si.done());

  // example of exporting an image of the simulation grid state
  si.export_image("output.bmp");
}

TEST_CASE("Simulator: Test Simulator Acorn actions", "[simulator]")
{
  Simulator si;
  Location acorn_loc = Location{5, 5};
  REQUIRE(si.set(acorn_loc, ACORN));
  si.export_image("acorn0.bmp"); // initial state
  // Test energize and update (growth), which should create an acorn in an adjacent cell.
  si.energize(acorn_loc, 4 * Acorn::GROW_ENERGY);
  si.update(); // grow left
  si.export_image("acorn1.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location left_cell{acorn_loc.row, acorn_loc.col - 1};
  REQUIRE(si.get_type(left_cell) == ACORN); // new growth
  si.update();                              // grow up
  si.export_image("acorn2.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location up_cell{acorn_loc.row - 1, acorn_loc.col};
  REQUIRE(si.get_type(up_cell) == ACORN); // new growth
  si.update();                            // grow right
  si.export_image("acorn3.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location right_cell{acorn_loc.row, acorn_loc.col + 1};
  REQUIRE(si.get_type(right_cell) == ACORN); // new growth
  si.update();                               // grow down
  si.export_image("acorn4.bmp");
  REQUIRE(si.get_type(acorn_loc) == ACORN); // original stays
  Location down_cell{acorn_loc.row + 1, acorn_loc.col};
  REQUIRE(si.get_type(down_cell) == ACORN); // new growth

  Simulator si_cp;
  Location acorn_loc_cp = Location{5, 5};
  REQUIRE(si_cp.set(acorn_loc_cp, ACORN));
  si_cp.energize(acorn_loc_cp, 4 * Acorn::GROW_ENERGY);
  si_cp.export_animation("acorn_animation", 5); // the same start, 5 steps, exported as a gif
}

TEST_CASE("Simulator: Test Simulator Acorn set and remove", "[simulator]")
{
  Simulator si;
  Location acorn_loc = Location{1, 1};
  Location left_cell{acorn_loc.row, acorn_loc.col - 1};
  Location up_cell{acorn_loc.row - 1, acorn_loc.col};
  REQUIRE(si.set(acorn_loc, ACORN));
  si.energize(acorn_loc, 2 * Acorn::GROW_ENERGY);
  si.update(); // grow left
  si.update(); // grow up
  // test remove
  REQUIRE_FALSE(si.remove(Location{0, 0})); // no agent here
  REQUIRE(si.remove(acorn_loc));
  REQUIRE(si.get_type(acorn_loc) == NONE);
  REQUIRE(si.remove(left_cell));
  REQUIRE(si.get_type(left_cell) == NONE);
  REQUIRE(si.remove(up_cell));
  REQUIRE(si.get_type(up_cell) == NONE);
}

// Milestone 3, Step 3a: Squirrel class
TEST_CASE("Simulator: Test Squirrel actions", "[simulator]")
{
  Squirrel s;
  int start = 4 * Squirrel::MOVE_ENERGY;
  REQUIRE(s.get_type() == SQUL);
  REQUIRE(s.get_energy() == start);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - 2 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == start - 3 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == 0);

  // test next action
  REQUIRE(s.action() == UP);
  REQUIRE(s.next_action() == LEFT);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.next_action() == UP);
}

TEST_CASE("Simulator: Test more Squirrel actions", "[simulator]")
{
  // test energy constructor and movement below MOVE_ENERGY
  Squirrel s(Squirrel::MOVE_ENERGY - 1);
  REQUIRE(s.get_type() == SQUL);
  REQUIRE(s.get_energy() == Squirrel::MOVE_ENERGY - 1);
  REQUIRE(s.action() == UP);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == 0);

  // test energize
  s.energize(2 * Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == LEFT);
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == Squirrel::MOVE_ENERGY);
  REQUIRE(s.action() == UP);
}

// Milestone 3, Step 3b: Simulator with Squirrels
TEST_CASE("Simulator: Test Simulator Squirrel movement", "[simulator]")
{
  // test update (squirrel movement)
  Simulator si;
  Location squirrel_start = Location{4, 5};
  REQUIRE(si.set(squirrel_start, SQUL));
  REQUIRE(si.get_type(squirrel_start) == SQUL);

  // simulation is not done because there is squirrel
  REQUIRE_FALSE(si.done());
  si.export_image("squl0.bmp"); // initial state

  // test that squirrel moves and previous cell is cleared on move
  si.update(); // squirrel moves up
  si.export_image("squl1.bmp");
  Location squirrel_move_1{squirrel_start.row - 1, squirrel_start.col};
  REQUIRE(si.get_type(squirrel_move_1) == SQUL);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves left
  si.export_image("squl2.bmp");
  Location squirrel_move_2{squirrel_start.row - 1, squirrel_start.col - 1};
  REQUIRE(si.get_type(squirrel_move_2) == SQUL);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves up
  si.export_image("squl3.bmp");
  Location squirrel_move_3{squirrel_start.row - 2, squirrel_start.col - 1};
  REQUIRE(si.get_type(squirrel_move_3) == SQUL);
  REQUIRE(si.get_type(squirrel_move_2) == NONE);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);

  si.update(); // squirrel moves left
  si.export_image("squl4.bmp");
  Location squirrel_move_4{squirrel_start.row - 2, squirrel_start.col - 2};
  REQUIRE(si.get_type(squirrel_move_4) == SQUL);
  REQUIRE(si.get_type(squirrel_move_3) == NONE);
  REQUIRE(si.get_type(squirrel_move_2) == NONE);
  REQUIRE(si.get_type(squirrel_move_1) == NONE);
  REQUIRE(si.get_type(squirrel_start) == NONE);
  si.update(); // squirrel "dies"
  si.export_image("squl5.bmp");

  Simulator si_cp;
  Location squirrel_start_cp = Location{4, 5};
  REQUIRE(si_cp.set(squirrel_start_cp, SQUL));
  si_cp.export_animation("squl_animation", 6); // the same start, 6 steps, exported as a gif
}

// Milestone 4: Fox
TEST_CASE("Simulator: Fox animation (add your own REQUIRE statements)", "[simulator]")
{
  // a fox catches a squirrel, then an acorn blocks it
  Simulator si(5);
  REQUIRE(si.set(Location{4, 2}, FOX));
  REQUIRE(si.set(Location{3, 3}, SQUL));
  REQUIRE(si.set(Location{1, 2}, ACORN));
  // check the run on a second simulator with the same start, tick by tick
  Simulator si_chk(5);
  REQUIRE(si_chk.set(Location{4, 2}, FOX));
  REQUIRE(si_chk.set(Location{3, 3}, SQUL));
  REQUIRE(si_chk.set(Location{1, 2}, ACORN));
  si_chk.update(); // fox and squirrel both move UP
  REQUIRE(cell(si_chk, 3, 2) == "F42");
  REQUIRE(cell(si_chk, 2, 3) == "S15");
  si_chk.update(); // squirrel moves LEFT in front of the fox, which eats it: 42 - 7 + 10
  REQUIRE(cell(si_chk, 2, 2) == "F45");
  REQUIRE_FALSE(si_chk.done()); // the fox is still on the grid
  si_chk.update(); // UP is blocked by the acorn, so the fox moves LEFT
  REQUIRE(cell(si_chk, 2, 1) == "F38");
  si_chk.update(); // the acorn grows to its left, UP is blocked again
  REQUIRE(cell(si_chk, 1, 1) == "A5");
  REQUIRE(cell(si_chk, 2, 0) == "F31");
  si_chk.update();
  si_chk.update(); // UP, UP into the corner
  REQUIRE(cell(si_chk, 0, 0) == "F17");
  si_chk.update(); // stuck in the corner, still pays
  REQUIRE(cell(si_chk, 0, 0) == "F10");

  si.export_animation("fox_animation", 7, 90); // 7 steps, exported as a gif; compare with the statement
}

// The whole park from the top of the problem statement.
// Once Fox works, build/my_park.gif should match that animation tick for tick.
TEST_CASE("Simulator: the whole park", "[simulator]")
{
  Simulator si(9);
  Location acorns[6] = {{2, 6}, {5, 2}, {6, 6}, {3, 3}, {7, 4}, {1, 2}};
  int extra[6] = {10, 5, 10, 0, -5, 5};
  for (int i = 0; i < 6; i++)
  {
    REQUIRE(si.set(acorns[i], ACORN));
    // Acorn::energize adds PHOTO_ENERGY plus the argument, so -5 leaves the energy unchanged
    REQUIRE(si.energize(acorns[i], extra[i]));
  }
  REQUIRE(si.set(Location{8, 7}, SQUL));
  REQUIRE(si.set(Location{7, 3}, SQUL));
  REQUIRE(si.set(Location{4, 7}, SQUL));
  REQUIRE(si.set(Location{8, 5}, FOX));
  REQUIRE(si.set(Location{6, 8}, FOX));
  si.export_animation("my_park", 18, 45);
}

// Section 5: my own test cases

// ---- Grid
TEST_CASE("Grid: set_cell replaces an element and out of range throws", "[grid]")
{
  Grid<int> g(3);
  g.set_cell(Location{1, 1}, new int(4));
  g.set_cell(Location{1, 1}, new int(9)); // the old element is deallocated
  REQUIRE(*g.get_cell(Location{1, 1}) == 9);
  g.set_cell(Location{1, 1}, nullptr);
  REQUIRE(g.get_cell(Location{1, 1}) == nullptr);

  REQUIRE_THROWS_AS(g.get_cell(Location{-1, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g.get_cell(Location{0, -1}), std::out_of_range);
  REQUIRE_THROWS_AS(g.get_cell(Location{3, 0}), std::out_of_range);
  int *extra = new int(1);
  REQUIRE_THROWS_AS(g.set_cell(Location{-1, 0}, extra), std::out_of_range);
  REQUIRE_THROWS_AS(g.set_cell(Location{0, 3}, extra), std::out_of_range);
  delete extra;
}

TEST_CASE("Grid: move", "[grid]")
{
  Grid<int> g(3);
  g.set_cell(Location{0, 0}, new int(1));
  g.set_cell(Location{0, 1}, new int(2));

  // blocked by an occupied cell: nothing changes
  REQUIRE_FALSE(g.move(Location{0, 0}, Location{0, 1}));
  REQUIRE(*g.get_cell(Location{0, 0}) == 1);
  REQUIRE(*g.get_cell(Location{0, 1}) == 2);

  // free cell: the pointer moves and the old cell is empty
  REQUIRE(g.move(Location{0, 0}, Location{2, 2}));
  REQUIRE(g.get_cell(Location{0, 0}) == nullptr);
  REQUIRE(*g.get_cell(Location{2, 2}) == 1);

  REQUIRE_THROWS_AS(g.move(Location{0, 0}, Location{3, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(g.move(Location{-1, 0}, Location{0, 0}), std::out_of_range);
}

TEST_CASE("Grid: invalid sizes, clear and resize", "[grid]")
{
  REQUIRE_THROWS_AS(Grid<int>(0), std::invalid_argument);
  REQUIRE_THROWS_AS(Grid<int>(-4), std::invalid_argument);

  Grid<int> g(2);
  g.set_cell(Location{0, 0}, new int(1));
  g.set_cell(Location{1, 1}, new int(2));
  g.clear();
  REQUIRE(g.get_size() == 2);
  REQUIRE(g.get_cell(Location{0, 0}) == nullptr);
  REQUIRE(g.get_cell(Location{1, 1}) == nullptr);

  g.set_cell(Location{1, 1}, new int(3));
  g.resize(4);
  REQUIRE(g.get_size() == 4);
  REQUIRE(g.get_cell(Location{3, 3}) == nullptr);
  REQUIRE_THROWS_AS(g.resize(0), std::invalid_argument);
  REQUIRE_THROWS_AS(g.resize(-1), std::invalid_argument);
  REQUIRE(g.get_size() == 4);
}

// ---- Acorn
TEST_CASE("Acorn: energy threshold and failed act", "[acorn]")
{
  Acorn below(Acorn::GROW_ENERGY - 1);
  REQUIRE_FALSE(below.can_act());
  REQUIRE_FALSE(below.act());
  REQUIRE(below.get_energy() == Acorn::GROW_ENERGY - 1);
  REQUIRE(below.action() == LEFT); // a failed act does not change the direction

  Acorn at(Acorn::GROW_ENERGY);
  REQUIRE(at.can_act());
  REQUIRE(at.act());
  REQUIRE(at.get_energy() == 0);
  REQUIRE(at.action() == UP);
}

TEST_CASE("Acorn: energize adds photosynthesis plus the argument", "[acorn]")
{
  Acorn a;
  a.energize(7);
  REQUIRE(a.get_energy() == Acorn::PHOTO_ENERGY + Acorn::PHOTO_ENERGY + 7);
  a.energize(-Acorn::PHOTO_ENERGY);
  REQUIRE(a.get_energy() == 2 * Acorn::PHOTO_ENERGY + 7);
}

// ---- Squirrel
TEST_CASE("Squirrel: no energy means no action", "[squirrel]")
{
  Squirrel s(0);
  REQUIRE_FALSE(s.can_act());
  REQUIRE_FALSE(s.act());
  REQUIRE(s.get_energy() == 0);
  REQUIRE(s.action() == UP); // a failed act does not change the direction

  s.energize(3);
  REQUIRE(s.get_energy() == 3);
  REQUIRE(s.can_act());
  REQUIRE(s.act());
  REQUIRE(s.get_energy() == 0); // never below 0
}

// ---- Fox
TEST_CASE("Fox: defaults and the UP, UP, UP, LEFT sequence", "[fox]")
{
  Fox f;
  REQUIRE(f.get_type() == FOX);
  REQUIRE(f.get_energy() == 7 * Fox::MOVE_ENERGY);

  // two full cycles using act, with enough energy for 8 moves
  Fox g(100);
  Direction expected[8] = {UP, UP, UP, LEFT, UP, UP, UP, LEFT};
  for (int i = 0; i < 8; i++)
  {
    REQUIRE(g.action() == expected[i]);
    REQUIRE(g.act());
    REQUIRE(g.get_energy() == 100 - (i + 1) * Fox::MOVE_ENERGY);
  }
}

TEST_CASE("Fox: next_action, energize and energy floor", "[fox]")
{
  Fox f(Fox::MOVE_ENERGY - 4);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.next_action() == LEFT);
  REQUIRE(f.next_action() == UP);
  REQUIRE(f.action() == UP);

  REQUIRE(f.act());
  REQUIRE(f.get_energy() == 0); // 3 - 7 is floored at 0
  REQUIRE_FALSE(f.can_act());
  REQUIRE_FALSE(f.act());

  f.energize(10);
  REQUIRE(f.get_energy() == 10);
  REQUIRE(f.can_act());
}

// ---- Simulator
TEST_CASE("Simulator: locations outside the grid throw", "[simulator]")
{
  Simulator si(3);
  REQUIRE_THROWS_AS(si.get_type(Location{3, 0}), std::out_of_range);
  REQUIRE_THROWS_AS(si.set(Location{0, -1}, ACORN), std::out_of_range);
  REQUIRE_FALSE(si.energize(Location{1, 1}, 5)); // nothing there
  REQUIRE_FALSE(si.set(Location{1, 1}, NONE));
}

TEST_CASE("Simulator: done only looks for squirrels and foxes", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.done());
  REQUIRE(si.set(Location{0, 0}, ACORN));
  REQUIRE(si.done());
  REQUIRE(si.set(Location{2, 2}, SQUL));
  REQUIRE_FALSE(si.done());
  REQUIRE(si.remove(Location{2, 2}));
  REQUIRE(si.set(Location{1, 1}, FOX));
  REQUIRE_FALSE(si.done());
  si.clear();
  REQUIRE(si.done());
  REQUIRE(si.get_type(Location{1, 1}) == NONE);
}

TEST_CASE("Simulator: acorn photosynthesis and growth", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{2, 1}, ACORN));
  for (int e = 10; e <= 20; e += 5) // gains 5 per tick until it has 20
  {
    si.update();
    REQUIRE(cell(si, 2, 1) == "A" + std::to_string(e));
  }
  si.update(); // grows LEFT: the parent pays 20, the new acorn starts with 5
  REQUIRE(cell(si, 2, 1) == "A0");
  REQUIRE(cell(si, 2, 0) == "A5");
  REQUIRE(si.get_type(Location{1, 1}) == NONE);

  for (int i = 0; i < 4; i++)
  {
    si.update();
  }
  // the left acorn is at the edge, so it grows UP instead of LEFT
  REQUIRE(cell(si, 1, 0) == "A5");
  // the middle acorn remembers its sequence and grows UP next
  si.update();
  REQUIRE(cell(si, 1, 1) == "A5");
}

TEST_CASE("Simulator: acorn tries the next direction at the edge", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{1, 0}, ACORN));
  REQUIRE(si.energize(Location{1, 0}, 10)); // 5 + 5 + 10 = 20
  si.update();                              // LEFT is outside, so it grows UP
  REQUIRE(cell(si, 0, 0) == "A5");
  REQUIRE(cell(si, 1, 0) == "A0");
}

TEST_CASE("Simulator: an acorn with no free neighbor keeps its energy", "[simulator]")
{
  Simulator si(2);
  REQUIRE(si.set(Location{0, 0}, ACORN));
  REQUIRE(si.set(Location{0, 1}, ACORN));
  REQUIRE(si.set(Location{1, 0}, ACORN));
  REQUIRE(si.set(Location{1, 1}, ACORN));
  REQUIRE(si.energize(Location{0, 0}, 10)); // 20
  si.update();
  REQUIRE(cell(si, 0, 0) == "A20");
  REQUIRE(cell(si, 0, 1) == "A10");
  si.update();
  REQUIRE(cell(si, 0, 0) == "A20"); // still stuck: no growth and no photosynthesis
  REQUIRE(cell(si, 1, 1) == "A15");
}

TEST_CASE("Simulator: predict first - acorn in the corner", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 2}, ACORN));
  REQUIRE(si.energize(Location{0, 2}, 10)); // 20
  REQUIRE(si.set(Location{0, 1}, ACORN));
  si.update(); // LEFT is occupied, UP and RIGHT are outside, so it grows DOWN
  REQUIRE(cell(si, 0, 1) == "A10");
  REQUIRE(cell(si, 0, 2) == "A0");
  // grown DOWN into a cell that is not visited yet, so it photosynthesizes in the same tick
  REQUIRE(cell(si, 1, 2) == "A10");
}

TEST_CASE("Simulator: predict first - acorn with 90 energy", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{1, 1}, ACORN));
  REQUIRE(si.energize(Location{1, 1}, 80)); // 90
  si.update();
  si.update();
  si.update();
  REQUIRE(cell(si, 1, 1) == "A30");
  REQUIRE(cell(si, 1, 0) == "A15"); // grown LEFT at tick 1
  REQUIRE(cell(si, 0, 1) == "A10"); // grown UP at tick 2
  REQUIRE(cell(si, 1, 2) == "A10"); // grown RIGHT at tick 3, photosynthesizes in the same tick
}

TEST_CASE("Simulator: squirrel eats an acorn and pays", "[simulator]")
{
  // predict first: squirrel with 20 right below an acorn with 15
  Simulator si(3);
  REQUIRE(si.set(Location{1, 2}, ACORN));
  REQUIRE(si.energize(Location{1, 2}, 5)); // 15
  REQUIRE(si.set(Location{2, 2}, SQUL));
  si.update(); // the acorn photosynthesizes to 20 first, then the squirrel eats it: 20 + 20 - 5
  REQUIRE(cell(si, 1, 2) == "S35");
  REQUIRE(cell(si, 2, 2) == ".");
  REQUIRE_FALSE(si.done()); // the squirrel is still on the grid
}

TEST_CASE("Simulator: predict first - two squirrels in a column", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 2}, SQUL));
  REQUIRE(si.set(Location{1, 2}, SQUL));
  si.update(); // the upper one cannot go UP and moves LEFT; the lower one then moves UP
  REQUIRE(cell(si, 0, 1) == "S15");
  REQUIRE(cell(si, 0, 2) == "S15");
  REQUIRE(cell(si, 1, 2) == ".");
  si.update();
  REQUIRE(cell(si, 0, 0) == "S10");
  REQUIRE(cell(si, 0, 1) == "S10");
  REQUIRE(cell(si, 0, 2) == ".");
}

TEST_CASE("Simulator: a squirrel blocked by a squirrel or the edge stays and pays", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 0}, SQUL)); // corner: UP and LEFT are outside
  REQUIRE(si.set(Location{1, 0}, SQUL)); // UP is a squirrel, LEFT is outside
  si.update();
  REQUIRE(cell(si, 0, 0) == "S15");
  REQUIRE(cell(si, 1, 0) == "S15");
}

TEST_CASE("Simulator: squirrels with no energy are removed", "[simulator]")
{
  // a squirrel that starts its update with 0 energy is removed
  Simulator si(3);
  REQUIRE(si.set(Location{1, 1}, SQUL));
  REQUIRE(si.energize(Location{1, 1}, -20));
  REQUIRE(cell(si, 1, 1) == "S0");
  si.update();
  REQUIRE(cell(si, 1, 1) == ".");

  // a squirrel that reaches 0 is still on the grid for one more tick
  Simulator si2(3);
  REQUIRE(si2.set(Location{2, 2}, SQUL));
  REQUIRE(si2.energize(Location{2, 2}, -15)); // 5
  si2.update();
  REQUIRE(cell(si2, 1, 2) == "S0");
  REQUIRE_FALSE(si2.done());
  si2.update();
  REQUIRE(cell(si2, 1, 2) == ".");
  REQUIRE(si2.done());
}

TEST_CASE("Simulator: a squirrel stuck in the corner dies", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 0}, SQUL));
  for (int e = 15; e >= 0; e -= 5)
  {
    si.update();
    REQUIRE(cell(si, 0, 0) == "S" + std::to_string(e));
  }
  si.update();
  REQUIRE(si.get_type(Location{0, 0}) == NONE);
}

TEST_CASE("Simulator: a fox eats a squirrel", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 0}, SQUL)); // stuck in the corner
  REQUIRE(si.set(Location{1, 0}, FOX));
  si.update(); // the squirrel pays 5 and stays; the fox moves UP and eats it: 49 + 15 - 7
  REQUIRE(cell(si, 0, 0) == "F57");
  REQUIRE(cell(si, 1, 0) == ".");
  REQUIRE_FALSE(si.done()); // the fox is still on the grid
}

TEST_CASE("Simulator: predict first - fox with an acorn above and a squirrel beside", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 1}, ACORN));
  REQUIRE(si.set(Location{1, 0}, SQUL));
  REQUIRE(si.set(Location{1, 1}, FOX));
  si.update(); // the squirrel moves away first, so the fox gets no meal
  REQUIRE(cell(si, 0, 0) == "S15");
  REQUIRE(cell(si, 0, 1) == "A10");
  REQUIRE(cell(si, 1, 0) == "F42"); // UP is the acorn, so it went LEFT
  REQUIRE(cell(si, 1, 1) == ".");
}

TEST_CASE("Simulator: predict first - squirrel runs into the fox's path", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{0, 2}, SQUL));
  REQUIRE(si.set(Location{1, 1}, FOX));
  si.update(); // the squirrel moves LEFT to (0,1), where the fox then moves UP and eats it
  REQUIRE(cell(si, 0, 1) == "F57"); // 49 + 15 - 7
  REQUIRE(cell(si, 0, 2) == ".");
  REQUIRE_FALSE(si.done()); // the fox is still on the grid
}

TEST_CASE("Simulator: foxes are blocked by acorns and foxes, squirrels by foxes", "[simulator]")
{
  // acorn above the fox
  Simulator si(3);
  REQUIRE(si.set(Location{1, 1}, ACORN));
  REQUIRE(si.set(Location{2, 1}, FOX));
  si.update();
  REQUIRE(cell(si, 1, 1) == "A10"); // the acorn is not eaten
  REQUIRE(cell(si, 2, 0) == "F42");

  // fox above a fox, in the corner: neither can move
  Simulator si2(3);
  REQUIRE(si2.set(Location{0, 0}, FOX));
  REQUIRE(si2.set(Location{1, 0}, FOX));
  si2.update();
  REQUIRE(cell(si2, 0, 0) == "F42");
  REQUIRE(cell(si2, 1, 0) == "F42");

  // squirrel below a stuck fox does not move onto it
  Simulator si3(3);
  REQUIRE(si3.set(Location{0, 0}, FOX));
  REQUIRE(si3.set(Location{1, 0}, SQUL));
  si3.update();
  REQUIRE(cell(si3, 0, 0) == "F42");
  REQUIRE(cell(si3, 1, 0) == "S15");
}

TEST_CASE("Simulator: foxes with no energy are removed", "[simulator]")
{
  Simulator si(3);
  REQUIRE(si.set(Location{2, 2}, FOX));
  REQUIRE(si.energize(Location{2, 2}, -42)); // 7
  si.update();
  REQUIRE(cell(si, 1, 2) == "F0");
  si.update();
  REQUIRE(cell(si, 1, 2) == ".");
  REQUIRE(si.done());
}
