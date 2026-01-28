# ============================================================
# Project: TS-7970 GPIO Stack
# OS:      QNX Neutrino 6.6
# Arch:    ARMv7
# ============================================================

# -------- Toolchain --------
QCC     = qcc
TARGET  = -Vgcc_ntoarmv7le

# -------- Directories --------
BUILD_DIR := build
SRC_DIR   := src
API_DIR   := api
TOOLS_DIR := tools
EX_DIR    := examples
INC_DIR   := include

# -------- Flags --------
CFLAGS   = -O2 -Wall -std=c99 -I$(INC_DIR)
CXXFLAGS = -O2 -Wall -I$(INC_DIR)
LDFLAGS  =

# ============================================================
# Sources
# ============================================================

# --- HAL (C) ---
HAL_SRC     = $(SRC_DIR)/gpio_hal.c
BOARD_SRC   = $(SRC_DIR)/board_ts7970.c

# --- API (C++) ---
GPIO_API_SRC = $(API_DIR)/gpio_api.cpp
PWM_API_SRC  = $(API_DIR)/pwm_api.cpp

# --- CLI (C++) ---
GPIOCTL_SRC = $(TOOLS_DIR)/gpioctl.cpp

# --- Examples (C++) ---
BLINK_SRC   = $(EX_DIR)/blink.cpp
PWM_EX_SRC  = $(EX_DIR)/pwm_yellow.cpp
READ_SRC    = $(EX_DIR)/read_button.cpp

# ============================================================
# Objects (build/)
# ============================================================

HAL_OBJ        = $(BUILD_DIR)/gpio_hal.o
BOARD_OBJ      = $(BUILD_DIR)/board_ts7970.o
GPIO_API_OBJ   = $(BUILD_DIR)/gpio_api.o
PWM_API_OBJ    = $(BUILD_DIR)/pwm_api.o
GPIOCTL_OBJ    = $(BUILD_DIR)/gpioctl.o
BLINK_OBJ      = $(BUILD_DIR)/blink.o
PWM_EX_OBJ     = $(BUILD_DIR)/pwm_yellow.o
READ_OBJ       = $(BUILD_DIR)/read_button.o

# ============================================================
# Binaries (final executables)
# ============================================================

BIN_GPIOCTL = $(BUILD_DIR)/gpioctl
BIN_BLINK   = $(BUILD_DIR)/blink_green
BIN_PWM     = $(BUILD_DIR)/pwm_yellow
BIN_READ    = $(BUILD_DIR)/read_button

# ============================================================
# Default target
# ============================================================

all: $(BIN_GPIOCTL) $(BIN_BLINK) $(BIN_PWM) $(BIN_READ)

# ============================================================
# Build directory
# ============================================================

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# ============================================================
# gpioctl CLI
# ============================================================

$(BIN_GPIOCTL): \
	$(HAL_OBJ) \
	$(BOARD_OBJ) \
	$(GPIO_API_OBJ) \
	$(PWM_API_OBJ) \
	$(GPIOCTL_OBJ)
	$(QCC) $(TARGET) $^ -o $@ $(LDFLAGS)

# ============================================================
# Examples
# ============================================================

$(BIN_BLINK): \
	$(HAL_OBJ) \
	$(BOARD_OBJ) \
	$(GPIO_API_OBJ) \
	$(BLINK_OBJ)
	$(QCC) $(TARGET) $^ -o $@ $(LDFLAGS)

$(BIN_PWM): \
	$(HAL_OBJ) \
	$(BOARD_OBJ) \
	$(GPIO_API_OBJ) \
	$(PWM_API_OBJ) \
	$(PWM_EX_OBJ)
	$(QCC) $(TARGET) $^ -o $@ $(LDFLAGS)

$(BIN_READ): \
	$(HAL_OBJ) \
	$(BOARD_OBJ) \
	$(GPIO_API_OBJ) \
	$(READ_OBJ)
	$(QCC) $(TARGET) $^ -o $@ $(LDFLAGS)

# ============================================================
# Compile rules
# ============================================================

$(BUILD_DIR)/gpio_hal.o: $(HAL_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/board_ts7970.o: $(BOARD_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/gpio_api.o: $(GPIO_API_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/pwm_api.o: $(PWM_API_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/gpioctl.o: $(GPIOCTL_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/blink.o: $(BLINK_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/pwm_yellow.o: $(PWM_EX_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/read_button.o: $(READ_SRC) | $(BUILD_DIR)
	$(QCC) $(TARGET) $(CXXFLAGS) -c $< -o $@

# ============================================================
# Clean
# ============================================================

clean:
	rm -rf $(BUILD_DIR) \
	       $(BIN_GPIOCTL) \
	       $(BIN_BLINK) \
	       $(BIN_PWM) \
	       $(BIN_READ)

.PHONY: all clean
