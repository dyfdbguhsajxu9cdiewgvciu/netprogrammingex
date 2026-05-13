#include <iostream>
#include <winsock2.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;
    SOCKET clientSocket;

    sockaddr_in serverAddr;
    sockaddr_in clientAddr;

    int clientSize = sizeof(clientAddr);

    serverSocket = socket(AF_INET,
        SOCK_STREAM,
        0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5555);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr));

    listen(serverSocket, 1);

    cout << "Server started..." << endl;

    clientSocket = accept(serverSocket,
        (sockaddr*)&clientAddr,
        &clientSize);

    char buffer[1024];

    int bytesReceived;

    string fileData;

    while ((bytesReceived =
        recv(clientSocket,
            buffer,
            sizeof(buffer),
            0)) > 0)
    {
        fileData.append(buffer,
            bytesReceived);

        if (bytesReceived < sizeof(buffer))
            break;
    }

    cout << "File received" << endl;

    unsigned long hashValue = 0;

    for (int i = 0; i < fileData.length(); i++)
    {
        hashValue += fileData[i];
    }

    char hashString[100];

    sprintf(hashString, "%lu", hashValue);

    send(clientSocket,
        hashString,
        strlen(hashString),
        0);

    cout << "Hash sent: "
        << hashString << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();

    return 0;
}