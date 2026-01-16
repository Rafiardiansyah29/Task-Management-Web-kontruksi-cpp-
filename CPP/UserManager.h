#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <vector>
#include <string>
#include "User.h"
#include "AdminUser.h"

class UserManager {
private:
    std::vector<User*> users;
    int nextId;
    User* currentUser;

public:
    // Constructor
    UserManager() : nextId(1), currentUser(nullptr) {}
    
    // Destructor to clean up memory
    ~UserManager();
    
    // CRUD operations
    void createUser(User* user);
    User* readUser(int id);
    bool updateUser(int id, User* newData);
    bool deleteUser(int id);
    
    // Authentication
    User* authenticateUser(const std::string& username, const std::string& password);
    
    // Search functionality
    std::vector<User*> searchUsers(const std::string& keyword);
    
    // Display all users
    void displayAllUsers() const;
    
    // Save and load data
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
    
    // Get next available ID
    int getNextId() { return nextId++; }
    
    // Current user management
    User* getCurrentUser() const { return currentUser; }
    void setCurrentUser(User* user) { currentUser = user; }
    bool isLoggedIn() const { return currentUser != nullptr; }
    void logout() { currentUser = nullptr; }
};

#endif // USER_MANAGER_H