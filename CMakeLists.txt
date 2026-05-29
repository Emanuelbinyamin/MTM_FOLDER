cmake_minimum_required(VERSION 3.28)
project(MatamHW1)

set(CMAKE_CXX_STANDARD 17)

include_directories(.)

add_executable(MatamHW1
        BlockChain.h
        Transaction.cpp
        Transaction.h
        Utilities.cpp
        Utilities.h
        BlockChain.cpp
        main.cpp)
