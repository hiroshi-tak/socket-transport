cmake_minimum_required(VERSION 3.16)

project(SocketApp)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(
    common
    transport
    app
)

set(COMMON_SRC
    common/Packet.cpp
    common/PacketParser.cpp
    common/MessageHandler.cpp
)

find_package(Threads REQUIRED)

#
# TCP Server
#
add_executable(server
    server/main.cpp
    server/TcpServer.cpp
    ${COMMON_SRC}
)

#
# TCP Client
#
add_executable(client
    client/main.cpp
    app/CommunicationManager.cpp
    transport/TcpTransport.cpp
    ${COMMON_SRC}
)

#
# UART Client
#
add_executable(uart_client
    uart/main.cpp
    app/CommunicationManager.cpp
    transport/UartTransport.cpp
    ${COMMON_SRC}
)

target_link_libraries(server PRIVATE Threads::Threads)
target_link_libraries(client PRIVATE Threads::Threads)
target_link_libraries(uart_client PRIVATE Threads::Threads)

#
# Unit Test
#
enable_testing()

find_package(GTest REQUIRED)

add_subdirectory(tests)