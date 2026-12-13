#include <iostream>
#include <string>
#include <ctime>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    WSADATA wsData;
    WORD ver = MAKEWORD(2, 2);
    int wsOk = WSAStartup(ver, &wsData);
    if (wsOk != 0) {
        cerr << "Can't Initialize winsock! Quitting" << endl;
        return 1;
    }

    SOCKET listening = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listening == INVALID_SOCKET) {
        cerr << "Can't create a socket! Quitting" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in hint;
    hint.sin_family = AF_INET;
    hint.sin_port = htons(54000);
    hint.sin_addr.S_un.S_addr = INADDR_ANY;

    if (bind(listening, (sockaddr*)&hint, sizeof(hint)) == SOCKET_ERROR) {
        cerr << "Can't bind socket! Quitting" << endl;
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    //перевод tcp сокета в режим ожидани€ вход€щих подключений
    if (listen(listening, SOMAXCONN) == SOCKET_ERROR) {
        cerr << "Can't listen on socket! Quitting" << endl;
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    cout << "TCP Server waiting for connections on port 54000..." << endl;

    sockaddr_in client;
    int clientSize = sizeof(client);

    //ожидание подключени€ клиента
    //accept() блокирует выполнение, пока не поступит запрос на соединение
    //после успешного подключени€ возвращаетс€ новый сокет clientSocket используюущийс€ непосредственно дл€ обмена данными
    SOCKET clientSocket = accept(listening, (sockaddr*)&client, &clientSize);

    if (clientSocket == INVALID_SOCKET) {
        cerr << "Accept failed! Quitting" << endl;
        closesocket(listening);
        WSACleanup();
        return 1;
    }

    //дл€ хранени€ имени,ip адрес€ и номера его порта
    char host[NI_MAXHOST];
    char service[NI_MAXSERV];
    ZeroMemory(host, NI_MAXHOST);
    ZeroMemory(service, NI_MAXSERV);

    if (getnameinfo((sockaddr*)&client, sizeof(client), host, NI_MAXHOST, service, NI_MAXSERV, 0) == 0) {
        cout << host << " connected on port " << service << endl;
    }
    else {
        inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
        cout << host << " connected on port " << ntohs(client.sin_port) << endl;
    }

    closesocket(listening);

    // “аймаут на recv (200 мс), чтобы провер€ть общее врем€ работы соединени€
    DWORD timeoutMs = 200;
    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs));

    const double maxConnectionSec = 60.0; // ¬ыход по истечении 60 сек
    const string stopSymbol = "/exit";
    clock_t startTime = clock();
    char buf[4096];

    while (true) {
        double elapsed = (double)(clock() - startTime) / CLOCKS_PER_SEC;
        if (elapsed >= maxConnectionSec) {
            cout << "Connection time limit (" << maxConnectionSec << "s) reached. Closing server." << endl;
            break;
        }

        ZeroMemory(buf, sizeof(buf));
        int bytesReceived = recv(clientSocket, buf, sizeof(buf) - 1, 0);
        if (bytesReceived == SOCKET_ERROR) {
            int err = WSAGetLastError();
            if (err == WSAETIMEDOUT) {
                continue;
            }
            cerr << "Error in recv(). Quitting" << endl;
            break;
        }

        if (bytesReceived == 0) {
            cout << "Client disconnected" << endl;
            break;
        }

        buf[bytesReceived] = '\0';
        string msgReceived(buf);
        cout << "Client: " << msgReceived << endl;

        if (msgReceived == stopSymbol) {
            cout << "Stop symbol received. Closing server." << endl;
            break;
        }

        send(clientSocket, buf, bytesReceived, 0);
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}