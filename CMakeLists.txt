cmake_minimum_required(VERSION 3.21)
project(Aizo2)

set(CMAKE_CXX_STANDARD 17)
set (CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -static-libstdc++ -static-libgcc -static")
add_executable(Aizo2 main.cpp Graph.cpp Graph.h Utils.cpp Utils.h Algorithms.cpp Algorithms.h)
