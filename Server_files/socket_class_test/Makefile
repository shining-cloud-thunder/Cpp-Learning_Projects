CC = g++
CFLAGS = -Wall -Wextra -Wpedantic -std=c++17
LDFLAGS = -lpthread
TARGET = socket_class_test

socket_class_test:socket_class_test.cpp socket_class_test.hpp
	@$(CC) $(CFLAGS) -o $(TARGET) socket_class_test.cpp
	@./$(TARGET)
	@rm -f $(TARGET)