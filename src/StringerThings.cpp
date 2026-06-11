#include "StringerThings.h"
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <vector>

namespace stringer {

    bool TryCastToInt(std::string &str, int* result) {
        int temp = 0;

        try {
            temp = std::stoi(str);
        }
        catch (std::invalid_argument &except) {
            return false;
        }
        catch (std::out_of_range &except) {
            return false;
        }

        // first char must be + or -
        if (!isdigit(str[0]) && str[0] != '+' && str[0] != '-') {
            return false;
        }

        for (int i = 1; i < str.size(); i++) {
            
            if (!isdigit(str[i])) {
                return false;
            }
        }

        if (result != nullptr) {
            *result = temp;
        }

        return true;
    }

    bool TryCastToFloat(std::string &str, float *result) {
        float temp = 0;

        try {
            temp = std::stof(str);
        }
        catch (std::invalid_argument &except) {
            return false;
        }
        catch (std::out_of_range &except) {
            return false;
        }

        // first char must be + or -
        if (!isdigit(str[0]) && str[0] != '+' && str[0] != '-') {
            return false;
        }

        for (int i = 1; i < str.size(); i++) {
            
            // the char must be a digit or a dot
            if (!isdigit(str[i]) && str[i] != '.') {
                return false;
            }
        }

        if (result != nullptr) {
            *result = temp;
        }

        return true;
    }


    bool isIn(const std::string& str, const std::string& key) {

        if (str.size() < key.size()) {
            return false;
        }

        int left = 0, right = key.size() - 1;
        while (right < str.size()) {

            bool isEqual = true;
            for (int i = left, keyIndex = 0;
                 i <= right;
                  i++, keyIndex++) {

                if (str[i] != key[keyIndex]) {
                    isEqual = false;
                    break;
                }
            }

            if (isEqual) {
                return true;
            }
            
            right++;
            left++;
        }

        return false;
    }

    std::vector<std::string> separateString(const std::string& str, const char& separator) {
        std::vector<std::string> result;
        std::string temp;
        for (int i = 0; i < str.size(); i++) {
            if (str[i] != separator) {
                    temp.push_back(str[i]);
            }

            if (str[i] == separator || i == str.size() - 1) {
                if (!temp.empty()) {
                    result.push_back(temp);
                    temp.clear();
                }
            }
        }
        return result;
    }

}