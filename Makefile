# FreeRTOS-Kernel 目录
FREERTOS_KERNEL := $(HOME)/Documents/learn_FreeRTOS/FreeRTOS-Kernel

# 工具链
CC      := gcc
CFLAGS  := -Wall -Wextra -g -O0
LDFLAGS := -pthread

# 输出
BUILD_DIR := build
TARGET    := $(BUILD_DIR)/sys2_demo

# FreeRTOS 内核源文件
KERNEL_SRC := \
    $(FREERTOS_KERNEL)/tasks.c \
    $(FREERTOS_KERNEL)/queue.c \
    $(FREERTOS_KERNEL)/list.c \
    $(FREERTOS_KERNEL)/timers.c \
    $(FREERTOS_KERNEL)/event_groups.c \
    $(FREERTOS_KERNEL)/stream_buffer.c

# Posix 端口
PORT_SRC := \
    $(FREERTOS_KERNEL)/portable/ThirdParty/GCC/Posix/port.c \
    $(FREERTOS_KERNEL)/portable/ThirdParty/GCC/Posix/utils/wait_for_event.c

# 内存管理（选一个即可，heap_4 最常用）
HEAP_SRC := $(FREERTOS_KERNEL)/portable/MemMang/heap_4.c

# 你的应用代码
APP_SRC := my_sys2.c

# 头文件路径
INCLUDES := \
    -I. \
    -I$(FREERTOS_KERNEL)/include \
    -I$(FREERTOS_KERNEL)/portable/ThirdParty/GCC/Posix \
    -I$(FREERTOS_KERNEL)/portable/ThirdParty/GCC/Posix/utils

# 所有源文件
SRC := $(KERNEL_SRC) $(PORT_SRC) $(HEAP_SRC) $(APP_SRC)

# 目标文件
OBJ := $(SRC:%.c=$(BUILD_DIR)/%.o)

# 默认目标
all: $(TARGET)

$(TARGET): $(OBJ)
	@mkdir -p $(dir $@)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)
	@echo "编译完成: $@"

# 编译规则
$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# 清理
clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean