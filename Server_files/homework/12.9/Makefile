CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -g
INC = -I../net_class_integration

all: q1_server q2_multi_inherit q3_operator q4_friend

q1_server: q1_server.cpp ../net_class_integration/net_class_integration.hpp
	$(CXX) $(CXXFLAGS) $(INC) -o $@ q1_server.cpp

q2_multi_inherit: q2_multi_inherit.cpp
	$(CXX) $(CXXFLAGS) -o $@ q2_multi_inherit.cpp

q3_operator: q3_operator.cpp ../net_class_integration/net_class_integration.hpp
	$(CXX) $(CXXFLAGS) $(INC) -o $@ q3_operator.cpp

q4_friend: q4_friend.cpp ../net_class_integration/net_class_integration.hpp
	$(CXX) $(CXXFLAGS) $(INC) -o $@ q4_friend.cpp

clean:
	rm -f q1_server q2_multi_inherit q3_operator q4_friend

.PHONY: all clean
