#include <gtest/gtest.h>
#include <string>

#include "../common/Packet.h"


TEST(PacketTest, CreatePacket)
{
    auto packet =
        createPacket(
            MessageType::TEXT,
            "HELLO"
        );


    EXPECT_EQ(
        packet.header,
        PACKET_HEADER
    );


    EXPECT_EQ(
        packet.length,
        5
    );


    EXPECT_EQ(
        packet.payload.size(),
        5
    );
}



TEST(PacketTest, SerializePacket)
{

    auto packet =
        createPacket(
            MessageType::TEXT,
            "ABC"
        );


    auto data =
        serializePacket(packet);


    EXPECT_EQ(
        data[0],
        0xAA
    );


    EXPECT_EQ(
        data[1],
        0x55
    );


    EXPECT_EQ(
        data[3],
        3
    );


    EXPECT_EQ(
        data.size(),
        8
    );
}



TEST(PacketTest, CRC)
{

    std::vector<uint8_t>
    data =
    {
        0xAA,
        0x55,
        0x01
    };


    auto crc =
        calcCRC(data);


    EXPECT_EQ(
        crc,
        0xFE
    );

}

TEST(PacketTest, CreateBinaryPacket)
{
    std::vector<uint8_t> data =
    {
        0x10,
        0x20,
        0x30
    };


    auto packet =
        createBinaryPacket(data);


    EXPECT_EQ(
        packet.type,
        MessageType::BINARY
    );


    EXPECT_EQ(
        packet.length,
        3
    );


    EXPECT_EQ(
        packet.payload.size(),
        3
    );
}

TEST(PacketTest, PrintPacket)
{
    auto packet =
        createPacket(
            MessageType::TEXT,
            "ABC"
        );


    testing::internal::CaptureStdout();


    printPacket(packet);


    std::string output =
        testing::internal::GetCapturedStdout();


    EXPECT_FALSE(
        output.empty()
    );


    EXPECT_NE(
        output.find("Packet :"),
        std::string::npos
    );


    // Header確認
    EXPECT_NE(
        output.find("aa"),
        std::string::npos
    );


    EXPECT_NE(
        output.find("55"),
        std::string::npos
    );
}

TEST(PacketTest, CreateBinaryPacketEmpty)
{
    std::vector<uint8_t> data;

    EXPECT_THROW(
        createBinaryPacket(data),
        std::runtime_error
    );
}