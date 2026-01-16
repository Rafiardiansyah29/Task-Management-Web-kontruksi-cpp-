#ifndef CONSTRUCTION_MANAGER_H
#define CONSTRUCTION_MANAGER_H

#include <vector>
#include <string>
#include "Construction.h"
#include "BuildingProject.h"
#include "ResidentialBuilding.h"
#include "CommercialBuilding.h"
#include "InstitutionalBuilding.h"

class ConstructionManager {
private:
    std::vector<Construction*> constructions;
    int nextId;

public:
    // Constructor
    ConstructionManager() : nextId(1) {}
    
    // Destructor to clean up memory
    ~ConstructionManager();
    
    // CRUD operations
    void createConstruction(Construction* construction);
    Construction* readConstruction(int id);
    bool updateConstruction(int id, Construction* newData);
    bool deleteConstruction(int id);
    
    // Search functionality
    std::vector<Construction*> searchConstructions(const std::string& keyword);
    
    // Display all constructions
    void displayAllConstructions() const;
    
    // Save and load data
    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
    
    // Get next available ID
    int getNextId() { return nextId++; }
};

#endif // CONSTRUCTION_MANAGER_H