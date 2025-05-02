#include <iostream>
#include <sys/socket.h>
#include "Utils.hpp"
#include <netinet/in.h>
#include <cstring>
#include <unistd.h>
#include <string>
#include <thread>

class Server
{ 
    public:
        Server(int port):
        m_port(port),
        m_serverSocket(-1),
        m_running(true)
        {
            setup_socket();
            accept_conections();
        }

        ~Server()
        {
            close(m_serverSocket);
            m_running = false;
        }


    private: 

        void setup_socket()
        {
            m_serverSocket = socket(AF_INET,SOCK_STREAM,0);
          
            sockaddr_in serverAddress{};
            serverAddress.sin_family = AF_INET;
            serverAddress.sin_port = htons(m_port);
            serverAddress.sin_addr.s_addr = INADDR_ANY;
            
            //Binding the Address
            int res = bind(m_serverSocket,(struct sockaddr*)&serverAddress,sizeof(serverAddress));
            if(res < 0)
            {
                perror("Bind Failed");
                close(m_serverSocket);
                exit(EXIT_FAILURE);
            }

            res = listen(m_serverSocket, 5);

            if(res < 0)
            {
                perror("Listen Failed");
                close(m_serverSocket);
                exit(EXIT_FAILURE);
            }

            std::cout << "Server Listening on the port" << m_port << "\n";
        }

        void accept_conections()
        {
            while(m_running)
            {
                sockaddr_in clientAddress{};
                socklen_t client_len = sizeof(clientAddress);
                int clientSocket = accept(m_serverSocket,(struct sockaddr*)&clientAddress, &client_len);
                if(clientSocket < 0)
                {
                    perror("Accept Failed");
                    continue;
                }
                
                std::cout << "Accepting Connection Request from New Client \n";
                
                std::thread clientThread(&Server::handle_client,this,clientSocket);
                clientThread.detach();
            }
        }

        void handle_client(int clientSocket)
        {
            std::vector<Chunk> recievedChunks;
            std::array<char,sizeof(Chunk)> buffer; 
            while(m_running)
            {
                int bytesRead = recv(clientSocket,buffer.data(),buffer.size(),0);
                if(bytesRead <= 0)
                {
                    continue;
                    std::cout << "Error in reading from Socket \n";
                    return;
                }

                Chunk currentChunk;
                std::memcpy(&currentChunk,buffer.data(),buffer.size());
                recievedChunks.push_back(std::move(currentChunk));
                
                if(currentChunk.totalChunks == recievedChunks.size())
                {
                    auto obj = fromChunks<Object>(recievedChunks);
                    std::cout << "Message: FirstName: " <<  obj.firstName << " LastName: " << obj.lastName << "\n"; 
                    recievedChunks.clear();
                }
            }
        }
        
        int m_port;
        int m_serverSocket;
        bool m_running;

};

int main()
{
    Server myServer(3000); 
}
