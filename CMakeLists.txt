cmake_minimum_required(VERSION 3.15)
project(MobileOperator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(MobileOperator ${SOURCES})
target_include_directories(MobileOperator PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

# Автоматически копируем папку data рядом с собранным .exe при каждой сборке
add_custom_command(TARGET MobileOperator POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_CURRENT_SOURCE_DIR}/data"
    "$<TARGET_FILE_DIR:MobileOperator>/data"
)
if(MSVC)
    target_compile_options(MobileOperator PRIVATE /utf-8)
endif()