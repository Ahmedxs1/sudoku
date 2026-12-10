cmake_minimum_required(VERSION 3.16)

project(game LANGUAGES C)

file(GLOB_RECURSE SRC CONFIGURE_DEPENDS
    "src/*.c"
)

file(GLOB_RECURSE INCLUDE CONFIGURE_DEPENDS
    "include/*.h"
)

add_subdirectory(external/raylib)

add_executable(game
    ${SRC}
    ${INCLUDE}
)

target_include_directories(game PRIVATE
    include
)

target_link_libraries(game PRIVATE raylib)
