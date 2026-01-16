#include "User.h"
#include <iostream>
#include <fstream>

bool User::login(std::string user, std::string pass) {
    std::ifstream file("users.txt");
    std::string line;
    std::string storedUser, storedPass;
    
    while (std::getline(file, line)) {
        size_t pos = line.find(",");
        if (pos != std::string::npos) {
            storedUser = line.substr(0, pos);
            storedPass = line.substr(pos + 1);
            
            if (storedUser == user && storedPass == pass) {
                username = user;
                password = pass;
                file.close();
                return true;
            }
        }
    }
    
    file.close();
    return false;
}

bool User::registerUser() {
    std::ofstream file("users.txt", std::ios::app);
    if (!file) {
        std::cerr << "Error membuka file untuk pendaftaran." << std::endl;
        return false;
    }
    
    file << username << "," << password << "," << email << "," << userId << std::endl;
    file.close();
    return true;
}

void User::displayInfo() const {
    std::cout << "ID Pengguna: " << userId << std::endl;
    std::cout << "Username: " << username << std::endl;
    std::cout << "Email: " << email << std::endl;
}