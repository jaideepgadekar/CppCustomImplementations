#include <iostream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include "Utils.hpp"
#include <string>
class UDPClient
{
  public:
    UDPClient(int portNo):
    m_port(portNo)
    {
        setup_socket();
        sendData();
    }

    ~UDPClient()
    {
        m_running = false;
        close(m_clientSocket);
    }

    void sendData()
    {
        while(true)
        {
        std::cout << "Specify Name: \n";
        Object obj;
        std::cin >> obj.firstName >> obj.lastName;
        std::cout << "firstName: " << obj.firstName << 
        " LastName: " << obj.lastName << "\n"; 
        auto serializedData = reinterpret_cast<const char*>(&obj);
        send(m_clientSocket,serializedData,sizeof(obj),0);
        }
    }
  
    private:
      void setup_socket()
      {
         m_clientSocket = socket(AF_INET,SOCK_DGRAM,0);
         sockaddr_in serverAddress{};
         serverAddress.sin_family = AF_INET;
         serverAddress.sin_port = htons(m_port);
         inet_pton(AF_INET,"127.0.0.1", &serverAddress.sin_addr);

         socklen_t addLen = sizeof(serverAddress);

         int res = connect(m_clientSocket,(struct sockaddr*)&serverAddress,sizeof(serverAddress));
          
      }

    private:
      int m_port;
      int m_clientSocket;
      bool m_running;
};

int main()
{
    UDPClient client(3000); 
}

