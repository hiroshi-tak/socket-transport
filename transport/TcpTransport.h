#pragma once

#include "ITransport.h"

#include <string>

class TcpTransport : public ITransport
{

public:

    TcpTransport(
        const std::string& ip,
        int port
    );

    bool open() override;

    int send(
        const std::vector<uint8_t>& data
    ) override;

    int receive(
        uint8_t* buffer,
        int size
    ) override;

    void close() override;

private:

    // 接続先IP
    std::string ip;

    // 接続先Port
    int port;

    // Socket
    int socketFd{-1};

};