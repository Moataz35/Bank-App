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

}
