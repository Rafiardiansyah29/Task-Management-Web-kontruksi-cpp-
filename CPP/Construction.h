#ifndef CONSTRUCTION_H
#define CONSTRUCTION_H

#include <string>

class Construction {
protected:
    int constructionId;
    std::string name;
    std::string location;
    double budget;
    std::string startDate;
    std::string endDate;
    std::string status;

public:
    // Default constructor
    Construction() 
        : constructionId(0), name(""), location(""), budget(0.0), 
          startDate(""), endDate(""), status("Planned") {}
    
    // Parameterized constructor
    Construction(int id, std::string n, std::string loc, double bud, 
                 std::string start, std::string end, std::string stat)
        : constructionId(id), name(n), location(loc), budget(bud),
          startDate(start), endDate(end), status(stat) {}
    
    // Virtual destructor
    virtual ~Construction() {}
    
    // Getters and setters
    int getConstructionId() const { return constructionId; }
    void setConstructionId(int id) { constructionId = id; }
    
    std::string getName() const { return name; }
    void setName(std::string n) { name = n; }
    
    std::string getLocation() const { return location; }
    void setLocation(std::string loc) { location = loc; }
    
    double getBudget() const { return budget; }
    void setBudget(double bud) { budget = bud; }
    
    std::string getStartDate() const { return startDate; }
    void setStartDate(std::string date) { startDate = date; }
    
    std::string getEndDate() const { return endDate; }
    void setEndDate(std::string date) { endDate = date; }
    
    std::string getStatus() const { return status; }
    void setStatus(std::string stat) { status = stat; }
    
    // Virtual method for polymorphism
    virtual void displayInfo() const;
};

#endif // CONSTRUCTION_H