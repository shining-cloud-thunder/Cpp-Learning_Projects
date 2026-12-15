CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic

TARGETS = q1_config_loader q2_file_logger q3_stat_file q4_session_pool \
          q5_room_session q6_startup recv_buffer

all: $(TARGETS)

q1_config_loader: q1_config_loader.cpp config_loader.hpp
	$(CXX) $(CXXFLAGS) -o $@ q1_config_loader.cpp

q2_file_logger: q2_file_logger.cpp file_logger.hpp
	$(CXX) $(CXXFLAGS) -o $@ q2_file_logger.cpp

q3_stat_file: q3_stat_file.cpp
	$(CXX) $(CXXFLAGS) -o $@ q3_stat_file.cpp

q4_session_pool: q4_session_pool.cpp session_pool.hpp
	$(CXX) $(CXXFLAGS) -o $@ q4_session_pool.cpp

q5_room_session: q5_room_session.cpp
	$(CXX) $(CXXFLAGS) -o $@ q5_room_session.cpp

q6_startup: q6_startup.cpp config_loader.hpp file_logger.hpp session_pool.hpp
	$(CXX) $(CXXFLAGS) -o $@ q6_startup.cpp

recv_buffer: recv_buffer.cpp
	$(CXX) $(CXXFLAGS) -o $@ recv_buffer.cpp

clean:
	rm -f $(TARGETS)

.PHONY: all clean
