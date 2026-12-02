CXX      = g++
CXXFLAGS = -Wall

namespace_server: namespace_server.cpp
	@$(CXX) $(CXXFLAGS) -o namespace_server namespace_server.cpp -I./namespace_server.hpp
	@./namespace_server
	@rm -f namespace_server
