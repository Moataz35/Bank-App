#include <string>

namespace Console {
    
    std::string ReadLine();
    
    enum Color {
        BLACK = 30, RED, GREEN, YELLOW, BLUE, MAGENTA,
        CYAN, WHITE, DEFAULT = 39
    };

    void WriteColored(std::string& str, Color color);

    void WriteBold(const std::string &s);

    void WriteUnderlined(const std::string& s);


    void resetColors();

    void setTextBold();

    void unsetTextBold();

    void setAllTextUnderlined();

    void unsetAllTextUnderlined();

    void setAllTextColor(Color color);

    void setAllTextBackgroundColor(Color color);

    void clearScreen();
}