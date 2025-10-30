cmake_minimum_required(VERSION 4.0)
project(library_organization)

set(CMAKE_CXX_STANDARD 20)

add_executable(library_organization main.cpp
        Book.cpp
        Book.h
        Reader.cpp
        Reader.h
        Library.cpp
        Library.h)
