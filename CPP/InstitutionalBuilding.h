#ifndef INSTITUTIONAL_BUILDING_H
#define INSTITUTIONAL_BUILDING_H

#include "BuildingProject.h"

class InstitutionalBuilding : public BuildingProject {
private:
    std::string institutionType;
    int classrooms;
    int capacity;

public:
    // Default constructor
    InstitutionalBuilding() : BuildingProject(), institutionType(""), classrooms(0), capacity(0) {}
    
    // Parameterized constructor
    InstitutionalBuilding(int id, std::string n, std::string loc, double bud, 
                       std::string start, std::string end, std::string stat,
                       std::string type, int flrs, double ar,
                       std::string instType, int rooms, int cap)
        : BuildingProject(id, n, loc, bud, start, end, stat, type, flrs, ar),
          institutionType(instType), classrooms(rooms), capacity(cap) {}
    
    // Getters and setters
    std::string getInstitutionType() const { return institutionType; }
    void setInstitutionType(std::string type) { institutionType = type; }
    
    int getClassrooms() const { return classrooms; }
    void setClassrooms(int rooms) { classrooms = rooms; }
    
    int getCapacity() const { return capacity; }
    void setCapacity(int cap) { capacity = cap; }
    
    // Override display method
    void displayInfo() const override;
};

#endif // INSTITUTIONAL_BUILDING_H