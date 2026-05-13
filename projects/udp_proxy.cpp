#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET proxySocket;

    sockaddr_in proxyAddr;
    sockaddr_in clientAddr;
    sockaddr_in serverAddr;

    int clientSize =
        sizeof(clientAddr);

    proxySocket =
        socket(AF_INET,
            SOCK_DGRAM,
            0);

    proxyAddr.sin_family = AF_INET;
    proxyAddr.sin_port = htons(8000);
    proxyAddr.sin_addr.s_addr =
        INADDR_ANY;

    bind(proxySocket,
        (sockaddr*)&proxyAddr,
        sizeof(proxyAddr));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9000);
    serverAddr.sin_addr.s_addr =
        inet_addr("127.0.0.1");

    cout << "UDP Proxy started..."
        << endl;

    char buffer[1024];

    while (true)
    {
        int bytesReceived =
            recvfrom(proxySocket,
                buffer,
                sizeof(buffer),
                0,
                (sockaddr*)&clientAddr,
                &clientSize);

        buffer[bytesReceived] = '\0';

        cout << "Client packet: "
            << buffer << endl;

        sendto(proxySocket,
            buffer,
            bytesReceived,
            0,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr));

        sockaddr_in tempAddr;

        int tempSize =
            sizeof(tempAddr);

        bytesReceived =
            recvfrom(proxySocket,
                buffer,
                sizeof(buffer),
                0,
                (sockaddr*)&tempAddr,
                &tempSize);

        sendto(proxySocket,
            buffer,
            bytesReceived,
            0,
            (sockaddr*)&clientAddr,
            clientSize);

        cout << "Response forwarded"
            << endl;
    }

    closesocket(proxySocket);

    WSACleanup();

    return 0;
}