#pragma once

#include "Packet.h"


class MessageHandler
{

    public:

        void handle(
            const Packet& packet
        );

    private:

        void handleText(
            const Packet& packet
        );

        void handleBinary(
            const Packet& packet
        );

};