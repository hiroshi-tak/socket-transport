#include "TcpTransport.h"


#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>


TcpTransport::TcpTransport(
    const std::string& ip,
    int port
)
{

    this->ip = ip;
    this->port = port;

}

bool TcpTransport::open()
{

    // TCP Socket生成
    socketFd =
        socket(
            AF_INET,
            SOCK_STREAM,
            0
        );

    if(socketFd < 0)
    {
        return false;
    }

    // 接続先設定
    sockaddr_in addr{};

    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);

    inet_pton(
        AF_INET,
        ip.c_str(),
        &addr.sin_addr
    );

    // TCP接続
    if(connect(
        socketFd,
        reinterpret_cast<sockaddr*>(&addr),
        sizeof(addr)
    ) < 0)
    {
        return false;
    }

    return true;
}

int TcpTransport::send(
    const std::vector<uint8_t>& data
)
{
    // Packet送信
    return ::send(
        socketFd,
        data.data(),
        data.size(),
        0
    );
}

int TcpTransport::receive(
    uint8_t* buffer,
    int size
)
{
    // Packet受信
    return recv(
        socketFd,
        buffer,
        size,
        0
    );

}

void TcpTransport::close()
{
    // Socket終了
    if(socketFd >= 0)
    {
        ::close(socketFd);
        socketFd = -1;
    }

}