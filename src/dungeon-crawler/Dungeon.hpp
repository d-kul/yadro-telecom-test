#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

class Dungeon {
public:
  friend class Bot;

  using resource_value_t = std::pair<std::string_view, std::uint32_t>;
  inline static constexpr auto resource_values =
      std::to_array<resource_value_t>(
          {{"iron", 7u}, {"gold", 11u}, {"gems", 23u}, {"exp", 1u}});
  inline static constexpr std::size_t resource_types_n = resource_values.size();

  class Room {
  public:
    friend class Dungeon;

    using resources_t =
        std::array<std::optional<std::uint32_t>, resource_types_n>;

    Room() = default;

  private:
    resources_t resources;

    std::set<int> neighbors;
  };

  Dungeon() = default;

  Dungeon(std::size_t n);

  void resize(std::size_t n);

  void set_room(int room,
                std::array<std::uint32_t, resource_types_n> resources);

  void set_edge(int room_a, int room_b);

  void set_food(std::size_t food);

  void set_target_resource(std::size_t target_resource);

  const Room::resources_t &get_resources(int room) const;

  const std::set<int> &get_neighbors(int room) const;

private:
  std::optional<std::uint32_t> collect_resource(int room,
                                                std::size_t resource_index);

  std::vector<Room> rooms;

  std::size_t food = 0, target_resource = -1;
};
