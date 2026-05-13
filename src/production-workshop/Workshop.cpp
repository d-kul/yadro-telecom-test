#include "Workshop.hpp"

#include <fstream>
#include <stdexcept>

void Workshop::read_file(std::filesystem::path file, std::string &error_line) {
  std::ifstream fin(file);
  std::istringstream in;

  auto next_line = [&]() {
    std::string line;
    std::getline(fin, line);
    in = std::istringstream{std::move(line)};
  };

  auto check_range = [&](std::uint64_t a, std::uint64_t low, std::uint64_t high,
                         std::string_view name) {
    if (a < low || high < a) {
      throw std::out_of_range(name.data());
    }
  };

  try {
    next_line();
    std::uint32_t m, n;
    in >> m >> n;
    check_range(m, 1, 100, "m");
    check_range(n, 1, 100, "n");

    machines.resize(n);

    for (std::size_t i = 0; i < m - 1; i++) {
      next_line();
      for (std::size_t j = 0; j < n; j++) {
        machines[j].op_time.resize(m - 1);
        if (!(in >> machines[j].op_time[i])) {
          throw std::runtime_error("reading");
        }
        check_range(machines[j].op_time[i], 0, 10'000, "T_i,j");
      }
    }

    std::uint64_t s = 0;
    for (std::size_t j = 0; j < n; j++) {
      next_line();
      std::uint64_t q;
      if (!(in >> q)) {
        throw std::runtime_error("reading");
      }
      check_range(q, 0, 100'000, "q_j");
      for (std::size_t p = 0; p < q; p++) {
        std::uint64_t a;
        if (!(in >> a)) {
          throw std::runtime_error("reading");
        }
        check_range(a, 0, m - 2, "a_j,p");
        enqueue(Product{s + p, a}, j);
      }
      s += q;
    }
    check_range(s, 0, 100'000, "s");

  } catch (...) {
    error_line = std::move(in).str();
  }
}

void Workshop::enqueue(Product product, std::size_t j) {
  machines[j].input.emplace_back(std::move(product));
  schedule.emplace(machines[j].end_wait_time,
                   Event::Start{{j, product.id}, product.type});
  machines[j].end_wait_time += machines[j].op_time[product.type];
  schedule.emplace(machines[j].end_wait_time,
                   Event::Finish{{j, product.id}, product.type});
}

void Workshop::dequeue(std::size_t j) {
  machines[j].current_product = machines[j].input.front();
  machines[j].input.pop_front();
  machines[j].start_wait_time +=
      machines[j].op_time[machines[j].current_product->type];
}

Event Workshop::schedule_pop() {
  auto it = schedule.begin();
  Event event = *it;
  schedule.erase(it);
  return event;
}

bool Workshop::schedule_empty() { return schedule.empty(); }

void Workshop::finish_product(Machine::time_point_t t, std::size_t j) {
  Product product = machines[j].current_product.value();
  machines[j].current_product.reset();
  machines[j].current_product.reset();
  if (product.type == machines[j].op_time.size() - 1) {
    schedule.emplace(t, Event::Ready{{j, product.id}});
    return;
  }

  std::size_t next_machine = -1;
  Machine::time_point_t min_wait_time;
  for (std::size_t i = 0; i < machines.size(); i++) {
    Machine::time_point_t wait_time =
        machines[i].end_wait_time - machines[i].start_wait_time;
    if (next_machine == -1 || wait_time < min_wait_time) {
      next_machine = i;
      min_wait_time = wait_time;
    }
  }
  schedule.emplace(t, Event::Wait{{next_machine, product.id},
                                  product.type + 1,
                                  machines[next_machine].input.size()});
}

void Workshop::ready_product(Machine::time_point_t t) {
  if (schedule.empty()) {
    schedule.emplace(t, Event::Stop{});
  }
}
