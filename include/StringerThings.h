#pragma once

#include <string>
#include <vector>

namespace stringer {

    /*
        @brief Try to convert a string to an integer and store the result if the user passed a valid pointer.
        @param ```str``` the string to convert
        @param ```result``` a pointer to an int to store the result in it. By default it's a null pointer.
        @return ```false``` if the string doesn't represent a number.
        @return ```true``` otherwise
    */
    bool TryCastToInt(std::string &str, int* result = nullptr);
    
    /*
        @brief Try to convert a string to an float and store the result if the user passed a valid pointer.
        @param ```str``` the string to convert
        @param ```result``` a pointer to an float to store the result in it. By default it's a null pointer.
        @return ```false``` if the string doesn't represent a number.
        @return ```true``` otherwise
    */
    bool TryCastToFloat(std::string &str, float* result = nullptr);


    /*
        @brief Check if a string is a substring of another one or not.
        @param ```str``` the string to search in it.
        @param ```key``` the string to search for.
        @return ```true``` if the key is a substring of the string str, and ```false``` otherwise.
    */
    bool isIn(const std::string& str, const std::string& key);


    /*
        @brief 
        Get all the words in a string, which are separated by a specific separator.

        @param ```str``` the string that contain the words
        @param ```separator``` the separator between words in the str

        @return 
        A vector of strings represents the words in the str

        @note
        Time Complexity: O(n) where n is the number of words in the str

        @note
        Memory: O(n + m) where m is the number of characters in the largest word in str
    */
    std::vector<std::string> separateString(const std::string& str, const char& separator = ' ');

}