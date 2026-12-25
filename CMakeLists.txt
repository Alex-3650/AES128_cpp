cmake_minimum_required(VERSION 4.3)
project(AES128)

set(CMAKE_CXX_STANDARD 20)

add_executable(AES128 main.cpp
        menu.cpp
        menu.h
        constants.h
        aes.h
        file_io.h
        sbox_tables.h
        text_cipher.h)
