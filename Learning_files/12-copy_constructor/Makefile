CC = g++
CFLAGS = -Wall -Wextra -Wpedantic -std=c++17

copy_constructor_test: copy_constructor_test.cpp
	@$(CC) $(CFLAGS) $(LDFLAGS) copy_constructor_test.cpp -o copy_constructor_test
	@./copy_constructor_test
	@rm -f copy_constructor_test


message_test: Message_test.cpp
	@$(CC) $(CFLAGS) $(LDFLAGS) Message_test.cpp -o Message_test -I.
	@./Message_test
	@rm -f Message_test
