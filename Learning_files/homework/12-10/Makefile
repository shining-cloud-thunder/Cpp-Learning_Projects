CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -g

Q1_SRCS = q1_abstract_class.cpp session.cpp

all: q1_abstract_class q2_virtual_inherit q3_virtual_dtor

q1_abstract_class: q1_abstract_class.cpp session.cpp q1_abstract_class.hpp session.hpp
	$(CXX) $(CXXFLAGS) -o $@ q1_abstract_class.cpp session.cpp
	./$@ 9000
	rm -f $@

q2_virtual_inherit: q2_virtual_inherit.cpp q2_virtual_inherit.hpp net.hpp
	$(CXX) $(CXXFLAGS) -o $@ q2_virtual_inherit.cpp
	./$@ 9000
	rm -f $@

q3_virtual_dtor: q3_virtual_dtor.cpp q3_virtual_dtor.hpp
	$(CXX) $(CXXFLAGS) -o $@ q3_virtual_dtor.cpp
	./$@
	rm -f $@

session: session.cpp
	$(CXX) $(CXXFLAGS) -o $@ session.cpp -I./session.hpp -I./q1_abstract_class.hpp
	./$@
	rm -f $@



.PHONY: all clean

clean:
	rm -f q1_abstract_class q2_virtual_inherit q3_virtual_dtor

.PHONY: all clean
