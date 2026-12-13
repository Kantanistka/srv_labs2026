#include <iostream>
#include <string>
#include <ctime>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    WSADATA data;
    WORD version = MAKEWORD(2, 2);
    int wsOk = WSAStartup(version, &data);
    if (wsOk != 0) {
        cerr << "Can't start Winsock! " << wsOk << endl;
        return 1;
    }

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(54000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    SOCKET out = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (out == INVALID_SOCKET) {
        cerr << "Can't create socket! " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    const double maxSessionSec = 60.0; // Лимит сессии в секундах
    const string stopSymbol = "/exit";
    clock_t startTime = clock();
    string msg;

    cout << "Type message to send (UDP). Type '" << stopSymbol
        << "' to quit or wait " << maxSessionSec << "s for timeout:" << endl;

    while (true) {
        double elapsed = (double)(clock() - startTime) / CLOCKS_PER_SEC;
        if (elapsed >= maxSessionSec) {
            cout << "\nSession time expired (" << maxSessionSec << "s). Exiting." << endl;
            break;
        }

        cout << "> ";
        if (!getline(cin, msg)) {
            break;
        }

        elapsed = (double)(clock() - startTime) / CLOCKS_PER_SEC;
        if (elapsed >= maxSessionSec) {
            cout << "Session time expired. Exiting without sending." << endl;
            break;
        }

        if (msg.empty()) {
            continue;
        }

        int sendOk = sendto(out, msg.c_str(), (int)msg.size(), 0, (sockaddr*)&server, sizeof(server));
        if (sendOk == SOCKET_ERROR) {
            cerr << "That didn't work! " << WSAGetLastError() << endl;
        }

        if (msg == stopSymbol) {
            cout << "Stop symbol sent. Exiting UDP client." << endl;
            break;
        }
    }

    closesocket(out);
    WSACleanup();
    return 0;
}
