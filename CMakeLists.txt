cmake_minimum_required(VERSION 3.12)
project(StudentGradeSystem VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CORE_SOURCES
    Human.cpp
    Student.cpp
    functions.cpp
    Calculation.cpp
)

set(HEADERS
    Human.h
    Student.h
    functions.h
    Calculation.h
)

# Main application target
add_executable(student_grade_sys main.cpp ${CORE_SOURCES} ${HEADERS})

if(MSVC)
    target_compile_options(student_grade_sys PRIVATE /O2 /W4)
else()
    target_compile_options(student_grade_sys PRIVATE -O2 -Wall -Wextra)
endif()

# Unit testing target (CTest integration)
enable_testing()
add_executable(student_tests tests/test_student.cpp ${CORE_SOURCES} ${HEADERS})
target_include_directories(student_tests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

if(MSVC)
    target_compile_options(student_tests PRIVATE /O2 /W4)
else()
    target_compile_options(student_tests PRIVATE -O2 -Wall -Wextra)
endif()

add_test(NAME StudentUnitTests COMMAND student_tests)