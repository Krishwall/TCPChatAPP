#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <mutex>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

vector<SOCKET> clients;
mutex clientsMutex;
void broadcastMessage(const string& message, SOCKET sender) {
    clientsMutex.lock();

    for (SOCKET client : clients) {
        if (client != sender) {
            send(
                client,
                message.c_str(),
                message.size(),
                0
            );
        }
    }

    clientsMutex.unlock();
}
void handleClient(SOCKET clientSocket) {
    char buffer[1024];

    while (true) {
        memset(buffer, 0, sizeof(buffer));

        int bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer) - 1,
            0
        );

        if (bytesReceived <= 0) {
            cout << "Client disconnected." << endl;
            break;
        }

        cout << "Client: " << buffer << endl;
        broadcastMessage(buffer,clientSocket);
    }
    clientsMutex.lock();

    for (auto it = clients.begin(); it != clients.end(); ++it) {
        if (*it == clientSocket) {
            clients.erase(it);
            break;
        }
    }

    clientsMutex.unlock();
    closesocket(clientSocket);
}

int main() {
    WSADATA wsaData;

    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET serverSocket = socket(
        AF_INET,
        SOCK_STREAM,
        0
    );

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    bind(
        serverSocket,
        (sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    listen(serverSocket, 5);

    cout << "Server listening on port 8080..." << endl;

    while (true) {
        SOCKET clientSocket = accept(
            serverSocket,
            nullptr,
            nullptr
        );

        cout << "Client connected!" << endl;

        clientsMutex.lock();
        clients.push_back(clientSocket);
        clientsMutex.unlock();

        thread(handleClient, clientSocket).detach();
    }

    closesocket(serverSocket);

    WSACleanup();

    return 0;
}
