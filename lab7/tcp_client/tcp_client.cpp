#include <iostream>
#include <string>
#include <ctime>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    string ipAddress = "127.0.0.1";
    int port = 54000;

    WSAData data;
    WORD ver = MAKEWORD(2, 2);
    int wsResult = WSAStartup(ver, &data);
    if (wsResult != 0) {
        cerr << "Can't start Winsock, Err #" << wsResult << endl;
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        cerr << "Can't create socket, Err #" << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in hint;
    hint.sin_family = AF_INET;
    hint.sin_port = htons(port);
    inet_pton(AF_INET, ipAddress.c_str(), &hint.sin_addr);

    int connResult = connect(sock, (sockaddr*)&hint, sizeof(hint));
    if (connResult == SOCKET_ERROR) {
        cerr << "Can't connect to server, Err #" << WSAGetLastError() << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    const double maxSessionSec = 60.0; // Выход по истечении 60 сек
    const string stopSymbol = "/exit";
    clock_t startTime = clock();

    char buf[4096];
    string userInput;

    cout << "Connected to server. Type '" << stopSymbol
        << "' to quit or wait " << maxSessionSec << "s for timeout." << endl;

    while (true) {
        double elapsed = (double)(clock() - startTime) / CLOCKS_PER_SEC;
        if (elapsed >= maxSessionSec) {
            cout << "\nSession time limit (" << maxSessionSec << "s) reached. Disconnecting." << endl;
            break;
        }

        cout << "> ";
        if (!getline(cin, userInput)) {
            break;
        }

        elapsed = (double)(clock() - startTime) / CLOCKS_PER_SEC;
        if (elapsed >= maxSessionSec) {
            cout << "Session time limit reached. Disconnecting." << endl;
            break;
        }

        if (userInput.empty()) {
            continue;
        }

        int sendResult = send(sock, userInput.c_str(), (int)userInput.size(), 0);
        if (sendResult == SOCKET_ERROR) {
            cerr << "Send failed, Err #" << WSAGetLastError() << endl;
            break;
        }

        if (userInput == stopSymbol) {
            cout << "Stop symbol sent. Closing client." << endl;
            break;
        }

        ZeroMemory(buf, sizeof(buf));
        int bytesReceived = recv(sock, buf, sizeof(buf) - 1, 0);
        if (bytesReceived > 0) {
            buf[bytesReceived] = '\0';
            cout << "SERVER> " << string(buf, 0, bytesReceived) << endl;
        }
        else if (bytesReceived == 0) {
            cout << "Server closed connection." << endl;
            break;
        }
        else {
            cerr << "Recv failed, Err #" << WSAGetLastError() << endl;
            break;
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}
