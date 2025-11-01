cmake_minimum_required(VERSION 4.0)
project(HW1)

set(CMAKE_CXX_STANDARD 23)

add_executable(HW1 main.cpp
        include/student.cpp
        include/student.hpp
        include/student_db1.cpp
        include/student_db1.hpp
        include/student_db2.cpp
        include/student_db2.hpp
        include/student_db3.cpp
        include/student_db3.hpp
)
