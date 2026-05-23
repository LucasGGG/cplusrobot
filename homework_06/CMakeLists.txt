# homework_06 — балістична задача з ДЗ 1, оформлена як повноцінний підпроєкт з бібліотекою, CLI,
# тестами через Google Test і реєстрацією у CTest.

add_library(ballistics src/ballistics.cpp)
target_include_directories(ballistics PUBLIC include)

add_executable(ballistics_cli src/main.cpp)
target_link_libraries(ballistics_cli PRIVATE ballistics)

# Тестовий бінарник збираємо тільки у native-білдах. Cross-compile (наприклад aarch64) не зможе
# запустити GoogleTest discovery executable хоста, тому виключаємо його з cross-білдів.
if(NOT CMAKE_CROSSCOMPILING)
    include(FetchContent)
    include(GoogleTest)

    FetchContent_Declare(
        googletest URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
                       DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
    FetchContent_MakeAvailable(googletest)

    add_executable(ballistics_tests tests/ballistics_tests.cpp)
    target_link_libraries(ballistics_tests PRIVATE ballistics GTest::gtest_main)

    gtest_discover_tests(ballistics_tests DISCOVERY_MODE PRE_TEST)
endif()
