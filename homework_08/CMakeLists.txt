include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(nlohmann_json)

add_library(hw8_lib
    src/MissionProcessor.cpp
    src/solvers/AnalyticalSolver.cpp
    src/providers/JsonTargetProvider.cpp
    src/config/FileConfigLoader.cpp
    src/config/ComponentFactory.cpp)

target_include_directories(hw8_lib PUBLIC include)
target_link_libraries(hw8_lib PUBLIC nlohmann_json::nlohmann_json)

add_executable(hw8_mission src/main.cpp)
target_link_libraries(hw8_mission PRIVATE hw8_lib)
