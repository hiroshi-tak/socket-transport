#include "TcpServer.h"


int main()
{
    TcpServer server(
        5000
    );

    server.start();

    return 0;
}