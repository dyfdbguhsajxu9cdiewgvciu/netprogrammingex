#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main()
{
    WSADATA wsa;

    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET proxySocket;

    sockaddr_in proxyAddr;

    proxySocket =
        socket(AF_INET,
            SOCK_STREAM,
            0);

    proxyAddr.sin_family = AF_INET;
    proxyAddr.sin_port = htons(8080);
    proxyAddr.sin_addr.s_addr =
        INADDR_ANY;

    bind(proxySocket,
        (sockaddr*)&proxyAddr,
        sizeof(proxyAddr));

    listen(proxySocket, 5);

    cout << "Proxy server started..."
        << endl;

    while (true)
    {
        SOCKET clientSocket;

        sockaddr_in clientAddr;

        int clientSize =
            sizeof(clientAddr);

        clientSocket =
            accept(proxySocket,
                (sockaddr*)&clientAddr,
                &clientSize);

        cout << "Client connected"
            << endl;

        char buffer[4096];

        int bytesReceived =
            recv(clientSocket,
                buffer,
                sizeof(buffer),
                0);

        if (bytesReceived <= 0)
        {
            closesocket(clientSocket);
            continue;
        }

        SOCKET remoteSocket;

        sockaddr_in remoteAddr;

        remoteSocket =
            socket(AF_INET,
                SOCK_STREAM,
                0);

        remoteAddr.sin_family = AF_INET;
        remoteAddr.sin_port = htons(80);

        hostent* host =
            gethostbyname("example.com");

        memcpy(&remoteAddr.sin_addr,
            host->h_addr_list[0],
            host->h_length);

        connect(remoteSocket,
            (sockaddr*)&remoteAddr,
            sizeof(remoteAddr));

        const char* request =
            "GET / HTTP/1.0\r\n"
            "Host: example.com\r\n\r\n";

        send(remoteSocket,
            request,
            strlen(request),
            0);

        while ((bytesReceived =
            recv(remoteSocket,
                buffer,
                sizeof(buffer),
                0)) > 0)
        {
            send(clientSocket,
                buffer,
                bytesReceived,
                0);
        }

        closesocket(remoteSocket);
        closesocket(clientSocket);

        cout << "Response sent"
            << endl;
    }

    closesocket(proxySocket);

    WSACleanup();

    return 0;
}