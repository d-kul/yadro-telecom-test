#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <filesystem>
#include <optional>
#include <set>
#include <variant>
#include <vector>

struct Product {
  std::size_t id;
  std::size_t type;
};

struct Machine {
  using time_point_t = std::uint64_t;

  std::deque<Product> input;
  std::optional<Product> current_product;
  time_point_t start_wait_time = 0;
  time_point_t end_wait_time = 0;
  std::vector<time_point_t> op_time;
};

struct Event {
  struct Base {
    std::size_t machine;
    std::size_t product;
  };

  struct Start : public Base {
    std::size_t op_type;
  };

  struct Finish : public Base {
    std::size_t op_type;
  };

  struct Ready : public Base {};

  struct Wait : public Base {
    std::size_t op_type;
    std::size_t queue_length;
  };

  struct Stop {};

  Machine::time_point_t time;
  std::variant<Finish, Wait, Ready, Start, Stop> value;

  friend bool operator<(const Event::Base &a, const Event::Base &b) {
    return a.machine != b.machine ? a.machine < b.machine
                                  : a.product < b.product;
  }

  friend bool operator<(const Event::Stop &a, const Event::Stop &b) {
    return false;
  }

  friend bool operator<(const Event &a, const Event &b) {
    return a.time != b.time ? a.time < b.time : a.value < b.value;
  }
};

class Workshop {
public:
  void read_file(std::filesystem::path file, std::string &error_line);

  void enqueue(Product product, std::size_t j);

  void dequeue(std::size_t j);

  Event schedule_pop();

  bool schedule_empty();

  void finish_product(Machine::time_point_t t, std::size_t j);

  void ready_product(Machine::time_point_t t);

private:
  std::vector<Machine> machines;
  std::set<Event> schedule;
};
