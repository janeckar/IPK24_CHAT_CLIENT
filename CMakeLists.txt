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
        src/UDP_MSG_Packet.cpp
        include/UDP_MSG_Packet.h
        src/UDP_CONFIRM_Packet.cpp
        include/UDP_CONFIRM_Packet.h
        src/UDP_REPLY_Packet.cpp
        include/UDP_REPLY_Packet.h
        src/Output.cpp
        include/Output.h)
