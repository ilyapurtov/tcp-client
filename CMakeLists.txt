cmake_minimum_required(VERSION 4.0)
project(winsockets_client)

set(CMAKE_CXX_STANDARD 23)

include(FetchContent)
FetchContent_Declare(tcp_lib SOURCE_DIR D:/programming/cpp/tcp_lib)
FetchContent_MakeAvailable(tcp_lib)

add_executable(winsockets_client main.cpp
        TcpClient.h
        TcpClient.cpp)
target_link_libraries(winsockets_client PRIVATE tcp_lib)