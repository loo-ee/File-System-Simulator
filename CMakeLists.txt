cmake_minimum_required(VERSION 3.10)
project(FileSystemSimulator VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SOURCES main.cpp)
set(HEADERS Tree.h globals.h)

add_executable(tree_simulator ${SOURCES} ${HEADERS})

if(EMSCRIPTEN)
    set_target_properties(tree_simulator PROPERTIES
        OUTPUT_NAME "cpp_utility"
        SUFFIX ".js"
        LINK_FLAGS "-s WASM=1 -s MODULARIZE=1 -s EXPORT_NAME='CppUtilityModule' -s EXPORTED_RUNTIME_METHODS='[\"ccall\",\"cwrap\"]' -O3"
    )
endif()
