#include "CommunicationManager.h"

#include <iostream>
#include <sstream>
#include <thread>

CommunicationManager::CommunicationManager(
    ITransport* transport
)
{
    this->transport = transport;
}

void CommunicationManager::start()
{
    // Transport初期化
    if(!transport->open())
    {
        std::cerr
            << "transport open failed"
            << std::endl;

        return;
    }

    // 受信スレッド開始
    running = true;

    std::thread recvThread(
        &CommunicationManager::receiveLoop,
        this
    );

    // メインスレッドは入力受付
    inputLoop();

    // 終了処理
    running = false;
    transport->close();

    recvThread.join();

}

void CommunicationManager::receiveLoop()
{

    uint8_t buffer[1024];

    while(running)
    {
        // Transportから受信
        int size =
            transport->receive(
                buffer,
                sizeof(buffer)
            );

        if(size <= 0)
        {
            break;
        }

        // PacketParserへ渡す
        parser.append(
            buffer,
            size
        );

        // Packet復元
        Packet packet;

        while(
            parser.getPacket(packet)
        )
        {
            // MessageTypeごとの処理
            handler.handle(packet);

        }

    }
}

void CommunicationManager::inputLoop()
{
    std::string message;

    while(true)
    {
        std::cout << "> ";

        std::getline(
            std::cin,
            message
        );

        if(message == "exit")
        {
            break;
        }

        //binary送信
        if(message.rfind("bin ",0) == 0)
        {
            std::stringstream ss(
                message.substr(4)
            );

            std::vector<uint8_t> data;

            int value;

            while(
                ss >> std::hex >> value
            )
            {

                if(value < 0 || value > 255)
                {
                    std::cout
                        << "Invalid byte : "
                        << value
                        << std::endl;

                    data.clear();

                    break;
                }

                data.push_back(
                    static_cast<uint8_t>(value)
                );
            }

            if(data.empty())
            {
                std::cout
                    << "Binary data is empty"
                    << std::endl;

                continue;
            }
            sendBinary(data);
        }
        else
        {
            sendText(message);
        }
    }
}

void CommunicationManager::sendText(
    const std::string& message
)
{
    // TEXT Packet生成
    Packet packet =
        createPacket(
            MessageType::TEXT,
            message
        );

    // シリアライズ
    auto data =
        serializePacket(packet);

    // Transport送信
    transport->send(
        data
    );

}

void CommunicationManager::sendBinary(
    const std::vector<uint8_t>& data
)
{
    // Binary Packet生成
    Packet packet =
        createBinaryPacket(
            data
        );

    // シリアライズ
    auto raw =
        serializePacket(packet);

    // Transport送信
    transport->send(
        raw
    );

}