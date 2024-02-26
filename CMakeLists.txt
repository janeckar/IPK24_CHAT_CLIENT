cmake_minimum_required(VERSION 3.26)
project(IPK24_CHAT_client)

set(CMAKE_CXX_STANDARD 20)

add_executable(IPK24_CHAT_client main.cpp
        include/Packet.h
        src/UDP_Packet.cpp
        include/UDP_Packet.h
        src/TCP_Packet.cpp
        include/TCP_Packet.h
        src/Str.cpp
        include/Str.h
        src/Packet.cpp
        src/MSG_UDP_Packet.cpp
        include/MSG_UDP_Packet.h)
