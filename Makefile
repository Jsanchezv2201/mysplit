CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pedantic -O2
TARGET = mysplit
SOURCE = mysplit.c

all: $(TARGET)

$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

clean:
	rm -f $(TARGET) $(TARGET).o

install: $(TARGET)
	install -m 755 $(TARGET) /usr/local/bin/

uninstall:
	rm -f /usr/local/bin/$(TARGET)

test: $(TARGET)
	@echo "Creating test file..."
	@dd if=/dev/urandom of=testfile.bin bs=1024 count=10 2>/dev/null
	@echo "Splitting test file into 1KB chunks..."
	@./$(TARGET) 1024 testfile.bin
	@echo "Test complete. Generated files:"
	@ls -lh 0*testfile.bin
	@echo "Cleaning up..."
	@rm -f testfile.bin 0*testfile.bin

.PHONY: all clean install uninstall test
