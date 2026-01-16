#ifndef ADMIN_USER_H
#define ADMIN_USER_H

#include "User.h"

class AdminUser : public User {
private:
    int adminLevel;

public:
    // Default constructor
    AdminUser() : User(), adminLevel(1) {}
    
    // Parameterized constructor
    AdminUser(int id, std::string user, std::string pass, std::string mail, int level)
        : User(id, user, pass, mail), adminLevel(level) {}
    
    // Admin specific methods
    void manageUsers();
    
    // Getters and setters
    int getAdminLevel() const { return adminLevel; }
    void setAdminLevel(int level) { adminLevel = level; }
    
    // Override display method
    void displayInfo() const override;
};

#endif // ADMIN_USER_H