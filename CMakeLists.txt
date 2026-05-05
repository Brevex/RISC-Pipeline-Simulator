cmake_minimum_required(VERSION 3.16)
project(risc-pipeline
    VERSION 1.0.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS
        "Debug" "Release" "RelWithDebInfo" "MinSizeRel")
endif()

if(MSVC)
    add_compile_definitions(
        _CRT_SECURE_NO_WARNINGS
        NOMINMAX
        WIN32_LEAN_AND_MEAN
        _USE_MATH_DEFINES
    )
    add_compile_options(/EHsc /bigobj /utf-8 /MP /permissive-)
endif()

if(MINGW)
    add_compile_options(-Wa,-mbig-obj)
endif()

if(APPLE)
    set(CMAKE_MACOSX_RPATH ON)
endif()

include(FetchContent)

set(SYSTEMC_HOME "" CACHE PATH "Caminho para uma instalação existente do SystemC")
set(SYSTEMC_GIT_TAG "3.0.0" CACHE STRING "Versão do SystemC a baixar via FetchContent")

find_package(SystemCLanguage CONFIG QUIET)

if(SystemCLanguage_FOUND AND TARGET SystemC::systemc)
    message(STATUS "SystemC encontrado via find_package: ${SystemCLanguage_DIR}")

else()
    set(_SYSTEMC_SEARCH_PATHS "")

    if(SYSTEMC_HOME)
        list(APPEND _SYSTEMC_SEARCH_PATHS "${SYSTEMC_HOME}")
    endif()
    if(DEFINED ENV{SYSTEMC_HOME})
        list(APPEND _SYSTEMC_SEARCH_PATHS "$ENV{SYSTEMC_HOME}")
    endif()

    if(WIN32)
        list(APPEND _SYSTEMC_SEARCH_PATHS
            "C:/SystemC"
            "C:/SystemC-3.0.0"
            "C:/SystemC-2.3.4"
            "C:/Program Files/SystemC"
            "$ENV{USERPROFILE}/SystemC"
            "$ENV{USERPROFILE}/.local/systemc"
            "$ENV{LOCALAPPDATA}/SystemC"
        )
    elseif(APPLE)
        list(APPEND _SYSTEMC_SEARCH_PATHS
            /usr/local/systemc
            /opt/systemc
            /opt/homebrew/opt/systemc
            /usr/local/opt/systemc
            "$ENV{HOME}/.local/systemc"
            "$ENV{HOME}/systemc"
        )
    else()
        list(APPEND _SYSTEMC_SEARCH_PATHS
            /usr/local/systemc
            /opt/systemc
            /usr/local
            /usr
            "$ENV{HOME}/.local/systemc"
            "$ENV{HOME}/systemc"
        )
    endif()

    set(_SYSTEMC_MANUAL_FOUND FALSE)
    foreach(_path ${_SYSTEMC_SEARCH_PATHS})
        if(EXISTS "${_path}/include/systemc.h" OR EXISTS "${_path}/include/systemc")
            set(SYSTEMC_HOME "${_path}" CACHE PATH "" FORCE)
            set(_SYSTEMC_MANUAL_FOUND TRUE)
            break()
        endif()
    endforeach()

    if(_SYSTEMC_MANUAL_FOUND)
        set(SystemC_INCLUDE_DIRS "${SYSTEMC_HOME}/include")

        set(_SYSTEMC_LIB_HINTS "")
        if(WIN32)
            list(APPEND _SYSTEMC_LIB_HINTS
                "${SYSTEMC_HOME}/msvc-x64/lib"
                "${SYSTEMC_HOME}/msvc16/SystemC/x64/Release"
                "${SYSTEMC_HOME}/msvc17/SystemC/x64/Release"
                "${SYSTEMC_HOME}/lib-msvc64"
                "${SYSTEMC_HOME}/lib-mingw64"
                "${SYSTEMC_HOME}/lib"
            )
        elseif(APPLE)
            list(APPEND _SYSTEMC_LIB_HINTS
                "${SYSTEMC_HOME}/lib-macosx64"
                "${SYSTEMC_HOME}/lib-macosarm64"
                "${SYSTEMC_HOME}/lib-macos"
                "${SYSTEMC_HOME}/lib"
            )
        else()
            list(APPEND _SYSTEMC_LIB_HINTS
                "${SYSTEMC_HOME}/lib64"
                "${SYSTEMC_HOME}/lib-linux64"
                "${SYSTEMC_HOME}/lib-linux"
                "${SYSTEMC_HOME}/lib"
            )
        endif()

        find_library(SystemC_LIBRARIES
            NAMES systemc libsystemc
            PATHS ${_SYSTEMC_LIB_HINTS}
            NO_DEFAULT_PATH
        )

        if(NOT SystemC_LIBRARIES)
            message(FATAL_ERROR "libsystemc não encontrada em ${SYSTEMC_HOME}")
        endif()

        message(STATUS "SystemC (manual): ${SYSTEMC_HOME}")
        message(STATUS "include: ${SystemC_INCLUDE_DIRS}")
        message(STATUS "library: ${SystemC_LIBRARIES}")

        add_library(SystemC::systemc INTERFACE IMPORTED)
        set_target_properties(SystemC::systemc PROPERTIES
            INTERFACE_INCLUDE_DIRECTORIES "${SystemC_INCLUDE_DIRS}"
            INTERFACE_LINK_LIBRARIES "${SystemC_LIBRARIES}"
            INTERFACE_SYSTEM_INCLUDE_DIRECTORIES "${SystemC_INCLUDE_DIRS}"
        )

    else()
        message(STATUS "SystemC não encontrado — baixando via FetchContent (${SYSTEMC_GIT_TAG})...")

        set(BUILD_SHARED_LIBS  OFF CACHE BOOL "" FORCE)
        set(ENABLE_EXAMPLES    OFF CACHE BOOL "" FORCE)
        set(BUILD_TESTS        OFF CACHE BOOL "" FORCE)
        set(ENABLE_PHASE_CALLBACKS_TRACING OFF CACHE BOOL "" FORCE)

        FetchContent_Declare(
            systemc
            GIT_REPOSITORY https://github.com/accellera-official/systemc.git
            GIT_TAG        ${SYSTEMC_GIT_TAG}
            GIT_SHALLOW    TRUE
        )
        FetchContent_MakeAvailable(systemc)
        target_compile_definitions(systemc PRIVATE SC_DISABLE_COPYRIGHT_MESSAGE=1)

        if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
            target_compile_options(systemc PRIVATE
                -Wno-implicit-fallthrough
                -Wno-array-bounds
                -Wno-cast-function-type
                -Wno-stringop-overflow
                -Wno-deprecated-declarations
                -Wno-unused-parameter
            )
        elseif(MSVC)
            target_compile_options(systemc PRIVATE
                /wd4244 /wd4267 /wd4996 /wd4800 /wd4146
            )
        endif()

        set_property(TARGET systemc PROPERTY INTERFACE_SYSTEM_INCLUDE_DIRECTORIES
            $<TARGET_PROPERTY:systemc,INTERFACE_INCLUDE_DIRECTORIES>)
        if(NOT TARGET SystemC::systemc)
            add_library(SystemC::systemc ALIAS systemc)
        endif()
    endif()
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

target_compile_definitions(processor PUBLIC SC_DISABLE_COPYRIGHT_MESSAGE)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang|AppleClang")
    target_compile_options(processor PRIVATE -Wall -Wextra -Wpedantic)
elseif(MSVC)
    target_compile_options(processor PRIVATE /W4)
endif()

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

if(WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET test_runner POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:test_runner>
            $<TARGET_FILE_DIR:test_runner>
        COMMAND_EXPAND_LISTS
    )
endif()

enable_testing()
add_test(NAME unit_tests COMMAND test_runner)