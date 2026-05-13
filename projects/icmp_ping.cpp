#include <iostream>
#include <cstdlib>

using namespace std;

int main()
{
    char host[100];

    cout << "Enter host: ";

    cin >> host;

    char command[200];

    sprintf(command,
        "ping %s",
        host);

    system(command);

    return 0;
}