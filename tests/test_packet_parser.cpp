#include <gtest/gtest.h>

#include "../common/PacketParser.h"
#include "../common/Packet.h"


TEST(PacketParserTest, ParsePacket)
{

    auto sendPacket =
        createPacket(
            MessageType::TEXT,
            "HELLO"
        );


    auto bytes =
        serializePacket(sendPacket);


    PacketParser parser;


    parser.append(
        bytes.data(),
        bytes.size()
    );


    Packet recv;


    bool result =
        parser.getPacket(
            recv
        );


    EXPECT_TRUE(result);


    EXPECT_EQ(
        recv.length,
        5
    );


    EXPECT_EQ(
        recv.payload[0],
        'H'
    );

}



TEST(PacketParserTest, SplitPacket)
{

    auto packet =
        createPacket(
            MessageType::TEXT,
            "HELLO"
        );


    auto data =
        serializePacket(packet);


    PacketParser parser;


    // 前半だけ受信
    parser.append(
        data.data(),
        3
    );


    Packet recv;


    EXPECT_FALSE(
        parser.getPacket(recv)
    );


    // 後半受信
    parser.append(
        data.data()+3,
        data.size()-3
    );


    EXPECT_TRUE(
        parser.getPacket(recv)
    );

}



TEST(PacketParserTest, CRCError)
{

    auto packet =
        createPacket(
            MessageType::TEXT,
            "HELLO"
        );


    auto data =
        serializePacket(packet);


    // CRC破壊
    data.back() ^= 0xFF;


    PacketParser parser;


    parser.append(
        data.data(),
        data.size()
    );


    Packet recv;


    EXPECT_FALSE(
        parser.getPacket(recv)
    );

}

TEST(PacketParserTest, InvalidHeader)
{
    std::vector<uint8_t> data =
    {
        0xAA,
        0x00,
        0x01,
        0x00,
        0xFE
    };

    PacketParser parser;
    Packet packet;

    parser.append(
        data.data(),
        data.size()
    );

    EXPECT_FALSE(
        parser.getPacket(packet)
    );
}