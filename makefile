CC = gcc
CFLAGS = -Wall -Wextra -g
TARGET = inverted_search.out

# All source files (removed utility.o)
OBJS = main.o create_database.o save.o search_word.o search_char.o \
       validate.o update.o display.o

DEPS = inverted_search.h

# ---------------- Build Rules ----------------

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

main.o: main.c $(DEPS)
	$(CC) $(CFLAGS) -c main.c -o main.o

create_database.o: create_database.c $(DEPS)
	$(CC) $(CFLAGS) -c create_database.c -o create_database.o

save.o: save.c $(DEPS)
	$(CC) $(CFLAGS) -c save.c -o save.o

search_word.o: search_word.c $(DEPS)
	$(CC) $(CFLAGS) -c search_word.c -o search_word.o

search_char.o: search_char.c $(DEPS)
	$(CC) $(CFLAGS) -c search_char.c -o search_char.o

validate.o: validate.c $(DEPS)
	$(CC) $(CFLAGS) -c validate.c -o validate.o

display.o: display.c $(DEPS)
	$(CC) $(CFLAGS) -c display.c -o display.o

update.o: update.c $(DEPS)
	$(CC) $(CFLAGS) -c update.c -o update.o

# ---------------- Utility Commands ----------------

run: $(TARGET)
	./$(TARGET) file1.txt file2.txt

clean:
	rm -f $(OBJS) $(TARGET)

rebuild: clean $(TARGET)
