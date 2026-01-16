#ifndef RESIDENTIAL_BUILDING_H
#define RESIDENTIAL_BUILDING_H

#include "BuildingProject.h"

class ResidentialBuilding : public BuildingProject {
private:
    int bedrooms;
    int bathrooms;

public:
    // Default constructor
    ResidentialBuilding() : BuildingProject(), bedrooms(0), bathrooms(0) {}
    
    // Parameterized constructor
    ResidentialBuilding(int id, std::string n, std::string loc, double bud, 
                       std::string start, std::string end, std::string stat,
                       std::string type, int flrs, double ar,
                       int beds, int baths)
        : BuildingProject(id, n, loc, bud, start, end, stat, type, flrs, ar),
          bedrooms(beds), bathrooms(baths) {}
    
    // Getters and setters
    int getBedrooms() const { return bedrooms; }
    void setBedrooms(int beds) { bedrooms = beds; }
    
    int getBathrooms() const { return bathrooms; }
    void setBathrooms(int baths) { bathrooms = baths; }
    
    // Override display method
    void displayInfo() const override;
};

#endif // RESIDENTIAL_BUILDING_H