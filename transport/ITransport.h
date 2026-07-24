#pragma once

#include <vector>
#include <cstdint>


class ITransport
{

public:

    virtual ~ITransport()
    {
    }

    // 通信開始
    virtual bool open() = 0;

    // データ送信
    // 戻り値:送信byte数(-1 エラー)
    virtual int send(
        const std::vector<uint8_t>& data
    ) = 0;

    // データ受信
    // 戻り値:受信byte数(0 切断, -1 エラー)
    virtual int receive(
        uint8_t* buffer,
        int size
    ) = 0;

    // 通信終了
    virtual void close() = 0;

};