#include <iostream>
#Include <string>
#include "Logger.cpp"

int main()
{ 
    std::string filePath = '~/Learning/custom_implementations/LLD_Questions/LoggingSystem/check.out'
    Logger logger = Logger()
    logger.setDebugMode();
    logger.logToFilePath(filePath);
    
}
