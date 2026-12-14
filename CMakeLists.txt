cmake_minimum_required(VERSION 3.15)
project(MobileOperator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
set(LIB_SOURCES ${ALL_SOURCES})
list(FILTER LIB_SOURCES EXCLUDE REGEX ".*main\\.cpp$")

add_library(MobileOperatorLib STATIC ${LIB_SOURCES})
target_include_directories(MobileOperatorLib PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_executable(MobileOperator "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")
target_link_libraries(MobileOperator PRIVATE MobileOperatorLib)
add_custom_command(TARGET MobileOperator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/data"
    "$<TARGET_FILE_DIR:MobileOperator>/data"
)
enable_testing()
add_executable(MobileOperatorTests "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_main.cpp")
target_link_libraries(MobileOperatorTests PRIVATE MobileOperatorLib GTest::gtest_main)
add_test(NAME MobileOperatorTests COMMAND MobileOperatorTests)

if(MSVC)
    target_compile_options(MobileOperatorLib PRIVATE /utf-8)
    target_compile_options(MobileOperator PRIVATE /utf-8)
    target_compile_options(MobileOperatorTests PRIVATE /utf-8)
endif()