CC := g++
TARGET := program
INC_DIR := include
SRC_DIR := src/
BUILD_DIR := build/

CFLAGS := -Wall -Wextra -Wpedantic -MMD -MP -std=c++20 -I$(INC_DIR)
LDFLAGS := 
LDLIBS := -lGLEW -lglfw -lGL -ldl -lpthread

SRCS := $(shell find $(SRC_DIR) -name '*.cpp')
OBJS := $(SRCS:$(SRC_DIR)%.cpp=$(BUILD_DIR)%.o)
DEPS := $(OBJS:.o=.d)


all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $(OBJS) -o $@ $(LDLIBS)

$(BUILD_DIR)%.o: $(SRC_DIR)%.cpp
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

-include $(DEPS)

clean:
	rm -rf $(BUILD_DIR) $(TARGET)

.PHONY: all clean
