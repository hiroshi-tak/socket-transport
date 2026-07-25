#include "MessageHandler.h"

#include <iostream>
#include <iomanip>


void MessageHandler::handle(
    const Packet& packet
)
{

    switch(packet.type)
    {

        case MessageType::TEXT:
            handleText(packet);
            break;

        case MessageType::BINARY:
            handleBinary(packet);
            break;

        default:
            std::cout
                << "Unknown MessageType"
                << std::endl;
            break;
    }
}



void MessageHandler::handleText(
    const Packet& packet
)
{

    // Payload → String変換
    std::string message(
        packet.payload.begin(),
        packet.payload.end()
    );

    std::cout
        << "[TEXT] "
        << message
        << std::endl;

}

void MessageHandler::handleBinary(
    const Packet& packet
)
{

    // Binary表示
    std::cout
        << "[BINARY] ";

    for(auto data :
        packet.payload)
    {

        std::cout
            << "0x"
            << std::hex
            << std::setw(2)
            << std::setfill('0')
            << static_cast<int>(data)
            << " ";

    }

    std::cout
        << std::dec
        << std::endl;

}