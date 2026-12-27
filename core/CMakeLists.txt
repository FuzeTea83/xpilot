cmake_minimum_required(VERSION 3.24)
project(xpilot_core)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# GLM
FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG        1.0.3
        GIT_SHALLOW    TRUE
        FIND_PACKAGE_ARGS 1.0 CONFIG
)
FetchContent_MakeAvailable(glm)

# nlohmann_json
FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG        v3.11.3
        GIT_SHALLOW    TRUE
        FIND_PACKAGE_ARGS 3.12 CONFIG
)
FetchContent_MakeAvailable(nlohmann_json)

# Main
file(GLOB_RECURSE xpilot_core_sources CONFIGURE_DEPENDS src/*.cpp)
add_library(${PROJECT_NAME} STATIC ${xpilot_core_sources})
target_include_directories(${PROJECT_NAME} PUBLIC src)
target_compile_definitions(${PROJECT_NAME} PRIVATE GLFW_INCLUDE_NONE)
target_link_libraries(${PROJECT_NAME} PRIVATE
        glm::glm
        nlohmann_json::nlohmann_json
        ${CMAKE_DL_LIBS}
)
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE ws2_32)
endif()

add_library(xpilot::core ALIAS ${PROJECT_NAME})

