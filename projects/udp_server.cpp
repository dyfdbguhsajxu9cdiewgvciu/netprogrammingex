#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;

    sockaddr_in serverAddr;
    sockaddr_in clientAddr;

    int clientSize =
        sizeof(clientAddr);

    serverSocket =
        socket(AF_INET,
            SOCK_DGRAM,
            0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(9000);
    serverAddr.sin_addr.s_addr =
        INADDR_ANY;

    bind(serverSocket,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr));

    cout << "UDP Server started..."
        << endl;

    char buffer[1024];

    while (true)
    {
        int bytesReceived =
            recvfrom(serverSocket,
                buffer,
                sizeof(buffer),
                0,
                (sockaddr*)&clientAddr,
                &clientSize);

        buffer[bytesReceived] = '\0';

        cout << "Message: "
            << buffer << endl;

        const char* response =
            "Packet received";

        sendto(serverSocket,
            response,
            strlen(response),
            0,
            (sockaddr*)&clientAddr,
            clientSize);
    }

    closesocket(serverSocket);

    WSACleanup();

    return 0;
}