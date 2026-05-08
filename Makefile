CC = gcc
CFLAGS = -Wall -Wextra
LIBS = -lX11

OBJDIR = out
TARGET = $(OBJDIR)/rawgui

all: $(OBJDIR)
	$(CC) main.c -o $(TARGET) $(CFLAGS) $(LIBS)

$(OBJDIR):
	mkdir -p $(OBJDIR)

run: all
	./$(TARGET)

clean:
	rm -rf $(OBJDIR)