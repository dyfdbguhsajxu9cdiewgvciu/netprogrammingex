#include <iostream>
#include <fstream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;

    sockaddr_in serverAddr;

    clientSocket = socket(AF_INET,
        SOCK_STREAM,
        0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5555);
    serverAddr.sin_addr.s_addr =
        inet_addr("127.0.0.1");

    connect(clientSocket,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr));

    ifstream file("test.txt",
        ios::binary);

    string fileData(
        (istreambuf_iterator<char>(file)),
        istreambuf_iterator<char>());

    send(clientSocket,
        fileData.c_str(),
        fileData.size(),
        0);

    cout << "Файл відправлено" << endl;

    char hashBuffer[1024];

    int bytesReceived =
        recv(clientSocket,
            hashBuffer,
            sizeof(hashBuffer),
            0);

    string hashCode(hashBuffer,
        bytesReceived);

    cout << "Hash: "
        << hashCode << endl;

    closesocket(clientSocket);

    WSACleanup();

    return 0;
}