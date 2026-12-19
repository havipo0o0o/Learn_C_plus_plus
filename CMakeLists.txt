cmake_minimum_required(VERSION 3.22)
project(learn_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Giá trị cho -fsanitize=, ví dụ "address,undefined" hoặc "thread". Xem CMakePresets.json.
set(SANITIZE "" CACHE STRING "Sanitizers to enable")

add_library(project_options INTERFACE)
target_include_directories(project_options INTERFACE ${CMAKE_SOURCE_DIR})
target_compile_options(project_options INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion
    -Wno-unused-parameter) # các hàm TODO chưa dùng tham số
if(SANITIZE)
    target_compile_options(project_options INTERFACE
        -fsanitize=${SANITIZE} -fno-sanitize-recover=all -fno-omit-frame-pointer)
    target_link_options(project_options INTERFACE -fsanitize=${SANITIZE})
endif()

enable_testing()

# Mỗi bài tập là một thư mục có test.cpp; tên thư mục là tên target và tên test.
function(add_exercise name)
    add_executable(${name} ${name}/test.cpp)
    target_link_libraries(${name} PRIVATE project_options)
    add_test(NAME ${name} COMMAND ${name})
    set_tests_properties(${name} PROPERTIES TIMEOUT 30)
endfunction()

add_subdirectory(exercises/01-memory)
