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

NATIVE_TARGET = tree_simulator
WASM_JS_TARGET = cpp_utility.js
WASM_BIN_TARGET = cpp_utility.wasm

.PHONY: all native wasm clean

all: native

native: $(NATIVE_TARGET)

$(NATIVE_TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(NATIVE_TARGET)

wasm: $(WASM_JS_TARGET)

$(WASM_JS_TARGET): $(SOURCES) $(HEADERS)
	@if command -v $(EMCC) >/dev/null 2>&1; then \
		echo "Building WebAssembly target with $(EMCC)..."; \
		$(EMCC) $(EMCCFLAGS) $(SOURCES) -o $(WASM_JS_TARGET); \
	else \
		echo "[INFO] emcc toolchain not found in PATH. Make sure Emscripten SDK is activated."; \
	fi

clean:
	rm -f $(NATIVE_TARGET) $(WASM_JS_TARGET) $(WASM_BIN_TARGET) tree_test
