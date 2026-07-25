#pragma once

#include "Packet.h"


class MessageHandler
{

    public:

        static void handle(
            const Packet& packet
        );

    private:

        static void handleText(
            const Packet& packet
        );

        static void handleBinary(
            const Packet& packet
        );

};