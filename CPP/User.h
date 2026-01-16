#ifndef USER_H
#define USER_H

#include <string>

class User {
protected:
    int userId;
    std::string username;
    std::string password;
    std::string email;

public:
    // Default constructor
    User() : userId(0), username(""), password(""), email("") {}
    
    // Parameterized constructor
    User(int id, std::string user, std::string pass, std::string mail) 
        : userId(id), username(user), password(pass), email(mail) {}
    
    // Virtual destructor for proper inheritance
    virtual ~User() {}
    
    // Authentication methods
    bool login(std::string user, std::string pass);
    bool registerUser();
    
    // Getters and setters
    int getUserId() const { return userId; }
    void setUserId(int id) { userId = id; }
    
    std::string getUsername() const { return username; }
    void setUsername(std::string user) { username = user; }
    
    std::string getPassword() const { return password; }
    void setPassword(std::string pass) { password = pass; }
    
    std::string getEmail() const { return email; }
    void setEmail(std::string mail) { email = mail; }
    
    // Virtual function for polymorphism
    virtual void displayInfo() const;
};

#endif // USER_H