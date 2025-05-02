#include <iostream>

int main(int arg, char* argv[])
{
    std::cout << "Arguments: ";
    for(int i = 1; i < arg; i++)
    {
        std::cout << argv[i] << " ";
    }
    std::cout << "\n";
    return 0;
}
