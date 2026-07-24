#include "PacketParser.h"

#include <iostream>

void PacketParser::append(
    const uint8_t* data,
    int size
)
{

    buffer.insert(
        buffer.end(),
        data,
        data + size
    );

}

bool PacketParser::getPacket(
    Packet& packet
)
{

    while(buffer.size() >= 5)
    {
        // Header同期
        if(buffer[0] != 0xAA ||
           buffer[1] != 0x55)
        {

            // 1byteずつずらす
            buffer.erase(
                buffer.begin()
            );

            continue;
        }

        uint8_t type =
            buffer[2];

        uint8_t length =
            buffer[3];

        // Packet全体サイズ
        const int packetSize =
            2 +      // Header
            1 +      // Type
            1 +      // Length
            length + // Payload
            1;       // CRC
        
        if(buffer.size() < packetSize)
        {
            return false;
        }

        // CRC計算対象
        std::vector<uint8_t> crcData(
            buffer.begin(),
            buffer.begin() + packetSize - 1
        );

        uint8_t recvCRC =
            buffer[packetSize - 1];


        if(calcCRC(crcData)
            != recvCRC)
        {
            std::cerr
                << "CRC Error"
                << std::endl;

            // Header再探索
            buffer.erase(
                buffer.begin()
            );

            continue;
        }

        // Packet生成
        packet.header =
            PACKET_HEADER;

        packet.type =
            static_cast<MessageType>(
                type
            );

        packet.length =
            length;

        // Payloadコピー
        packet.payload.assign(
            buffer.begin() + 4,
            buffer.begin() + 4 + length
        );

        packet.crc =
            recvCRC;

        // 使用済みデータ削除
        buffer.erase(
            buffer.begin(),
            buffer.begin() + packetSize
        );

        return true;
    }

    return false;
}