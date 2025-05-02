#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "Utils.hpp"
#include <string>
class Client
{
    public:
    Client(int port):
    m_serverPort(port),
    packetNo(-1)
    {
       setup_socket();
       const char* tmp = "Jaideep is here and he has connected to your server";
       send(m_serverPort,tmp,strlen(tmp),0);
    }

    void setup_socket()
    {
        
        m_clientSocket = socket(AF_INET,SOCK_STREAM,0);

        sockaddr_in serverAddresss;
        serverAddresss.sin_family = AF_INET;
        serverAddresss.sin_port = htons(m_serverPort);
        inet_pton(AF_INET, "127.0.0.1", &serverAddresss.sin_addr); 
        int res = connect(m_clientSocket, (struct sockaddr*)&serverAddresss,sizeof(serverAddresss));
        if(res == -1)
        {
            std::cout << "Not able to connect to serverAddresss \n";
            return;
        }
        
    }
    
    template<typename T>
    bool sendData(const T& data)
    {
        auto chunks = toChunks(data, ++packetNo);
        for(auto& chunk: chunks)
        {
            std::array<char,sizeof(chunk)> buffer{};
            std::memcpy(buffer.data(),&chunk,sizeof(chunk));
            int res = send(m_clientSocket,buffer.data(),buffer.size(), 0);
            if(res < 0)
            {
                std::cout << "Message Not sent \n";
                return false;
            }
        }
        return true;
    } 
    private:
    int m_serverPort;
    int m_clientSocket;
    int packetNo;

};

int main()
{
    Client myClient(3000);
    Object myObject;
    while(true)
    {
        std::string x, y;
        std::cout << "Specify FirstName: \n";
        std::cin >> x;
        std::cout << "Specify LastName: \n";
        std::cin >> y;
        std::cout << "FirstName: " << x << " LastName: " << y << "\n";
        myObject.firstName = x;
        myObject.lastName = y;
        myClient.sendData(myObject);

    }
    return 0;
    

}
