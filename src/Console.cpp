#include "Console.h"
#include <iostream>
#include <format>
#include <string>

#ifdef _WIN32
#include <Windows.h>
#endif


namespace Console {

    std::string ReadLine() {
        std::string temp;
        std::getline(std::cin, temp);
        return temp;
    }

    void WriteColored(std::string& str, Color color) {
        
        std::string colorCommand = "\x1b[" + std::to_string(color) + 'm';
        std::string resetCommand = "\x1b[" + std::to_string(Color::DEFAULT) + 'm';
        
        std::cout << colorCommand;
        std::cout << str;
        std::cout << resetCommand;
    }

    void WriteUnderlined(const std::string& s) {
        
        std::cout << "\x1b[4m";
        std::cout << s;
        std::cout << "\x1b[24m";
        
    }

    void WriteBold(const std::string &s) {
        
        std::cout << "\x1b[1m";
        std::cout << s;
        std::cout << "\x1b[22m";

    }

    void resetColors() {
        std::cout << "\x1b[0m";
    }

    void setTextBold() {
        std::cout << "\x1b[1m";
    }
    
    void unsetTextBold() {
        std::cout << "\x1b[22m";
    }

    void setAllTextUnderlined() {
        std::cout << "\x1b[4m";
    }

    void unsetAllTextUnderlined() {
        std::cout << "\x1b[24m";
    }

    void setAllTextColor(Color color) {
        std::cout << "\x1b[" << color << 'm';
    }

    void setAllTextBackgroundColor(Color color) {
        std::cout << "\x1b[" << color + 10 << 'm';
    }

    void clearScreen() {
        std::cout << "\x1b[2J";
    }
}
