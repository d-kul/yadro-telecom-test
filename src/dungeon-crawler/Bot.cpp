#include "Bot.hpp"

#include <stdexcept>

void Bot::run() {
  this->target_resource = dungeon.target_resource;
  this->food = dungeon.food;
  current_room = 0;

  accessible = visited = {0};
  collected.clear();
  set_visited(0);

  run_impl();

  if (current_room != 0) {
    throw std::runtime_error("The bot hasn't finished at the starting room");
  }
}

Bot::Bot(Dungeon &dungeon) : dungeon(dungeon) {}

const Bot::resources_collected_t &Bot::get_resources_collected() const {
  return resources_collected;
}

std::size_t Bot::get_target_resource() const { return target_resource; }

std::size_t Bot::get_food() const { return food; }

int Bot::get_current_room() const { return current_room; }

const std::set<int> &Bot::get_visited() const { return visited; }

const std::set<int> &Bot::get_accessible() const { return accessible; }

bool Bot::is_visited(int room) const { return visited.count(room); }

bool Bot::is_accessible(int room) const { return accessible.count(room); }

bool Bot::is_neighbor(int room) const { return get_neighbors().count(room); }

const Bot::resources_t &Bot::get_resources(int room) const {
  if (visited.contains(room) == 0) {
    throw std::runtime_error("This room hasn't been visited yet");
  }
  return dungeon.get_resources(room);
}

const Bot::resources_t &Bot::get_resources() const {
  return get_resources(current_room);
}

const std::set<int> &Bot::get_neighbors(int room) const {
  if (accessible.contains(room) == 0) {
    throw std::runtime_error("This room isn't visible");
  }
  return dungeon.get_neighbors(room);
}

const std::set<int> &Bot::get_neighbors() const {
  return get_neighbors(current_room);
}

void Bot::collect_resource(std::size_t resource_index) {
  auto resource = dungeon.collect_resource(current_room, resource_index);
  if (resource) {
    if (collected.count(current_room)) {
      spend_food();
    } else {
      collected.insert(current_room);
    }
    resources_collected.at(resource_index) += *resource;
  }
}

void Bot::go(int room) {
  if (room == current_room)
    return;
  spend_food();
  if (!is_neighbor(room))
    throw std::runtime_error("This room isn't accessible");
  if (!is_visited(room))
    set_visited(room);
  current_room = room;
}

void Bot::set_visited(int room) {
  visited.insert(room);
  auto &neighbors = get_neighbors(room);
  accessible.insert(neighbors.begin(), neighbors.end());
}

void Bot::spend_food() {
  if (food == 0)
    throw std::runtime_error("No available food left");
  food--;
}
