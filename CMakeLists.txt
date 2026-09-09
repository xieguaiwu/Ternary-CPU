cmake_minimum_required(VERSION 3.16)
project(TritonSim VERSION 0.3.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# --- Options ---
option(ENABLE_GEM5 "Build with gem5 integration" OFF)
option(ENABLE_TESTS "Build unit tests" ON)
option(ENABLE_POWER_MODEL "Build power model module" ON)

# --- Dependencies ---
find_package(PkgConfig QUIET)

# Optional: yaml-cpp for config parsing
find_package(yaml-cpp QUIET)
if(NOT yaml-cpp_FOUND)
    message(STATUS "yaml-cpp not found; using built-in simple config parser")
endif()

# Optional: gem5 (only if ENABLE_GEM5)
if(ENABLE_GEM5)
    find_package(gem5 REQUIRED)
    message(STATUS "Building with gem5 integration")
endif()

# --- Sources ---
set(TRITON_SOURCES
    src/isa/insn.h
    src/isa/rv32i_decoder.h
    src/isa/rv32i_decoder.cpp
    src/isa/t20m_decoder.h
    src/isa/t20m_decoder.cpp
    src/isa/t27m_decoder.h
    src/isa/t27m_decoder.cpp
    src/isa/isa_factory.h
    src/isa/isa_factory.cpp
    src/alu/alu_base.h
    src/alu/alu_base.cpp
    src/alu/ternary_alu.h
    src/alu/ternary_alu.cpp
    src/mem/ternary_bridge.h
    src/mem/ternary_bridge.cpp
    src/util/trit_word.h
    src/util/config.h
    src/util/config.cpp
)

set(TRITON_HEADERS
    src/isa/insn.h
    src/isa/rv32i_decoder.h
    src/isa/t20m_decoder.h
    src/isa/t27m_decoder.h
    src/alu/alu_base.h
    src/alu/ternary_alu.h
    src/mem/ternary_bridge.h
    src/util/trit_word.h
    src/util/config.h
)

# --- Library ---
add_library(triton STATIC ${TRITON_SOURCES} ${TRITON_HEADERS})
target_include_directories(triton PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
    $<INSTALL_INTERFACE:include>
)

if(ENABLE_GEM5)
    target_compile_definitions(triton PUBLIC GEM5_INTEGRATION)
    target_link_libraries(triton PUBLIC gem5)
endif()

if(yaml-cpp_FOUND)
    target_link_libraries(triton PUBLIC yaml-cpp::yaml-cpp)
    target_compile_definitions(triton PUBLIC HAS_YAML_CPP)
endif()

# --- Main executable (standalone mode) ---
add_executable(triton_sim src/main.cc)
target_link_libraries(triton_sim triton)

# --- Unit Tests ---
if(ENABLE_TESTS)
    enable_testing()

    add_executable(triton_test tests/test_trit_word.cpp)
    target_link_libraries(triton_test triton)
    add_test(NAME trit_word_test COMMAND triton_test)
endif()

# --- Install ---
install(TARGETS triton triton_sim DESTINATION lib)
install(FILES ${TRITON_HEADERS} DESTINATION include/triton)

# --- Python bindings (optional) ---
option(ENABLE_PYBIND "Build Python bindings" OFF)
if(ENABLE_PYBIND)
    find_package(pybind11 REQUIRED)
    pybind11_add_module(pytriton src/python/bindings.cpp)
    target_link_libraries(pytriton PRIVATE triton)
endif()

# --- Formatting (optional) ---
option(ENABLE_CLANG_FORMAT "Enable clang-format target" OFF)
if(ENABLE_CLANG_FORMAT)
    find_program(CLANG_FORMAT clang-format)
    if(CLANG_FORMAT)
        file(GLOB_RECURSE ALL_SOURCE_FILES src/*.cpp src/*.h tests/*.cpp)
        add_custom_target(format
            COMMAND ${CLANG_FORMAT} -i -style=file ${ALL_SOURCE_FILES}
        )
    endif()
endif()

message(STATUS "TritonSim v${PROJECT_VERSION}")
message(STATUS "  ISA decoders: RV32I + T20M + T27M")
message(STATUS "  Gem5 integration: ${ENABLE_GEM5}")
message(STATUS "  Tests: ${ENABLE_TESTS}")
message(STATUS "  yaml-cpp: ${yaml-cpp_FOUND}")
