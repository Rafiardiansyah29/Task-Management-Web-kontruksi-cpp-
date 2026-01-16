#ifndef BUILDING_PROJECT_H
#define BUILDING_PROJECT_H

#include "Construction.h"

class BuildingProject : public Construction {
protected:
    std::string buildingType;
    int floors;
    double area;

public:
    // Default constructor
    BuildingProject() : Construction(), buildingType(""), floors(0), area(0.0) {}
    
    // Parameterized constructor
    BuildingProject(int id, std::string n, std::string loc, double bud, 
                   std::string start, std::string end, std::string stat,
                   std::string type, int flrs, double ar)
        : Construction(id, n, loc, bud, start, end, stat),
          buildingType(type), floors(flrs), area(ar) {}
    
    // Getters and setters
    std::string getBuildingType() const { return buildingType; }
    void setBuildingType(std::string type) { buildingType = type; }
    
    int getFloors() const { return floors; }
    void setFloors(int flrs) { floors = flrs; }
    
    double getArea() const { return area; }
    void setArea(double ar) { area = ar; }
    
    // Override display method
    void displayInfo() const override;
};

#endif // BUILDING_PROJECT_H