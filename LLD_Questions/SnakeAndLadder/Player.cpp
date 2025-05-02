#include <iostream>
#include <string>
class Player
{
    public:
        Player(int playerNo,int maxBoardPos):
        m_currentPos(0),
        m_playerNo(playerNo),
        m_maxBoardPos(maxBoardPos)
        {
        }
    
        void updatePos(int pos)
        {
            m_currentPos = pos;
        }

        void addToPos(int num)
        {
            m_currentPos += num;
            m_currentPos = std::min(m_currentPos,m_maxBoardPos);
        }

        int getCurrentPos() const
        {
            return m_currentPos;
        }

        std::string playerName() const
        {
            return m_playerName;
        }

        int playerNo() const
        {
            return m_playerNo;
        }

    private:
        int m_currentPos;
        int m_maxBoardPos;
        int m_playerNo;
        std::string m_playerName;
};
