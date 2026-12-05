cmake_minimum_required(VERSION 3.30)
project(AdventOfCode)

enable_testing()

find_package(PkgConfig REQUIRED)
find_package(TBB REQUIRED COMPONENTS tbb)

include(FetchContent)
FetchContent_Declare(Testikles
        GIT_REPOSITORY https://gitlab.com/hunman-sandbox/testikles.git
        GIT_TAG 62bf5c53c2e78d0bb4fd4594c2144f1035d23395
        SYSTEM
)
FetchContent_MakeAvailable(Testikles)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(REAL_PATH ./input INPUT_DIRECTORY)
message(STATUS "INPUT_DIRECTORY=${INPUT_DIRECTORY}")

set(WARNING_FLAGS
        -Wall
        -Wextra
        -Wpedantic
        -pedantic
        -pedantic-errors
        -Wmissing-declarations
        -Wredundant-decls
        -Wcast-align=strict
        -Wcast-qual
        -Wvla
        -Wformat=2
        -Wformat-overflow=2
        -Wformat-signedness
        -Wnull-dereference
        -Wrestrict
        -Wmisleading-indentation
        -Wwrite-strings
        -Wunused
        -Wdouble-promotion
        -Wlogical-op
        -Wduplicated-cond
        -Wduplicated-branches
        -Wundef
        -Wconversion
        -Wsign-conversion
        -Wstrict-overflow=2
        -Wshift-overflow=2
        -Wimplicit-fallthrough=3
        -Wuninitialized
        -Winit-self
        -Winvalid-pch
        -Wmissing-include-dirs
        -Wold-style-cast
        -Wuseless-cast
        -Woverloaded-virtual
        -Wnon-virtual-dtor
        -Wzero-as-null-pointer-constant
        -Werror=unused-result
        -Werror=write-strings
)

include_directories(include input)
add_compile_options("--embed-dir=${INPUT_DIRECTORY}")
add_compile_definitions(INPUT_DIRECTORY="${INPUT_DIRECTORY}")

function(make_day DAY)
    message(STATUS "Generating day ${DAY}")

    file(GLOB EXTRA_FILES CONFIGURE_DEPENDS "src/day${DAY}/*.cpp")

    add_library("day${DAY}-lib" OBJECT
            "src/day${DAY}.cpp" "${EXTRA_FILES}"
    )

    target_compile_options("day${DAY}-lib" PRIVATE ${WARNING_FLAGS})
    target_link_libraries("day${DAY}-lib"
            PUBLIC tbb
    )

    add_executable("day${DAY}"
            "mains/day${DAY}.cpp"
    )

    target_compile_options("day${DAY}" PRIVATE ${WARNING_FLAGS})
    target_link_libraries("day${DAY}"
            "day${DAY}-lib"
    )

    if (NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/day${DAY}.cpp")
        return()
    endif ()

    add_executable("day${DAY}-test"
            "tests/day${DAY}.cpp"
    )

    target_compile_options("day${DAY}-test" PRIVATE ${WARNING_FLAGS})
    target_link_libraries("day${DAY}-test"
            "day${DAY}-lib"
            Testikles
    )

    add_test(NAME "day${DAY}" COMMAND "day${DAY}-test")
endfunction()

file(GLOB DAY_SOURCES CONFIGURE_DEPENDS "src/day*.cpp")
foreach (DAY_SOURCE ${DAY_SOURCES})
    get_filename_component(DAY_NAME "${DAY_SOURCE}" NAME_WE)
    string(REGEX REPLACE "^day" "" DAY "${DAY_NAME}")
    make_day(${DAY})
endforeach ()

# Day 3's compile-time part 2 needs over 2^29 constexpr operations
set_source_files_properties(mains/day3.cpp PROPERTIES COMPILE_OPTIONS "-fconstexpr-ops-limit=1073741824")
# Day 4's compile-time run needs over 2^28 constexpr operations
set_source_files_properties(mains/day4.cpp PROPERTIES COMPILE_OPTIONS "-fconstexpr-ops-limit=536870912")
