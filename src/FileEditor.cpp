#include "FileEditor.h"
#include <filesystem>
#include <fstream>
#include <string>
namespace fs = std::filesystem;

namespace myfile {

    bool createFile(fs::path filePath) {

        if (std::filesystem::exists(filePath)) {

    #ifdef MYDEBUG
            std::cout << "createFile(): Can't create this file bacause it's already exists.\n";
    #endif
            return false;
        }

        std::ofstream fileCreator(filePath);
        if (!fileCreator.is_open()) {
            
    #ifdef MYDEBUG
            std::cout << "createFile(): Failed to create the file due to some reasons like permission problem.\n";
    #endif
            return false;
        }
        fileCreator.close();

    #ifdef MYDEBUG
        // The file was created successfully
        std::cout << "createFile(): The file was created successfully.";
    #endif
        return true;
    }


    void writeFileToFile(fs::path fromFile, fs::path destinationFile, bool append) {
        fs::resize_file(destinationFile, 0);

        std::ifstream from(fromFile, std::ios::binary);
        std::ofstream dist;
        if (append) {
            dist.open(destinationFile, std::ios::binary | std::ios::app);
        }
        else {
            dist.open(destinationFile, std::ios::binary);
        }

        if (!from.is_open() || !fs::exists(fromFile)) {
            throw std::runtime_error("writeFileToFile(): Failed to open the source file.");
        }

        if (!dist.is_open() || !fs::exists(destinationFile)) {
            throw std::runtime_error("writeFileToFile(): Failed to open the destination file.");
        }

        from.clear();
        dist.clear();

        from.seekg(0);
        dist.seekp(0);

        int fromFileSize = fs::file_size(fromFile);
        for (int i = 0; i < fromFileSize; i++) {
            char c = '\0';
            from.read(&c, sizeof(char));
            dist.write(&c, sizeof(char));
        }
    }

    void insertAtPosition(fs::path filePath, const int insertPosition, char* data, const int dataSize) {
        
        if (!fs::exists(filePath)) {
            throw std::runtime_error("insertAtPosition(): File doesn't exist.");
        }
        
        int fileSize = fs::file_size(filePath);

        if (insertPosition > fileSize || insertPosition < 0) {
            throw std::runtime_error("insertAtPosition(): Insert position is out of file range.");
        }

        std::fstream file(filePath, std::ios::in | std::ios::out | std::ios::binary);

        // Insert the new object at the end of the file
        file.clear();
        file.seekp(fileSize);
        file.write(data, dataSize);
        if (insertPosition == fileSize) {
            return;
        }

        // Swap with the previous bytes (we asume that the file size is divisible by dataSize)
        fileSize += dataSize;

        for (int i = fileSize - dataSize; i - dataSize >= 0 && i != insertPosition; i -= dataSize) {
            
            // Copy the previous object into a buffer
            std::string buffer(dataSize, '*');
            file.clear();
            file.seekg(i - dataSize);
            file.read(&(buffer[0]), dataSize);

            // Replace the previous object with the data
            file.clear();
            file.seekp(i - dataSize);
            file.write(data, dataSize);

            // Put the previous object in the current index
            file.clear();
            file.seekp(i);
            file.write(buffer.c_str(), dataSize);

        }

        file.close();
    }

    void insertAtEnd(fs::path filePath, char* data, const int dataSize) {
        if (!fs::exists(filePath)) {
            throw std::runtime_error("insertAtEnd(): File doesn't exist.");
        }
        
        int fileSize = fs::file_size(filePath);

        std::fstream file(filePath, std::ios::out | std::ios::binary);

        // Insert the new object at the end of the file
        file.clear();
        file.seekp(fileSize);
        file.write(data, dataSize);

        file.close();
    }

    void insertAtBegin(fs::path filePath, char* data, const int dataSize) {
        
        if (!fs::exists(filePath)) {
            throw std::runtime_error("insertAtBegin(): File doesn't exist.");
        }
        
        const int insertPosition = 0;
        int fileSize = fs::file_size(filePath);

        std::fstream file(filePath, std::ios::in | std::ios::out | std::ios::binary);

        // Insert the new object at the end of the file
        file.clear();
        file.seekp(fileSize);
        file.write(data, dataSize);
        if (insertPosition == fileSize) {
            return;
        }

        // Swap with the previous bytes (we asume that the file size is divisible by dataSize)
        fileSize += dataSize;

        for (int i = fileSize - dataSize; i - dataSize >= 0 && i != insertPosition; i -= dataSize) {
            
            // Copy the previous object into a buffer
            std::string buffer(dataSize, '*');
            file.clear();
            file.seekg(i - dataSize);
            file.read(&(buffer[0]), dataSize);

            // Replace the previous object with the data
            file.clear();
            file.seekp(i - dataSize);
            file.write(data, dataSize);

            // Put the previous object in the current index
            file.clear();
            file.seekp(i);
            file.write(buffer.c_str(), dataSize);

        }

        file.close();
    }

    void deleteAtPosition(fs::path filePath, const int deletePosition, const int numberOfbytes) {
        
        if (!fs::exists(filePath)) {
            throw std::runtime_error("deletePosition(): File doesn't exist.");
        }
        
        int fileSize = fs::file_size(filePath);

        if (deletePosition >= fileSize || deletePosition < 0) {
            throw std::runtime_error("deletePosition(): Delete position is out of file range.");
        }

        std::fstream file(filePath, std::ios::in | std::ios::out | std::ios::binary);
        
        // Copy all the bytes after the deleted bytes in the delete position then shrink the file to its new size.
        for (int i = deletePosition; i < fileSize - numberOfbytes; i++) {
            char c = '\0';
            file.seekg(i + numberOfbytes);
            file.read(&c, sizeof(char));
            
            file.seekp(i);
            file.write(&c, sizeof(char));
        }

        fs::resize_file(filePath, fileSize - numberOfbytes);
        file.close();
    }

    void readAtPosition(fs::path filePath, const int readPosition, char *data, const int dataSize) {

        if (!fs::exists(filePath)) {
            throw std::runtime_error("readAtPosition(): File doesn't exist.");
        }

        const int fileSize = fs::file_size(filePath);

        if (readPosition < 0 || readPosition >= fileSize) {
            throw std::runtime_error("readAtPosition(): readPosition out of range.");
        }

        std::ifstream file(filePath, std::ios::binary);
        file.clear();
        file.seekg(readPosition);
        file.read(data, dataSize);
        file.close();
    }

    void replaceAtPosition(fs::path filePath, const int replacePosition, char *data, const int dataSize) {
        
        if (!fs::exists(filePath)) {
            throw std::runtime_error("replaceAtPosition(): File doesn't exist.");
        }

        const int fileSize = fs::file_size(filePath);

        if (replacePosition < 0 || replacePosition >= fileSize) {
            throw std::runtime_error("replaceAtPosition(): replacePosition out of range.");
        }

        // This combination of opening modes prevents the stream from deleting the file content.
        std::fstream file(filePath, std::ios::in | std::ios::out | std::ios::binary);
        file.clear();
        file.seekp(replacePosition);
        file.write(data, dataSize);
        file.close();
    }
}
