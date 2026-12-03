CXX = g++
CPPFLAGS = -Wall -Wextra -Wpedantic -std=c++17
CXXFLAGS = $(CPPFLAGS)

namespace_server:namespace_server.cpp
	$(CXX) $(CXXFLAGS) -o namespace_server namespace_server.cpp -I./namespace_server.hpp
	./namespace_server
