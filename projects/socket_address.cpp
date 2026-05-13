#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

class SocketAddress
{
private:
    string hostname;

public:
    SocketAddress(const string& host)
    {
        hostname = host;
    }

    void resolve()
    {
        WSADATA wsaData;

        WSAStartup(MAKEWORD(2, 2), &wsaData);

        addrinfo hints;
        addrinfo* result;

        ZeroMemory(&hints, sizeof(hints));

        hints.ai_family = AF_INET;

        int res = getaddrinfo(hostname.c_str(), NULL, &hints, &result);

        if (res != 0)
        {
            cout << "Помилка getaddrinfo()" << endl;

            WSACleanup();

            return;
        }

        sockaddr_in* addr = (sockaddr_in*)result->ai_addr;

        char* ip = inet_ntoa(addr->sin_addr);

        cout << "Host: " << hostname << endl;
        cout << "IP: " << ip << endl;

        freeaddrinfo(result);

        WSACleanup();
    }
};

int main()
{
    string host;

    cout << "Введіть hostname: ";

    cin >> host;

    SocketAddress address(host);

    address.resolve();

    return 0;
}