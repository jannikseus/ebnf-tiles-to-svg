cmake_minimum_required(VERSION 3.10)
project(Fliesen VERSION 0.1 LANGUAGES CXX)

# C++17 benutzen
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include-Verzeichnisse
include_directories(${PROJECT_SOURCE_DIR}/include)

# Quelldateien sammeln
file(GLOB_RECURSE SRC_FILES "${PROJECT_SOURCE_DIR}/src/*.cpp")

# Haupt-Executable
add_executable(fliesen ${SRC_FILES}
        src/patterns/Pattern2F.cpp
        src/patterns/Pattern2D.cpp)

# Install-Regeln (optional)
install(TARGETS fliesen DESTINATION bin)

# nlohmann/json als Header-only
include(FetchContent)
FetchContent_Declare(
        json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.12.0
)
FetchContent_MakeAvailable(json)

target_link_libraries(fliesen PRIVATE nlohmann_json::nlohmann_json)