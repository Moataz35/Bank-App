#pragma once
#include <filesystem>
#include <string>
namespace fs = std::filesystem;

namespace myfile {

    /*
        A function to create file providing its path.
        It can fail to create the file because some reasons like:
        - There is a file with the same name already exists.
        - Access problem in the provided path.
    */
    bool createFile(fs::path filePath);

    /*
        Copy the content of a file (fromFile) to another file (destinationFile)
        Exeptions: throws std::runtime_error if the files doesn't exist or when it couldn't open them
    */
    void writeFileToFile(fs::path fromFile, fs::path destinationFile, bool append = true);

    /*
        - This function insert some bytes (data) in a specific position (insertPosition) in a file
        specified by its path (filePath).
        - dataSize: The size of object in bytes that (data) hold its address.
        - Exceptions: throws std::runtime_error if the file doesn't exist or if the insertPosition is out of file range
        - Complexity: O(fileSize * dataSize) olso depends on the hardware and the OS

    */
    void insertAtPosition(fs::path filePath, const int insertPosition, char* data, const int dataSize);

    /*
        - This function insert some bytes (data) at the end of a file specified by its path (filePath).
        - dataSize: The size of object that (data) hold its address.
        - Exceptions: throws std::runtime_error if the file doesn't exist.
        - Complexity: O(dataSize) olso depends on the hardware and the OS
    */
    void insertAtEnd(fs::path filePath, char* data, const int dataSize);

    /*
        - This function insert some bytes (data) at the begin of a file specified by its path (filePath).
        - dataSize: The size of object that (data) hold its address.
        - Exceptions: throws std::runtime_error if the file doesn't exist.
        - Complexity: O(fileSize * dataSize) olso depends on the hardware and the OS
    */
    void insertAtBegin(fs::path filePath, char* data, const int dataSize);

    /*
        Delete number of bytes from a file.
        - filePath: The full file path.
        - deletePosition: Index in the file to start delete at.
        - numberOfBytes: The number of bytes to delete from the file
        - Exceptions: throws std::runtime_error if the file doesn't exist or if the deletePosition is out of file range
        - Complexity: O(fileSize) olso depends on the hardware and the OS
    */
    void deleteAtPosition(fs::path filePath, const int deletePosition, const int numberOfbytes);

    /*
        @brief Read number of bytes from a file and write them to a place in memory.
        @param ```filePath```     The full file path to read from
        @param ```readPosition``` The index from which the function begin to read
        @param ```data```         provided address in memory to write the data in it
        @param ```dataSize```     number of bytes to read from the file
        
        @throws - throws ```std::runtime_error``` if the file doesn't exist or if the ```readPosition``` is out of file range
        
        @note - If there is no ```dataSize``` of bytes in the file after ```readPosition``` it only read the remaining bytes in the file
        @note - Complexity: O(dataSize) olso depends on the hardware and the OS
    */
    void readAtPosition(fs::path filePath, const int readPosition, char* data, const int dataSize);

    /*
        @brief  Replace number of bytes from a file by other bytes.
        
        @param filePath The full file path to replace its data
        @param replacePosition The index from which the function begin to replace
        @param data provided address in memory to the new data that will replace the current bytes
        @param dataSize number of bytes that will replace the bytes from the file.
        
        @throws - throws  ```std::runtime_error``` if the file doesn't exist or if the ```replacePosition``` is out of file range
        
        @note - If the ```replacePosition``` is at the end of the file the new bytes will be added at the end of the file.
        @note - Complexity: O(dataSize) olso depends on the hardware and the OS
    */
    void replaceAtPosition(fs::path filePath, const int replacePosition, char* data, const int dataSize);
    
}
