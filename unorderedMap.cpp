#include <iostream>

template<typename KeyType,typename ValueType>
class Map
{
    Map(size_t initialCapacity = 16):
    mSize(initialCapacity),
    mcurrSize(0),
    mLoadFactor(0.5),
    { 
        mTable = new Node[mSize];
    }

    ~Map()
    {
        delete[] mTable;
    }

    void insert(const KeyType& key, ValueType& value)
    {
        int ind = hasher(key);
        while(mTable[ind].occ != Occupancy::EMPTY)
        {
            ind++;
            ind = ind%mSize;
        }
        mTable[ind] = Node(key,value,Occupancy::FILLED);
        mcurrSize++;
        float Factor = mSize*mLoadFactor;
        if(Factor > mcurrSize)
        {
            expand();
        }
    } 

    decltype(auto) operator[](const KeyType& key)
    {
       int hash = hasher(key);
       while(mTable[hash].occ != Occupancy::EMPTY)
       {
           auto& node = mTable[hash];
           if(node.key == key)
           {
              return node.val;
           }
          hash++;
       }
       return ValueType();
    }

    bool contains(const KeyType& key)
    {
        int hash = hasher(key);
        while(mTable[hash].occ != Occupancy::EMPTY)
        {
            auto& node = mTable[hash];
            if(node.key == key)
            {
                return true;
            }
            hash++;
        }
        return false;
    }

    bool remove(const KeyType& key)
    {
        int hash = hasher(key);
        while(mTable[hash] != Occupancy::EMPTY)
        {
            auto& val = mTable[hash];
            if(val.key == key)
            {
              val.occ = Occupancy::TOMBSTONE;
              mcurrSize--;
              return true;
            }
            hash++;
        }

        return false;
      
    }

    size_t size()
    {
        return mcurrSize;
    }

    size_t capacity()
    {
        return mSize;
    }
    
    private:
      enum class Occupancy {FILLED,EMPTY,TOMBSTONE};
      struct Node
      { 
          Node():
          key(),
          val(),
          occ(Occupancy::EMPTY)
          {}
        
          Node(KeyType key_, ValueType val_, Occupancy occ_):
          key(key_),
          val(val_),
          occ(occ_)
          {
          }

          KeyType key;
          ValueType val;
          Occupancy occ = Occupancy::EMPTY;
      };

      int HashFunction(const KeyType& key) const
      {
         int ind = hasher(key);
         while(mTable[ind].occ != Occupancy::EMPTY)
         {
            ind = (ind + 1)%mSize;
         }
         return ind;
      }
      
      void expand()
      {
          size_t newSize = mSize*2;
          Node* newTable = new Node[newSize];
          for(int i = 0; i < mcurrSize; i++)
          {
              newTable[i] = mTable[i];
          }
          
          Node* tmp = mTable;
          mSize = newSize;
          mTable = newTable;
          delete[] tmp;
      }
        
      size_t hasher(const KeyType& key) const
      {
          return (std::hash<KeyType>{}(key))%mSize;
      }
      Node* mTable;
      size_t mSize;
      size_t mcurrSize;
      float mLoadFactor;
}
