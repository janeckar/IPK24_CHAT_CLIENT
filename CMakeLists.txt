cmake_minimum_required(VERSION 3.26)
project(IPK24_CHAT_client)

set(CMAKE_CXX_STANDARD 20)

add_executable(IPK24_CHAT_client main.cpp
        include/Packet.h
        src/UDP/UDP_Packet.cpp
        include/UDP/UDP_Packet.h
        src/TCP/TCP_Packet.cpp
        include/TCP/TCP_Packet.h
        src/Str.cpp
        include/Str.h
        src/Packet.cpp
        src/UDP/UDP_MSG_Packet.cpp
        include/UDP/UDP_MSG_Packet.h
        src/UDP/UDP_CONFIRM_Packet.cpp
        include/UDP/UDP_CONFIRM_Packet.h
        src/UDP/UDP_REPLY_Packet.cpp
        include/UDP/UDP_REPLY_Packet.h
        src/Output.cpp
        include/Output.h
        src/UDP/UDP_AUTH_Packet.cpp
        include/UDP/UDP_AUTH_Packet.h
        src/UDP/UDP_JOIN_Packet.cpp
        include/UDP/UDP_JOIN_Packet.h
        src/UDP/UDP_ERR_Packet.cpp
        include/UDP/UDP_ERR_Packet.h
        src/UDP/UDP_BYE_Packet.cpp
        include/UDP/UDP_BYE_Packet.h)
