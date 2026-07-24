#pragma once

#include "ITransport.h"

#include <string>

class UartTransport : public ITransport
{

    public:

        UartTransport(
            const std::string& device,
            int baudrate
        );

        bool open() override;

        int send(
            const std::vector<uint8_t>& data
        ) override;

        int receive(
            uint8_t* buffer,
            int size
        ) override;

        void close() override;

    private:

        // Device Path
        std::string device;

        // Baudrate
        int baudrate;

        // File Descriptor
        int fd{-1};

};