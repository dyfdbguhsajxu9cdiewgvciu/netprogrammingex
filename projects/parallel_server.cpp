#include <iostream>
#include <winsock2.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

DWORD WINAPI clientThread(LPVOID lpParam)
{
    SOCKET clientSocket = (SOCKET)lpParam;

    char buffer[1024];

    while (true)
    {
        int bytesReceived =
            recv(clientSocket,
                buffer,
                sizeof(buffer),
                0);

        if (bytesReceived <= 0)
            break;

        buffer[bytesReceived] = '\0';

        cout << "Client message: "
            << buffer << endl;

        send(clientSocket,
            buffer,
            strlen(buffer),
            0);
    }

    closesocket(clientSocket);

    cout << "Client disconnected"
        << endl;

    return 0;
}

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;

    sockaddr_in serverAddr;

    serverSocket =
        socket(AF_INET,
            SOCK_STREAM,
            0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5555);
    serverAddr.sin_addr.s_addr =
        INADDR_ANY;

    bind(serverSocket,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr));

    listen(serverSocket, 5);

    cout << "Parallel TCP server started..."
        << endl;

    while (true)
    {
        SOCKET clientSocket;

        sockaddr_in clientAddr;

        int clientSize =
            sizeof(clientAddr);

        clientSocket =
            accept(serverSocket,
                (sockaddr*)&clientAddr,
                &clientSize);

        cout << "New client connected"
            << endl;

        CreateThread(NULL,
            0,
            clientThread,
            (LPVOID)clientSocket,
            0,
            NULL);
    }

    closesocket(serverSocket);

    WSACleanup();

    return 0;
}