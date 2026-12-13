#include <iostream>
#include <string>
#include <ctime>
#include <WS2tcpip.h>

#pragma comment(lib, "ws2_32.lib") //подключение библиотеки Winsock для работы с сокетами

using namespace std;

int main() {
    WSADATA data; //инициализация
    WORD version = MAKEWORD(2, 2); //запрашиваю версию
    int wsOk = WSAStartup(version, &data);
    if (wsOk != 0) {
        cerr << "Can't start Winsock! " << wsOk << endl;
        return 1;
    }

    SOCKET in = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);//создать IPv4 сокет для передачи отдельных датаграмм с использованием протокола UDP
    if (in == INVALID_SOCKET) {
        cerr << "Can't create socket! " << WSAGetLastError() << endl;
        WSACleanup();
        return 1;
    }

    //тайм аут ожидания входящих данных
    DWORD timeoutMs = 200; 
    setsockopt(in, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeoutMs, sizeof(timeoutMs));

    sockaddr_in serverHint;
    serverHint.sin_family = AF_INET; //адресное семейство IPv4
    serverHint.sin_port = htons(54000);
    serverHint.sin_addr.S_un.S_addr = ADDR_ANY;

    //привязка сокета к ip адресу и порту
    if (bind(in, (sockaddr*)&serverHint, sizeof(serverHint)) == SOCKET_ERROR) {
        cerr << "Can't bind socket! " << WSAGetLastError() << endl;
        closesocket(in);
        WSACleanup();
        return 1;
    }

    sockaddr_in client;
    int clientLength = sizeof(client);
    char buf[1024];

    //условия завершения рабоыт сервера
    const double maxLifetimeSec = 60.0; //макс время 60 сек
    const string stopSymbol = "/exit";
    clock_t startTime = clock();

    cout << "UDP Server is running on port 54000 (stop symbol: '" << stopSymbol
        << "', timeout: " << maxLifetimeSec << "s)..." << endl;
    //основной цикл udp ожидание и обработка входящих соо
    while (true) {
        double elapsed = (double)(clock() - startTime) / CLOCKS_PER_SEC;
        if (elapsed >= maxLifetimeSec) {
            cout << "Time limit reached. Stopping UDP server." << endl;
            break;
        }

        ZeroMemory(&client, clientLength);
        ZeroMemory(buf, sizeof(buf));

        int bytesIn = recvfrom(in, buf, sizeof(buf) - 1, 0, (sockaddr*)&client, &clientLength);
        if (bytesIn == SOCKET_ERROR) {
            int err = WSAGetLastError();
            if (err == WSAETIMEDOUT) {
                continue; // Просто проверяем таймер на следующей итерации
            }
            cerr << "Error receiving from client: " << err << endl;
            continue;
        }

        buf[bytesIn] = '\0';
        string msg(buf);

        char clientIp[256];
        ZeroMemory(clientIp, sizeof(clientIp));
        inet_ntop(AF_INET, &client.sin_addr, clientIp, sizeof(clientIp));

        cout << "Message recv from " << clientIp << " : " << msg << endl;

        if (msg == stopSymbol) {
            cout << "Stop symbol received. Stopping UDP server." << endl;
            break;
        }
    }

    closesocket(in);
    WSACleanup();
    return 0;
}