#include <iostream>
#include <sys/socket.h>
#include "Utils.hpp"
#include <netinet/in.h>
#include <arpa/inet.h>
#include <array>
#include <unistd.h>
class UDPServer
{
   public:
      UDPServer(int portNo)
      :m_portNo(portNo),
       m_running(true)
      {
          setup_connection();
          handleClient();
      }

      ~UDPServer()
      {
          close(m_portNo);
          m_running = false;
      }

   private:
      void setup_connection()
      {
          m_serverSocket = socket(AF_INET,SOCK_DGRAM,0);

          if(m_serverSocket < 0)
          {
              std::cerr << "socket Failed" << strerror(errno) << "\n";
          }
          sockaddr_in serverAddress{};
          serverAddress.sin_family = AF_INET;
          serverAddress.sin_port = htons(m_portNo);
          // serverAddress.sin_addr.s_addr = AFADDR_ANY;
          if(inet_pton(AF_INET,"127.0.0.1",&serverAddress.sin_addr) <= 0)
          {
              std::cout << "Error in Setting Address \n";
          }
      
          //Binding Address to the Socket 
          int res = bind(m_serverSocket,(struct sockaddr*)&serverAddress,sizeof(serverAddress));
          if(res < 0)
          {
              std::cerr << "Bind failed: " << strerror(errno) << "\n";
              close(m_serverSocket);
              m_running = false;
              return;
          }
          
      }

      void handleClient()
      {
          while(m_running)
          {
              std::array<char,1024> buffer;
              sockaddr_in clientAddress;
              socklen_t addLen = sizeof(clientAddress);
              int bytes = recvfrom(m_serverSocket, buffer.data(),buffer.size(),0,
                                    (struct sockaddr*)&clientAddress,&addLen);
              if(bytes < 0)
              {
                  continue;
              }

              Object obj;
              std::memcpy(&obj,buffer.data(),sizeof(obj));
              std::cout << "FirstName: " << obj.firstName << " LastName: " << obj.lastName << "\n";

              
          }
      }

      int m_portNo;
      bool m_running;
      int m_serverSocket;
      
};

int main()
{
   UDPServer myServer(3000);  
}
