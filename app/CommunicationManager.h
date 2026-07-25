#pragma once

#include <atomic>
#include <string>
#include <vector>

#include "../transport/ITransport.h"

#include "../common/PacketParser.h"
#include "../common/MessageHandler.h"



class CommunicationManager
{

public:

    explicit CommunicationManager(
        ITransport* transport
    );
    
    // 通信開始
    void start();

private:

    // 通信状態
    std::atomic<bool> running{true};

    // 通信インターフェース   
    ITransport* transport;

    // 受信データ解析
    PacketParser parser;

    // Message処理
    MessageHandler handler;

    // 受信スレッド
    void receiveLoop();

    // コンソール入力処理
    void inputLoop();

    // TEXT送信
    void sendText(
        const std::string& message
    );

    // Binary送信
    void sendBinary(
        const std::vector<uint8_t>& data
    );

};