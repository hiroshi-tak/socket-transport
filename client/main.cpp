#include "../app/CommunicationManager.h"
#include "../transport/TcpTransport.h"


int main()
{

    TcpTransport tcp(
        "127.0.0.1",
        5000
    );

    CommunicationManager manager(
        &tcp
    );

    manager.start();

    return 0;
}