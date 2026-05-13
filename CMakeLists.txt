cmake_minimum_required(VERSION 4.0..4.1.2)
project(telecom-test)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(dungeon-crawler
  src/dungeon-crawler/Dungeon.hpp
  src/dungeon-crawler/Dungeon.cpp
  src/dungeon-crawler/Bot.hpp
  src/dungeon-crawler/Bot.cpp
  src/dungeon-crawler/AliceBot.hpp
  src/dungeon-crawler/AliceBot.cpp
  src/dungeon-crawler/main.cpp)
target_include_directories(dungeon-crawler PRIVATE src/dungeon-crawler)

add_executable(production-workshop
  src/production-workshop/Workshop.hpp
  src/production-workshop/Workshop.cpp
  src/production-workshop/main.cpp)
target_include_directories(dungeon-crawler PRIVATE src/production-workshop)
