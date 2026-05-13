#include "Dungeon.hpp"

Dungeon::Dungeon(std::size_t n) : rooms(n) {}

void Dungeon::resize(std::size_t n) { rooms.resize(n); }

void Dungeon::set_room(int room,
                       std::array<std::uint32_t, resource_types_n> resources) {
  for (std::size_t i = 0; i < resource_types_n; i++) {
    rooms.at(room).resources[i] = resources[i];
  }
}

void Dungeon::set_edge(int room_a, int room_b) {
  rooms.at(room_a).neighbors.insert(room_b);
  rooms.at(room_b).neighbors.insert(room_a);
}

void Dungeon::set_food(std::size_t food) { this->food = food; }

void Dungeon::set_target_resource(std::size_t target_resource) {
  this->target_resource = target_resource;
}

const Dungeon::Room::resources_t &Dungeon::get_resources(int room) const {
  return rooms.at(room).resources;
}

const std::set<int> &Dungeon::get_neighbors(int room) const {
  return rooms.at(room).neighbors;
}

std::optional<std::uint32_t>
Dungeon::collect_resource(int room, std::size_t resource_index) {
  auto &r = rooms.at(room).resources.at(resource_index);
  auto rc = r;
  r.reset();
  return rc;
}
