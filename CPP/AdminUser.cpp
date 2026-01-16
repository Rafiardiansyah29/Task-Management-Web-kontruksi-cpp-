#include "AdminUser.h"
#include <iostream>

void AdminUser::manageUsers() {
    std::cout << "Admin " << username << " sedang mengelola pengguna." << std::endl;
    // Implementation for user management functionality
}

void AdminUser::displayInfo() const {
    User::displayInfo();
    std::cout << "Level Admin: " << adminLevel << std::endl;
}