cmake_minimum_required(VERSION 3.15)
project(LabWork)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройка компилятора
if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic")
endif()

# Используем FetchContent для GoogleTest (избегаем проблем с системной установкой)
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG release-1.12.1
)
FetchContent_MakeAvailable(googletest)

# Основная программа
add_executable(main
    main.cpp
    src/memory_resource.cpp
)

# Тесты
add_executable(tests
    tests/test.cpp
    src/memory_resource.cpp
)

# Подключаем GoogleTest к тестам
target_link_libraries(tests gtest_main)

# Включаем директории
target_include_directories(main PRIVATE include)
target_include_directories(tests PRIVATE include)