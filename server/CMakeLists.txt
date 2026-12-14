cmake_minimum_required(VERSION 3.24)
project(xpilot_server)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Main
file(GLOB_RECURSE xpilot_server_sources CONFIGURE_DEPENDS src/*.cpp)
add_executable(${PROJECT_NAME} ${xpilot_server_sources})
target_include_directories(${PROJECT_NAME} PRIVATE src)
target_link_libraries(${PROJECT_NAME} PRIVATE
        xpilot::core
        ${CMAKE_DL_LIBS}
)

