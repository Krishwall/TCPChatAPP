#include <iostream>
#include <string>
#include <winsock2.h>

#pragma comment(lib,"ws2_32.lib")
using namespace std;
int main()
{
    WSADATA wsData;

    WSAStartup(MAKEWORD(2,2),&wsData);

    SOCKET serverSocket=socket(AF_INET,SOCK_STREAM,0);
   
    sockaddr_in serverAddress{};
    serverAddress.sin_family=AF_INET;
    serverAddress.sin_addr.s_addr=INADDR_ANY;
    serverAddress.sin_port=htons(8080);

    bind(serverSocket,(sockaddr*)&serverAddress,sizeof(serverAddress));

    listen(serverSocket,5);

    cout<<"Server listening on port 8080..."<<endl;

    SOCKET clientSocket=accept(serverSocket,nullptr,nullptr);

    cout<<"Client connected!"<<endl;

    char buffer[1024];
    while(true)
    {
        memset(buffer,0,sizeof(buffer));
        int bytesReceived =recv(clientSocket,buffer,sizeof(buffer)-1,0);
        if(bytesReceived<=0)
            {cout<<"Client disconnected."<<endl;
            break;}
        cout<<"Client:"<<buffer<<endl;

        string message;
        cout<<"You:";
        getline(cin,message);

        send(clientSocket,message.c_str(),message.size(),0);
    }
    closesocket(clientSocket);
    closesocket(serverSocket);

    WSACleanup();
    return 0;
}