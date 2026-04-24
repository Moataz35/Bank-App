#pragma once

#include <string>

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


    bool isIn(const std::string& str, const std::string& key);

}