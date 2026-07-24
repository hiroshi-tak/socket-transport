#pragma once

#include "Packet.h"

#include <vector>
#include <cstdint>



class PacketParser
{

    public:

        // 受信データ追加
        void append(
            const uint8_t* data,
            int size
        );

        // Packet解析 成功:true 未完成:false
        bool getPacket(
            Packet& packet
        );

    private:

        std::vector<uint8_t> buffer;

};