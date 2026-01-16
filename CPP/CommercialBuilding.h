#ifndef COMMERCIAL_BUILDING_H
#define COMMERCIAL_BUILDING_H

#include "BuildingProject.h"

class CommercialBuilding : public BuildingProject {
private:
    std::string businessType;
    int parkingSpaces;

public:
    // Default constructor
    CommercialBuilding() : BuildingProject(), businessType(""), parkingSpaces(0) {}
    
    // Parameterized constructor
    CommercialBuilding(int id, std::string n, std::string loc, double bud, 
                      std::string start, std::string end, std::string stat,
                      std::string type, int flrs, double ar,
                      std::string busType, int parking)
        : BuildingProject(id, n, loc, bud, start, end, stat, type, flrs, ar),
          businessType(busType), parkingSpaces(parking) {}
    
    // Getters and setters
    std::string getBusinessType() const { return businessType; }
    void setBusinessType(std::string type) { businessType = type; }
    
    int getParkingSpaces() const { return parkingSpaces; }
    void setParkingSpaces(int spaces) { parkingSpaces = spaces; }
    
    // Override display method
    void displayInfo() const override;
};

#endif // COMMERCIAL_BUILDING_H