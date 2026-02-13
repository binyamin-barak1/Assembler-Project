CC = gcc
CFLAGS = -Wall -ansi -pedantic

SOURCES = main.c \
          second_pass.c \
          instructions.c \
          symbol_table.c \
          writeFiles.c \
          preprocessor.c \
          parser.c \
          labels.c \
          directives.c

OBJECTS = $(SOURCES:.c=.o)

EXEC = assembler

.PHONY: all clean

all: $(EXEC)
	@echo "[INFO] The project was compiled successfully!"]

$(EXEC): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJECTS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXEC)
	@echo "[INFO] The directory has been cleaned!"
