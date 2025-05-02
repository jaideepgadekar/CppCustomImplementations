#include <iostream>
#include <unordered_map>
#include <vector>
#include <random>
#include <unistd.h>
#include "Player.cpp"
class SnakeAndLadder
{   
    public:
        SnakeAndLadder(int boardSize,const std::vector<std::vector<int>>& snakes,const std::vector<std::vector<int>>& ladders,int players, int dices):
        m_boardSize(boardSize*boardSize),
        m_snakes(),
        m_ladders(),
        m_players(),
        m_dices(dices),
        rng(std::random_device{}()),
        dist(1,m_dices*6)
        {
            setSnakes(snakes);
            setLadders(ladders);
            setPlayers(players);
        }

        void play()
        {
            std::cout << "Start of Game \n";
            int n = m_players.size();
            for(int i = 0; i < n; i++)
            {
                std::cout << "Player No:" << m_players[i].playerNo() << " Position: " << m_players[i].getCurrentPos() << "\n";
            }
            int cnt = 0;
            bool breakLoop = false;
            while(true)
            {
                std::cout << "Round: " << cnt << " \n";
                for(int i = 0; i < n; i++)
                {
                    std::cout << "Player: " << m_players[i].playerNo() << " Turn \n";
                    //sleep(1);
                    int rnd = RollDice();
                    std::cout << "Dice Roll: " << rnd << " \n";
                    m_players[i].addToPos(rnd);
                    if(m_players[i].getCurrentPos() == m_boardSize)
                    {
                        std::cout << "Player: " << m_players[i].playerNo() << " Won!!!!! \n";
                        breakLoop = true;
                        break;
                    }
                    std::cout << "Player: " << m_players[i].playerNo() << " New Position: " << m_players[i].getCurrentPos() << " \n"; 
                    if(m_ladders.find(m_players[i].getCurrentPos()) != m_ladders.end())
                    {
                        std::cout << "Ladder Found to New Pos: " << m_ladders[m_players[i].getCurrentPos()] << "\n";
                        m_players[i].updatePos(m_ladders[m_players[i].getCurrentPos()]);
                    }
              
                    if(m_snakes.find(m_players[i].getCurrentPos()) != m_snakes.end())
                    { 
                        std::cout << "Oops! Snake Found and New Pos: " << m_snakes[m_players[i].getCurrentPos()] << "\n";
                        m_players[i].updatePos(m_snakes[m_players[i].getCurrentPos()]);
                    }
                    std::cout << "\n";
                }
                if(breakLoop)
                {
                    break;
                }
                cnt++;
                std::cout << "\n\n";
            }

            return;
        }

    private:
        int RollDice()
        {
           return dist(rng); 
        }
      

        void setSnakes(const std::vector<std::vector<int>>& snakes)
        {
            for(auto& it: snakes)
            {
                int start = it[0];
                int end = it[1];
                m_snakes[start] = end;
            }
            return;
        }

        void setLadders(const std::vector<std::vector<int>>& ladders)
        {
            for(auto& it: ladders)
            {
                int start = it[0];
                int end = it[1];
                m_ladders[start] = end;
              }
            return;
        }

        void setPlayers(int players)
        {
            for(int i = 1; i <= players;i++)
            {
                m_players.push_back(Player(i,m_boardSize));
            }
        } 
    
        int m_boardSize;
        std::unordered_map<int,int> m_snakes;
        std::unordered_map<int,int> m_ladders;
        std::vector<Player> m_players;
        int m_dices;       
        
        std::mt19937 rng;  // Mersenne Twister random number generator
        std::uniform_int_distribution<int> dist;
  };
