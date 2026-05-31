include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(nlohmann_json)

add_library(hw7_lib
    src/json_target_provider.cpp
    src/analytical_solver.cpp
    src/file_config_loader.cpp
    src/factory.cpp
    src/mission_processor.cpp)

target_include_directories(hw7_lib PUBLIC include)
target_link_libraries(hw7_lib PUBLIC nlohmann_json::nlohmann_json)

add_executable(hw7_mission src/main.cpp)
target_link_libraries(hw7_mission PRIVATE hw7_lib)
