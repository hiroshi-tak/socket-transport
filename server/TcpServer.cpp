#include "TcpServer.h"

#include <iostream>
#include <thread>
#include <algorithm>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include "../common/Packet.h"
#include "../common/PacketParser.h"
#include "../common/MessageHandler.h"


TcpServer::TcpServer(
    int port
)
{
    this->port = port;
}

void TcpServer::start()
{

    // サーバソケット生成
    int serverSocket =
        socket(
            AF_INET,
            SOCK_STREAM,
            0
        );


    if(serverSocket < 0)
    {
        std::cerr
            << "socket failed"
            << std::endl;

        return;
    }

    // ポート再利用を有効化
    int opt = 1;

    setsockopt(
        serverSocket,
        SOL_SOCKET,
        SO_REUSEADDR,
        &opt,
        sizeof(opt)
    );

    // サーバアドレス設定
    sockaddr_in serverAddr{};

    serverAddr.sin_family =
        AF_INET;


    serverAddr.sin_port =
        htons(port);

    serverAddr.sin_addr.s_addr =
        INADDR_ANY;

    // IPアドレス・ポートをソケットへ割り当て
    if(bind(
        serverSocket,
        reinterpret_cast<sockaddr*>(&serverAddr),
        sizeof(serverAddr)
    ) < 0)
    {
        std::cerr
            << "bind failed"
            << std::endl;

        close(serverSocket);

        return;
    }

    // 接続待ち開始
    if(listen(
        serverSocket,
        5
    ) < 0)
    {
        std::cerr
            << "listen failed"
            << std::endl;

        close(serverSocket);

        return;
    }

    std::cout
        << "TCP Server Start"
        << std::endl;


    // クライアント接続待ち
    while(true)
    {

        int clientSocket =
            accept(
                serverSocket,
                nullptr,
                nullptr
            );


        if(clientSocket < 0)
        {
            continue;
        }

        std::cout
            << "Client connected socket="
            << clientSocket
            << std::endl;



        std::thread(
            &TcpServer::handleClient,
            this,
            clientSocket
        ).detach();

    }

    close(serverSocket);
}

void TcpServer::handleClient(
    int clientSocket
)
{

    {
        std::lock_guard<std::mutex> lock(
            clientMutex
        );

        clientSockets.push_back(
            clientSocket
        );

        clientCount++;
    }

    PacketParser parser;

    uint8_t buffer[1024];

    while(true)
    {

        // クライアントからデータ受信
        int size =
            recv(
                clientSocket,
                buffer,
                sizeof(buffer),
                0
            );

        if(size <= 0)
        {
            std::cout
                << "Client disconnected socket="
                << clientSocket
                << std::endl;


            break;
        }

        // TCPはデータが分割される可能性があるためParserへ渡す
        parser.append(
            buffer,
            size
        );

        Packet packet;

        while(
            parser.getPacket(packet)
        )
        {
            // MessageTypeごとの処理
            MessageHandler handler;

            handler.handle(
                packet
            );

            // Packetを送信用バイト列へ変換
            auto data =
                serializePacket(
                    packet
                );

            broadcast(
                clientSocket,
                data
            );
        }
    }

    {
        std::lock_guard<std::mutex> lock(
            clientMutex
        );

        // 接続一覧から削除
        auto it =
            std::find(
                clientSockets.begin(),
                clientSockets.end(),
                clientSocket
            );

        if(it != clientSockets.end())
        {
            clientSockets.erase(it);
        }

        clientCount--;
    }

    close(
        clientSocket
    );

}

void TcpServer::broadcast(
    int sender,
    const std::vector<uint8_t>& packet
)
{

    std::vector<int> sockets;

    {
        std::lock_guard<std::mutex> lock(
            clientMutex
        );

        sockets =
            clientSockets;

    }

    for(auto socket : sockets)
    {

        // 送信元には返さない
        if(socket == sender)
        {
            continue;
        }

        size_t totalSent = 0;

        while(totalSent < packet.size())
        {

            ssize_t ret =
                send(
                    socket,
                    packet.data() + totalSent,
                    packet.size() - totalSent,
                    MSG_NOSIGNAL
                );

            if(ret < 0)
            {
                std::cerr
                    << "broadcast send failed socket="
                    << socket
                    << std::endl;

                break;
            }

            if(ret == 0)
            {
                break;
            }

            totalSent += static_cast<size_t>(ret);
        }
    }
}