# Makefile for File System Simulator & WebAssembly Build

CXX ?= g++
CXXFLAGS ?= -std=c++17 -O3 -Wall

EMCC ?= emcc
EMCCFLAGS ?= -std=c++17 -O3 \
             -s WASM=1 \
             -s MODULARIZE=1 \
             -s EXPORT_NAME='CppUtilityModule' \
             -s EXPORTED_RUNTIME_METHODS='["ccall","cwrap"]' \
             -s EXIT_RUNTIME=1

SOURCES = main.cpp
HEADERS = Tree.h globals.h

BUILD_DIR = build
NATIVE_BUILD_DIR = $(BUILD_DIR)/native
WASM_BUILD_DIR = $(BUILD_DIR)/wasm

NATIVE_TARGET = $(NATIVE_BUILD_DIR)/tree_simulator
WASM_JS_TARGET = $(WASM_BUILD_DIR)/cpp_utility.js
WASM_BIN_TARGET = $(WASM_BUILD_DIR)/cpp_utility.wasm

.PHONY: all native wasm clean

all: native wasm

native: $(NATIVE_TARGET)

$(NATIVE_TARGET): $(SOURCES) $(HEADERS)
	@mkdir -p $(NATIVE_BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(NATIVE_TARGET)

wasm: $(WASM_JS_TARGET)

$(WASM_JS_TARGET): $(SOURCES) $(HEADERS)
	@if command -v $(EMCC) >/dev/null 2>&1; then \
		mkdir -p $(WASM_BUILD_DIR); \
		echo "Building WebAssembly target into $(WASM_BUILD_DIR) with $(EMCC)..."; \
		$(EMCC) $(EMCCFLAGS) $(SOURCES) -o $(WASM_JS_TARGET); \
	else \
		echo "[INFO] emcc toolchain not found in PATH. Make sure Emscripten SDK is activated."; \
	fi

clean:
	rm -rf $(BUILD_DIR) cpp_utility.js cpp_utility.wasm tree_simulator tree_test
