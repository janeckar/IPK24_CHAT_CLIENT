cmake_minimum_required(VERSION 3.26)
project(IPK24_CHAT_client)

set(CMAKE_CXX_STANDARD 20)


# Define the directories containing source and header files
set(SOURCE_DIR src)
set(INCLUDE_DIR include)

# Globbing to find source files
file(GLOB_RECURSE SOURCES ${SOURCE_DIR}/*.cpp)

# Globbing to find header files
file(GLOB_RECURSE HEADERS ${INCLUDE_DIR}/*.h)

add_executable(ipk24chat-client ${SOURCES} ${HEADERS})