#include <cstdlib>
#include <iostream>
#include <variant>

#include "Workshop.hpp"

int main(int argc, char **argv) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <input file>" << std::endl;
    return EXIT_FAILURE;
  }

  Workshop workshop;

  std::string error_line;
  workshop.read_file(argv[1], error_line);

  if (!error_line.empty()) {
    std::cerr << error_line << std::endl;
    return EXIT_FAILURE;
  }

  while (!workshop.schedule_empty()) {
    Event event = workshop.schedule_pop();
    std::visit(
        [&]<typename T>(const T &e) {
          if constexpr (std::is_same_v<T, Event::Start>) {
            std::cout << "start " << event.time << " " << e.product << " "
                      << e.op_type << " " << e.machine << std::endl;
            workshop.dequeue(e.machine);
          } else if constexpr (std::is_same_v<T, Event::Finish>) {
            std::cout << "finish " << event.time << " " << e.product << " "
                      << e.op_type << " " << e.machine << std::endl;
            workshop.finish_product(event.time, e.machine);
          } else if constexpr (std::is_same_v<T, Event::Ready>) {
            std::cout << "ready " << event.time << " " << e.product << " "
                      << e.machine << std::endl;
            workshop.ready_product(event.time);
          } else if constexpr (std::is_same_v<T, Event::Wait>) {
            std::cout << "wait " << event.time << " " << e.product << " "
                      << e.op_type << " " << e.machine << " " << e.queue_length
                      << std::endl;
            workshop.enqueue(Product{e.product, e.op_type}, e.machine);
          } else {
            std::cout << "stop " << event.time << std::endl;
          }
        },
        event.value);
  }
}
