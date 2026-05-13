#pragma once

#include <cstddef>
#include <set>

#include "Dungeon.hpp"

class Bot {
public:
  using resources_t = Dungeon::Room::resources_t;
  using resources_collected_t =
      std::array<std::uint32_t, Dungeon::resource_values.size()>;

  virtual ~Bot() = default;

  void run();

protected:
  Bot(Dungeon &dungeon);

  const resources_collected_t &get_resources_collected() const;

  std::size_t get_target_resource() const;

  std::size_t get_food() const;

  int get_current_room() const;

  const std::set<int> &get_visited() const;

  const std::set<int> &get_accessible() const;

  bool is_visited(int room) const;

  bool is_accessible(int room) const;

  bool is_neighbor(int room) const;

  const resources_t &get_resources(int room) const;

  const resources_t &get_resources() const;

  const std::set<int> &get_neighbors(int room) const;

  const std::set<int> &get_neighbors() const;

  void collect_resource(std::size_t resource_index);

  void go(int room);

  virtual void run_impl() = 0;

private:
  void set_visited(int room);

  void spend_food();

  Dungeon &dungeon;

  std::size_t target_resource = -1;

  std::size_t food = 0;

  int current_room = 0;
  std::set<int> visited, accessible, collected;

  resources_collected_t resources_collected;
};
