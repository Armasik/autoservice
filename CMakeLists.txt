cmake_minimum_required(VERSION 3.16)
project(autoservice LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Enable coverage flags" OFF)
if(ENABLE_COVERAGE)
    add_compile_options(--coverage -O0 -g)
    add_link_options(--coverage)
endif()

add_library(autoservice_lib
    src/Car.cpp
    src/Owner.cpp
    src/CarFactory.cpp
    src/sqlite3.obj
)
target_include_directories(autoservice_lib PUBLIC include src)

add_executable(autoservice src/main.cpp)
target_link_libraries(autoservice PRIVATE autoservice_lib)

set(GOOGLETEST_VERSION 1.14.0)
add_subdirectory(googletest)

enable_testing()
add_subdirectory(tests)