#pragma once

#include <vector>
#include <mutex>
#include <atomic>
#include <cstdint>


class TcpServer
{
    public:

        explicit TcpServer(
            int port
        );

        // TCPサーバ開始
        void start();

    private:

        // クライアント受信処理
        void handleClient(
            int clientSocket
        );

        // 他クライアントへPacket送信
        void broadcast(
            int sender,
            const std::vector<uint8_t>& packet
        );

    private:
        
        int port;

        std::mutex clientMutex;

        std::vector<int> clientSockets;

        std::atomic<int> clientCount{0};

};