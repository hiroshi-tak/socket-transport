#include "Packet.h"

#include <iostream>
#include <iomanip>

uint8_t calcCRC(
    const std::vector<uint8_t>& data
)
{

    uint8_t crc = 0;

    for(auto b : data)
    {
        crc ^= b;
    }

    return crc;
}



std::vector<uint8_t> serializePacket(
    const Packet& packet
)
{

    std::vector<uint8_t> data;

    // Header
    data.push_back(0xAA);
    data.push_back(0x55);

    // Type
    data.push_back(
        static_cast<uint8_t>(
            packet.type
        )
    );

    // Length
    data.push_back(
        packet.length
    );

    // Payload
    data.insert(
        data.end(),
        packet.payload.begin(),
        packet.payload.end()
    );

    // CRC
    uint8_t crc =
        calcCRC(data);

    data.push_back(crc);

    return data;
}

Packet createPacket(
    MessageType type,
    const std::string& message
)
{

    Packet packet;

    packet.header =
        PACKET_HEADER;

    packet.type =
        type;

    packet.length =
        static_cast<uint8_t>(
            message.size()
        );

    packet.payload.assign(
        message.begin(),
        message.end()
    );

    auto data =
        serializePacket(packet);

    packet.crc =
        data.back();

    return packet;
}

Packet createBinaryPacket(
    const std::vector<uint8_t>& data
)
{

    Packet packet;

    if(data.empty())
    {
        throw std::runtime_error(
            "Binary payload empty"
        );
    }

    packet.header =
        PACKET_HEADER;

    packet.type =
        MessageType::BINARY;

    packet.length =
        data.size();

    packet.payload =
        data;

    auto serialized =
        serializePacket(packet);

    packet.crc =
        serialized.back();

    return packet;
}

void printPacket(
    const Packet& packet
)
{

    std::cout
        << "Packet : ";

    for(auto b :
        serializePacket(packet))
    {

        std::cout
            << std::hex
            << std::setw(2)
            << std::setfill('0')
            << (int)b
            << " ";

    }

    std::cout
        << std::dec
        << std::endl;

}