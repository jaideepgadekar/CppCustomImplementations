#include <iostream>
#include <array>
#include <string>
constexpr int BUFFER_SIZE = 50;

struct Object
{
    std::string firstName;
    std::string lastName;
};


struct Chunk
{
    int packetId;
    int chunkNumber;
    size_t currentChunkSize;
    int totalChunks;
    std::array<char,BUFFER_SIZE> data;      
};
 
template<typename T>
std::vector<Chunk> toChunks(const T& obj, int packetId)
{
    auto serlializedData = reinterpret_cast<const char*>(&obj);
    int sizeOfData = sizeof(obj);
    int numChunks = (sizeOfData + BUFFER_SIZE - 1)/BUFFER_SIZE;
    
    std::vector<Chunk> chunks(numChunks);
    for(int i = 0; i < numChunks; i++)
    {
        size_t offset = i*BUFFER_SIZE;
        Chunk currentChunk;
        currentChunk.packetId = packetId;
        currentChunk.chunkNumber = i;
        currentChunk.totalChunks = numChunks;
        currentChunk.currentChunkSize = std::min<size_t>(BUFFER_SIZE,sizeOfData - offset);
        std::memcpy(currentChunk.data.data(), serlializedData + offset, currentChunk.currentChunkSize);
        chunks[i] = currentChunk;
    }

    return chunks; 
}

template<typename T>
T fromChunks(std::vector<Chunk>& chunks)
{
    T obj;
    if(chunks.size() == 0)
    {
        return obj;
    }
    
    int totalChunks = chunks[0].totalChunks;
    if(totalChunks != chunks.size())
    {
        std::cout << " Incomplete Data, unable to get Object from Chunks \n";
        return obj;
    }

    std::sort(chunks.begin(), chunks.end(), [](const Chunk& a,const Chunk&b){return a.chunkNumber < b.chunkNumber;});
      
    std::array<char,sizeof(T)> buffer{};
    for(int i = 0; i < totalChunks; i++)
    {
        auto& currentChunk = chunks[i];
        int offset = currentChunk.chunkNumber*BUFFER_SIZE;
        std::memcpy(buffer.data() + offset,currentChunk.data.data(),currentChunk.currentChunkSize); 
    }
    
    std::memcpy(&obj,buffer.data(), sizeof(T));
    return obj;   
}

