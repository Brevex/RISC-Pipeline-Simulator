cmake_minimum_required(VERSION 3.10)
project(risc-pipeline LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

set(SYSTEMC_HOME "" CACHE PATH "Path to SystemC installation")
set(_SYSTEMC_SEARCH_PATHS
    /usr/local/systemc
    /opt/systemc
    $ENV{HOME}/.local/systemc
    $ENV{HOME}/systemc
)

if(DEFINED ENV{SYSTEMC_HOME})
    list(PREPEND _SYSTEMC_SEARCH_PATHS $ENV{SYSTEMC_HOME})
endif()
if(SYSTEMC_HOME)
    list(PREPEND _SYSTEMC_SEARCH_PATHS ${SYSTEMC_HOME})
endif()

set(_SYSTEMC_MANUAL_FOUND FALSE)
foreach(_path ${_SYSTEMC_SEARCH_PATHS})
    if(EXISTS "${_path}/include/systemc.h")
        set(SYSTEMC_HOME "${_path}" CACHE PATH "Path to SystemC installation" FORCE)
        set(_SYSTEMC_MANUAL_FOUND TRUE)
        break()
    endif()
endforeach()

if(_SYSTEMC_MANUAL_FOUND)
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

    message(STATUS "SystemC found (manual): ${SYSTEMC_HOME}")
    message(STATUS "SystemC include: ${SystemC_INCLUDE_DIRS}")
    message(STATUS "SystemC library: ${SystemC_LIBRARIES}")

    add_library(SystemC::systemc INTERFACE IMPORTED)
    set_target_properties(SystemC::systemc PROPERTIES
        INTERFACE_INCLUDE_DIRECTORIES "${SystemC_INCLUDE_DIRS}"
        INTERFACE_LINK_LIBRARIES "${SystemC_LIBRARIES}"
    )

else()
    message(STATUS "SystemC not found locally — fetching via FetchContent...")

    set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
    set(CMAKE_CXX_STANDARD 11 CACHE STRING "" FORCE)
    set(CMAKE_CXX_STANDARD_REQUIRED ON CACHE BOOL "" FORCE)

    FetchContent_Declare(
        systemc
        GIT_REPOSITORY https://github.com/accellera-official/systemc.git
        GIT_TAG        2.3.3
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(systemc)

    message(STATUS "SystemC fetched and configured via FetchContent")
endif()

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
)

target_link_libraries(processor PUBLIC SystemC::systemc)

add_executable(test_runner
    tests/test_runner.cpp
    tests/test_alu.cpp
    tests/test_memory.cpp
    tests/test_branch.cpp
)

target_include_directories(test_runner PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/tests
)

target_link_libraries(test_runner PRIVATE processor)
