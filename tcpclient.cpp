#include <iostream>
#include <string>
#include <thread>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;
void sendMessages(SOCKET clientSocket) {
    while (true) {
        string message;

        getline(cin, message);

        if (message == "exit") {
            break;
        }

        send(
            clientSocket,
            message.c_str(),
            message.size(),
            0
        );
    }
}
void receiveMessages(SOCKET clientSocket) {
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
            cout << "Disconnected from server." << endl;
            break;
        }

        cout << "\n" << buffer << endl;
        cout << "You: ";
    }
}
int main() {
    WSADATA wsaData;

    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr);

    connect(
        clientSocket,
        (sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    cout << "Connected to server!" << endl;

    thread sendThread(sendMessages, clientSocket);
    thread receiveThread(receiveMessages, clientSocket);

    sendThread.join();
    receiveThread.join();

    closesocket(clientSocket);

    WSACleanup();

    return 0;
}