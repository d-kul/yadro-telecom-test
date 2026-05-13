#include <algorithm>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <iterator>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

#include "AliceBot.hpp"
#include "Bot.hpp"
#include "Dungeon.hpp"

void read_file(Dungeon &dungeon, const char *path, std::string &error_line) {
  constexpr static std::size_t max_value = 255;

  std::ifstream fin(path);
  std::istringstream in;

  auto next_line = [&]() {
    std::string line;
    std::getline(fin, line);
    in = std::istringstream{std::move(line)};
  };

  try {
    next_line();
    std::uint32_t n;
    in >> n;
    if (n < 1 || max_value < n) {
      throw std::out_of_range("n");
    }

    dungeon.resize(n + 1);

    for (std::uint32_t i = 0; i <= n; i++) {
      next_line();
      std::uint32_t room;
      in >> room;
      if (n < room) {
        throw std::out_of_range("room");
      }

      int neighbor;
      while (true) {
        in >> neighbor;
        if (n < neighbor) {
          throw std::out_of_range("neighbor");
        }
        dungeon.set_edge(room, neighbor);
        if (in.peek() == ',') {
          in.get();
        } else if (in.peek() == ' ') {
          break;
        } else {
          throw std::runtime_error("invalid character");
        }
      }

      std::uint32_t iron, gold, gems, exp;
      in >> iron >> gold >> gems >> exp;
      if (max_value < iron || max_value < gold || max_value < gems ||
          max_value < exp) {
        throw std::out_of_range("resource");
      }

      dungeon.set_room(room, {iron, gold, gems, exp});
    }

    next_line();
    std::string resource;
    std::size_t food;
    in >> food >> resource;
    dungeon.set_food(food);
    if (food < 2 || max_value < food) {
      throw std::out_of_range("food");
    }

    if (auto it = std::ranges::find(Dungeon::resource_values, resource,
                                    [](auto &&e) { return e.first; });
        it != Dungeon::resource_values.end()) {
      dungeon.set_target_resource(
          std::distance(Dungeon::resource_values.begin(), it));
    } else {
      throw std::runtime_error("invalid resource: " + resource);
    }
  } catch (...) {
    error_line = std::move(in).str();
  }
}

int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <input file>" << std::endl;
    return EXIT_FAILURE;
  }

  Dungeon dungeon;

  std::ofstream fout("result.txt");

  std::string error_line;
  read_file(dungeon, argv[1], error_line);

  if (!error_line.empty()) {
    fout << error_line << std::endl;
    return EXIT_FAILURE;
  }

  try {
    std::unique_ptr<Bot> bot = std::make_unique<AliceBot>(dungeon, fout);
    bot->run();
  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
    return EXIT_FAILURE;
  }

  return EXIT_SUCCESS;
}
