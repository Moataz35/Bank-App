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

}
