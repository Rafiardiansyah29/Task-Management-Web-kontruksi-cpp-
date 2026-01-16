#include "UserManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

UserManager::~UserManager() {
    // Clean up memory
    for (auto user : users) {
        delete user;
    }
    users.clear();
    currentUser = nullptr;
}

void UserManager::createUser(User* user) {
    users.push_back(user);
}

User* UserManager::readUser(int id) {
    for (auto user : users) {
        if (user->getUserId() == id) {
            return user;
        }
    }
    return nullptr;
}

bool UserManager::updateUser(int id, User* newData) {
    for (size_t i = 0; i < users.size(); i++) {
        if (users[i]->getUserId() == id) {
            delete users[i];
            users[i] = newData;
            return true;
        }
    }
    return false;
}

bool UserManager::deleteUser(int id) {
    for (auto it = users.begin(); it != users.end(); ++it) {
        if ((*it)->getUserId() == id) {
            delete *it;
            users.erase(it);
            return true;
        }
    }
    return false;
}

User* UserManager::authenticateUser(const std::string& username, const std::string& password) {
    for (auto user : users) {
        if (user->getUsername() == username && user->getPassword() == password) {
            return user;
        }
    }
    return nullptr;
}

std::vector<User*> UserManager::searchUsers(const std::string& keyword) {
    std::vector<User*> results;
    
    for (auto user : users) {
        // Search in username or email
        if (user->getUsername().find(keyword) != std::string::npos ||
            user->getEmail().find(keyword) != std::string::npos) {
            results.push_back(user);
        }
    }
    
    return results;
}

void UserManager::displayAllUsers() const {
    if (users.empty()) {
        std::cout << "No users found." << std::endl;
        return;
    }
    
    for (auto user : users) {
        user->displayInfo();
        std::cout << "------------------------" << std::endl;
    }
}

void UserManager::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Error opening file for saving." << std::endl;
        return;
    }
    
    for (auto user : users) {
        // Save basic user data
        file << user->getUserId() << ","
             << user->getUsername() << ","
             << user->getPassword() << ","
             << user->getEmail();
        
        // Check if admin and save admin level
        AdminUser* admin = dynamic_cast<AdminUser*>(user);
        if (admin) {
            file << ",A," << admin->getAdminLevel();
        } else {
            file << ",U,0";
        }
        
        file << std::endl;
    }
    
    file.close();
}

void UserManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error opening file for loading or file doesn't exist." << std::endl;
        return;
    }
    
    // Clean up existing data
    for (auto user : users) {
        delete user;
    }
    users.clear();
    
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() < 6) continue; // Skip invalid lines
        
        int id = std::stoi(tokens[0]);
        std::string username = tokens[1];
        std::string password = tokens[2];
        std::string email = tokens[3];
        std::string type = tokens[4];
        
        if (type == "A") {
            int adminLevel = std::stoi(tokens[5]);
            AdminUser* admin = new AdminUser(id, username, password, email, adminLevel);
            users.push_back(admin);
        } else {
            User* user = new User(id, username, password, email);
            users.push_back(user);
        }
        
        // Update nextId to be greater than any loaded id
        if (id >= nextId) {
            nextId = id + 1;
        }
    }
    
    file.close();
}