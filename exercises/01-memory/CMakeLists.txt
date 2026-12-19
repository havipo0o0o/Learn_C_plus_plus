# ex00 cố ý chứa lỗi nên không phải là test.
add_executable(ex00_sanitizers ex00_sanitizers/main.cpp)
target_link_libraries(ex00_sanitizers PRIVATE project_options)

add_exercise(ex01_layout)
add_exercise(ex02_string)
add_exercise(ex03_unique_ptr)
add_exercise(ex04_shared_ptr)
add_exercise(ex05_vector)
add_exercise(ex06_pool)
