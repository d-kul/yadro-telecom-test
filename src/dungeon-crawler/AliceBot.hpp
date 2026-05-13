#pragma once

#include <ostream>

#include "Bot.hpp"

class AliceBot final : public Bot {
public:
  AliceBot(Dungeon &dungeon, std::ostream &out);

protected:
  void run_impl() override;

private:
  void step_explore();

  void step_return();

  bool collect_most_valuable_resource();

  bool find_nearest_unvisited_room();

  bool ensure_food();

  std::uint32_t get_resource_value(std::size_t resource);

  void go(int room);

  void collect_resource(std::size_t resource_index);

  void print_state();

  void print_result();

  std::ostream &out;

  enum class State { Explore, Return, End } state = State::Explore;

  std::size_t food_threshold;
};
