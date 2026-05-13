#include "AliceBot.hpp"
#include "Dungeon.hpp"

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <deque>
#include <map>
#include <stdexcept>

namespace {

using namespace std::ranges;

} // namespace

AliceBot::AliceBot(Dungeon &dungeon, std::ostream &out)
    : Bot(dungeon), out(out) {}

void AliceBot::run_impl() {
  food_threshold = (get_food() + 1) / 2;

  bool running = true;
  while (running) {
    switch (state) {
    case State::Explore:
      step_explore();
      break;
    case State::Return:
      step_return();
      break;
    case State::End:
      running = false;
      break;
    }
  }
  print_result();
}

void AliceBot::step_explore() {
  for (auto &&neighbor : get_neighbors()) {
    if (is_visited(neighbor))
      continue;
    go(neighbor);
    collect_most_valuable_resource();
    ensure_food();
    return;
  }
  find_nearest_unvisited_room();
}

void AliceBot::step_return() {
  // make a path in visited rooms
  std::vector<int> path;
  {
    std::map<int, int> prev = {{get_current_room(), -1}};
    std::deque<int> rooms = {get_current_room()};
    while (true) {
      if (rooms.empty()) {
        throw std::runtime_error("invalid state");
      }
      int room = rooms.front();
      rooms.pop_front();
      if (room == 0) {
        while (room != get_current_room()) {
          path.push_back(room);
          room = prev[room];
        }
        break;
      }
      for (auto &&neighbor : get_neighbors(room)) {
        if (prev.count(neighbor) != 0 || !is_visited(neighbor))
          continue;
        rooms.push_back(neighbor);
        prev.emplace(neighbor, room);
      }
    }
  }

  auto has_resources = [&]() -> bool {
    bool result = false;
    for (auto &&resource : get_resources()) {
      result |= resource.has_value();
    }
    return result;
  };

  // step through the path
  while (!path.empty()) {
    int room = path.back();
    path.pop_back();
    bool previously_unvisited = !is_visited(room);
    go(room);
    if (previously_unvisited) {
      collect_most_valuable_resource();
    }
    std::size_t extra_food = path.size() - get_food();

    while (extra_food != 0 && has_resources()) {
      collect_most_valuable_resource();
      extra_food = path.size() - get_food();
    }
  }

  state = State::End;
}

bool AliceBot::find_nearest_unvisited_room() {
  std::map<int, int> prev = {{get_current_room(), -1}};
  std::deque<int> rooms = {get_current_room()};
  int room = get_current_room();
  while (true) {
    if (rooms.empty()) {
      state = State::Return;
      return false;
    }
    int room = rooms.front();
    rooms.pop_front();
    if (!is_visited(room)) {
      break;
    }
    for (auto &&neighbor : get_neighbors(room)) {
      if (prev.count(neighbor) != 0)
        continue;
      rooms.push_back(neighbor);
      prev[neighbor] = room;
    }
  }
  std::vector<int> path;
  while (room != get_current_room()) {
    path.push_back(room);
    room = prev[room];
  }
  while (!path.empty()) {
    go(path.back());
    path.pop_back();
    if (!ensure_food())
      return false;
    // если бот уже посетил комнату, надо ли собирать ресурс?
    if (!collect_most_valuable_resource())
      return false;
  }
  return true;
}

bool AliceBot::collect_most_valuable_resource() {
  auto resources = get_resources();

  std::uint32_t max_resource_value;
  auto max_it = resources.end();
  for (std::size_t i = 0; i < resources.size(); i++) {
    if (!resources[i])
      continue;
    auto resource_value = resources[i].value() * get_resource_value(i);
    if (max_it == resources.end() || max_resource_value < resource_value) {
      max_it = resources.begin() + i;
      max_resource_value = resource_value;
    }
  }
  if (max_it != resources.end() && max_resource_value != 0) {
    collect_resource(max_it - resources.cbegin());
  }
  return ensure_food();
}

bool AliceBot::ensure_food() {
  if (state != State::Explore)
    return true;
  if (get_food() > food_threshold)
    return true;
  state = State::Return;
  return false;
}

std::uint32_t AliceBot::get_resource_value(std::size_t resource) {
  return Dungeon::resource_values.at(resource).second *
         (get_target_resource() == resource ? 2 : 1);
}

void AliceBot::go(int room) {
  out << "go " << room << std::endl;
  Bot::go(room);
  if (get_current_room() != 0) {
    print_state();
  }
}

void AliceBot::collect_resource(std::size_t resource_index) {
  out << "collect " << Dungeon::resource_values.at(resource_index).first
      << std::endl;
  Bot::collect_resource(resource_index);
  print_state();
}

void AliceBot::print_state() {
  out << "state " << get_current_room();
  for (auto &&resource : get_resources()) {
    out << " " << (resource ? std::to_string(resource.value()) : "_");
  }
  out << std::endl;
}

void AliceBot::print_result() {
  out << "result ";
  std::uint32_t total_value = 0;
  const auto &resources_collected = get_resources_collected();
  for (std::size_t i = 0; i < resources_collected.size(); i++) {
    out << resources_collected[i] << " ";
    total_value += resources_collected[i] * get_resource_value(i);
  }
  out << total_value << std::endl;
}
