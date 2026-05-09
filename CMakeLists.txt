cmake_minimum_required(VERSION 4.1)
project(cache_oblivius)

set(CMAKE_CXX_STANDARD 20)

add_executable(cache_oblivius main.cpp
        LinkedBST.h
        CacheObliviousTree.h)
