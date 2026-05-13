#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;

    sockaddr_in proxyAddr;

    clientSocket =
        socket(AF_INET,
            SOCK_DGRAM,
            0);

    proxyAddr.sin_family = AF_INET;
    proxyAddr.sin_port = htons(8000);
    proxyAddr.sin_addr.s_addr =
        inet_addr("127.0.0.1");

    char message[1024];

    cout << "Enter message: ";

    cin.getline(message, 1024);

    sendto(clientSocket,
        message,
        strlen(message),
        0,
        (sockaddr*)&proxyAddr,
        sizeof(proxyAddr));

    char buffer[1024];

    int proxySize =
        sizeof(proxyAddr);

    int bytesReceived =
        recvfrom(clientSocket,
            buffer,
            sizeof(buffer),
            0,
            (sockaddr*)&proxyAddr,
            &proxySize);

    buffer[bytesReceived] = '\0';

    cout << "Response: "
        << buffer << endl;

    closesocket(clientSocket);

    WSACleanup();

    return 0;
}