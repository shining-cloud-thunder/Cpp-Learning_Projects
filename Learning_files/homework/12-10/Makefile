CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -g

all: q1_abstract_class q2_virtual_inherit q3_virtual_dtor

q1_abstract_class: q1_abstract_class.cpp q1_abstract_class.hpp session.hpp
	$(CXX) $(CXXFLAGS) -o $@ q1_abstract_class.cpp
	./$@ 9000
	rm -f $@

q2_virtual_inherit: q2_virtual_inherit.cpp q2_virtual_inherit.hpp net.hpp
	$(CXX) $(CXXFLAGS) -o $@ q2_virtual_inherit.cpp
	./$@ 9000
	rm -f $@

q3_virtual_dtor: q3_virtual_dtor.cpp q3_virtual_dtor.hpp
	$(CXX) $(CXXFLAGS) -o $@ q3_virtual_dtor.cpp

clean:
	rm -f q1_abstract_class q2_virtual_inherit q3_virtual_dtor

.PHONY: all clean
