cmake_minimum_required(VERSION 3.10)
project(risc-pipeline LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- SystemC Detection ---
set(_SYSTEMC_SEARCH_PATHS
    /usr/local/systemc
    /opt/systemc
    $ENV{HOME}/.local/systemc
    $ENV{HOME}/systemc
)

if(DEFINED ENV{SYSTEMC_HOME})
    list(PREPEND _SYSTEMC_SEARCH_PATHS $ENV{SYSTEMC_HOME})
endif()
if(DEFINED SYSTEMC_HOME)
    list(PREPEND _SYSTEMC_SEARCH_PATHS ${SYSTEMC_HOME})
endif()

set(SYSTEMC_HOME "" CACHE PATH "Path to SystemC installation")

foreach(_path ${_SYSTEMC_SEARCH_PATHS})
    if(EXISTS "${_path}/include/systemc.h")
        set(SYSTEMC_HOME "${_path}" CACHE PATH "Path to SystemC installation" FORCE)
        break()
    endif()
endforeach()

if(NOT SYSTEMC_HOME OR NOT EXISTS "${SYSTEMC_HOME}/include/systemc.h")
    message(FATAL_ERROR
        "SystemC not found. Set SYSTEMC_HOME to the installation path.\n"
        "  cmake -DSYSTEMC_HOME=/path/to/systemc .."
    )
endif()

set(SystemC_INCLUDE_DIRS "${SYSTEMC_HOME}/include")

find_library(SystemC_LIBRARIES
    NAMES systemc
    PATHS
        "${SYSTEMC_HOME}/lib64"
        "${SYSTEMC_HOME}/lib-linux64"
        "${SYSTEMC_HOME}/lib"
    NO_DEFAULT_PATH
)

if(NOT SystemC_LIBRARIES)
    message(FATAL_ERROR "libsystemc not found in ${SYSTEMC_HOME}")
endif()

message(STATUS "SystemC found: ${SYSTEMC_HOME}")
message(STATUS "SystemC include: ${SystemC_INCLUDE_DIRS}")
message(STATUS "SystemC library: ${SystemC_LIBRARIES}")

# --- Processor Library ---
add_library(processor STATIC
    src/core/alu.cpp
    src/core/control_unit.cpp
    src/core/hazard_unit.cpp
    src/core/register_file.cpp
    src/memory/memory.cpp
    src/stages/if_stage.cpp
    src/stages/id_stage.cpp
    src/stages/ex_stage.cpp
    src/stages/mem_stage.cpp
    src/stages/wb_stage.cpp
    src/processor.cpp
)

target_include_directories(processor PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${SystemC_INCLUDE_DIRS}
)

target_link_libraries(processor PUBLIC ${SystemC_LIBRARIES})

# --- Test Runner ---
add_executable(test_runner
    tests/test_runner.cpp
    tests/test_alu.cpp
    tests/test_memory.cpp
    tests/test_branch.cpp
)

target_include_directories(test_runner PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/tests
    ${SystemC_INCLUDE_DIRS}
)

target_link_libraries(test_runner PRIVATE processor)
