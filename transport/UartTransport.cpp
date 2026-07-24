#include "UartTransport.h"

#include <fcntl.h>
#include <unistd.h>
#include <termios.h>


UartTransport::UartTransport(
    const std::string& device,
    int baudrate
)
{

    this->device = device;
    this->baudrate = baudrate;

}

bool UartTransport::open()
{

    fd =
        ::open(
            device.c_str(),
            O_RDWR | O_NOCTTY
        );


    if(fd < 0)
    {
        return false;
    }

    termios tty{};

    if(tcgetattr(fd,&tty) != 0)
    {
        close();

        return false;
    }

    // Baudrate設定
    cfsetispeed(
        &tty,
        B115200
    );


    cfsetospeed(
        &tty,
        B115200
    );

    // 8bit, Non parity, 1 stop bit
    tty.c_cflag &=
        ~PARENB;

    tty.c_cflag &=
        ~CSTOPB;

    tty.c_cflag &= 
        ~CSIZE;

    tty.c_cflag |=
        CS8;

    tty.c_cflag |=
        CREAD |
        CLOCAL;

    // raw mode設定
    tty.c_lflag = 0;
    tty.c_iflag = 0;
    tty.c_oflag = 0;

    tcsetattr(
        fd,
        TCSANOW,
        &tty
    );

    return true;

}

int UartTransport::send(
    const std::vector<uint8_t>& data
)
{
    // UART送信
    int ret =
        write(
            fd,
            data.data(),
            data.size()
        );

    return ret;
}

int UartTransport::receive(
    uint8_t* buffer,
    int size
)
{
    // UART受信
    return read(
        fd,
        buffer,
        size
    );

}

void UartTransport::close()
{
    // UART終了
    if(fd >= 0)
    {
        ::close(fd);
        fd = -1;
    }

}