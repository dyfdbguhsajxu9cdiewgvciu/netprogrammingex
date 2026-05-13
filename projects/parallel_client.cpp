#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;

    sockaddr_in serverAddr;

    clientSocket =
        socket(AF_INET,
            SOCK_STREAM,
            0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5555);
    serverAddr.sin_addr.s_addr =
        inet_addr("127.0.0.1");

    connect(clientSocket,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr));

    char message[1024];

    cout << "Enter message: ";

    cin.getline(message, 1024);

    send(clientSocket,
        message,
        strlen(message),
        0);

    char buffer[1024];

    int bytesReceived =
        recv(clientSocket,
            buffer,
            sizeof(buffer),
            0);

    buffer[bytesReceived] = '\0';

    cout << "Server response: "
        << buffer << endl;

    closesocket(clientSocket);

    WSACleanup();

    return 0;
}