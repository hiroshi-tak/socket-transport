#pragma once

#include <cstdint>
#include <vector>
#include <string>

constexpr uint16_t PACKET_HEADER = 0xAA55;

enum class MessageType : uint8_t
{
    TEXT   = 0x01,
    BINARY = 0x02
};

// Packet構造
struct Packet
{
    uint16_t header;
    MessageType type;
    uint8_t length;
    std::vector<uint8_t> payload;
    uint8_t crc;
};

// CRC計算
uint8_t calcCRC(
    const std::vector<uint8_t>& data
);

// Packet → byte列
std::vector<uint8_t> serializePacket(
    const Packet& packet
);

// TEXT Packet生成
Packet createPacket(
    MessageType type,
    const std::string& message
);

// Binary Packet生成
Packet createBinaryPacket(
    const std::vector<uint8_t>& data
);

// 表示
void printPacket(
    const Packet& packet
);