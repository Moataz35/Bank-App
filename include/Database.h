#pragma once

#include "FileEditor.h"
#include "StringerThings.h"
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
namespace fs = std::filesystem;


/*
    The class that will be stored by the Database must overload the operators: "<<", ">>", "=="
*/
template<typename T>
class Database {
private:
    fs::path filePath;
    std::vector<T> data;
public:
    Database();
    ~Database();
    void addElement(const T &s);
    void deleteElement(const T &s);
    void replaceElement(const T &oldElement, const T &newElement);
    bool isFound(const T &s);
    T getWithKey(const std::string& key);
private:
    void getDataFromDatabase();
    void refreshDatabase();
};

template<typename T>
Database<T>::Database() {
    fs::path databaseDirectory("database");

    if (!fs::exists(databaseDirectory)) {
        fs::create_directory(databaseDirectory);
    }
    
    filePath = databaseDirectory / "data.txt";

    if (!fs::exists(filePath)) {
        myfile::createFile(filePath);
    }

    std::cout << filePath << std::endl;

    getDataFromDatabase();
}


template<typename T>
Database<T>::~Database() {
    refreshDatabase();
}


// O(1)
template<typename T>
void Database<T>::addElement(const T &s) {
    data.push_back(s);
}


// O(n)
template<typename T>
void Database<T>::deleteElement(const T &s) {
    auto it = std::find(data.begin(), data.end(), s);
    if (it != data.end()) {
        data.erase(it);
    }
}


template<typename T>
void Database<T>::replaceElement(const T &oldElement, const T &newElement) {
    for (auto &element : data) {
        if (element == oldElement) {
            element = newElement;
            break;
        }
    }
}


template<typename T>
bool Database<T>::isFound(const T &s) {
    auto it = std::find(data.begin(), data.end(), s);
    if (it != data.end()) {
        return true;
    }
    return false;
}

template <typename T>
T Database<T>::getWithKey(const std::string &key) {
    std::ifstream file(filePath);

    int lineIndex = 0;
    std::string line;
    while (std::getline(file, line)) {
        if (stringer::isIn(line, key)) {
            file.close();
            return data[lineIndex];
        }
        lineIndex++;
    }

    file.close();
    throw std::runtime_error("Database::getWithKey(): The Key was not found.");
}

template<typename T>
void Database<T>::getDataFromDatabase() {
    std::ifstream file(filePath);

    if (!file.is_open()) {
        std::cout << "Database::getDataFromDatabase(): Failed to open the file";
        return;
    }

    T temp;
    file >> temp;
    while (!file.eof()) {
        data.push_back(temp);
        file >> temp;
    }

    file.close();
}


template<typename T>
void Database<T>::refreshDatabase() {
    std::ofstream file(filePath);

    if (!file.is_open()) {
        std::cout << "Database::refreshDatabase(): Failed to open the file";
        return;
    }

    for (auto &element : data) {
        file << element << std::endl;
    }

    file.close();
}
