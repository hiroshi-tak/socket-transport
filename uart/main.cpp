#include "../app/CommunicationManager.h"
#include "../transport/UartTransport.h"

int main()
{
    UartTransport uart(
        "/dev/pts/8",
        115200
    );

    CommunicationManager manager(
        &uart
    );

    manager.start();

    return 0;
}