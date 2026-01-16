#include "ConstructionManager.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>

ConstructionManager::~ConstructionManager() {
    // Clean up memory
    for (auto construction : constructions) {
        delete construction;
    }
    constructions.clear();
}

void ConstructionManager::createConstruction(Construction* construction) {
    constructions.push_back(construction);
}

Construction* ConstructionManager::readConstruction(int id) {
    for (auto construction : constructions) {
        if (construction->getConstructionId() == id) {
            return construction;
        }
    }
    return nullptr;
}

bool ConstructionManager::updateConstruction(int id, Construction* newData) {
    for (size_t i = 0; i < constructions.size(); i++) {
        if (constructions[i]->getConstructionId() == id) {
            delete constructions[i];
            constructions[i] = newData;
            return true;
        }
    }
    return false;
}

bool ConstructionManager::deleteConstruction(int id) {
    for (auto it = constructions.begin(); it != constructions.end(); ++it) {
        if ((*it)->getConstructionId() == id) {
            delete *it;
            constructions.erase(it);
            return true;
        }
    }
    return false;
}

std::vector<Construction*> ConstructionManager::searchConstructions(const std::string& keyword) {
    std::vector<Construction*> results;
    
    for (auto construction : constructions) {
        // Search in name, location, or status
        if (construction->getName().find(keyword) != std::string::npos ||
            construction->getLocation().find(keyword) != std::string::npos ||
            construction->getStatus().find(keyword) != std::string::npos) {
            results.push_back(construction);
        }
    }
    
    return results;
}

void ConstructionManager::displayAllConstructions() const {
    if (constructions.empty()) {
        std::cout << "No constructions found." << std::endl;
        return;
    }
    
    for (auto construction : constructions) {
        construction->displayInfo();
        std::cout << "------------------------" << std::endl;
    }
}

void ConstructionManager::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file) {
        std::cerr << "Error opening file for saving." << std::endl;
        return;
    }
    
    for (auto construction : constructions) {
        // Save basic construction data
        file << construction->getConstructionId() << ","
             << construction->getName() << ","
             << construction->getLocation() << ","
             << construction->getBudget() << ","
             << construction->getStartDate() << ","
             << construction->getEndDate() << ","
             << construction->getStatus();
        
        // Check type and save specific data
        ResidentialBuilding* residential = dynamic_cast<ResidentialBuilding*>(construction);
        if (residential) {
            file << ",R,"
                 << residential->getBuildingType() << ","
                 << residential->getFloors() << ","
                 << residential->getArea() << ","
                 << residential->getBedrooms() << ","
                 << residential->getBathrooms();
        }
        
        CommercialBuilding* commercial = dynamic_cast<CommercialBuilding*>(construction);
        if (commercial) {
            file << ",C,"
                 << commercial->getBuildingType() << ","
                 << commercial->getFloors() << ","
                 << commercial->getArea() << ","
                 << commercial->getBusinessType() << ","
                 << commercial->getParkingSpaces();
        }
        
        InstitutionalBuilding* institutional = dynamic_cast<InstitutionalBuilding*>(construction);
        if (institutional) {
            file << ",I,"
                 << institutional->getBuildingType() << ","
                 << institutional->getFloors() << ","
                 << institutional->getArea() << ","
                 << institutional->getInstitutionType() << ","
                 << institutional->getClassrooms() << ","
                 << institutional->getCapacity();
        }
        
        file << std::endl;
    }
    
    file.close();
}

void ConstructionManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file) {
        std::cerr << "Error opening file for loading or file doesn't exist." << std::endl;
        return;
    }
    
    // Clean up existing data
    for (auto construction : constructions) {
        delete construction;
    }
    constructions.clear();
    
    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ',')) {
            tokens.push_back(token);
        }
        
        if (tokens.size() < 7) continue; // Skip invalid lines
        
        int id = std::stoi(tokens[0]);
        std::string name = tokens[1];
        std::string location = tokens[2];
        double budget = std::stod(tokens[3]);
        std::string startDate = tokens[4];
        std::string endDate = tokens[5];
        std::string status = tokens[6];
        
        if (tokens.size() > 7) {
            std::string type = tokens[7];
            
            if (type == "R" && tokens.size() >= 13) {
                // Residential building
                std::string buildingType = tokens[8];
                int floors = std::stoi(tokens[9]);
                double area = std::stod(tokens[10]);
                int bedrooms = std::stoi(tokens[11]);
                int bathrooms = std::stoi(tokens[12]);
                
                ResidentialBuilding* residential = new ResidentialBuilding(
                    id, name, location, budget, startDate, endDate, status,
                    buildingType, floors, area, bedrooms, bathrooms
                );
                constructions.push_back(residential);
            }
            else if (type == "C" && tokens.size() >= 13) {
                // Commercial building
                std::string buildingType = tokens[8];
                int floors = std::stoi(tokens[9]);
                double area = std::stod(tokens[10]);
                std::string businessType = tokens[11];
                int parkingSpaces = std::stoi(tokens[12]);
                
                CommercialBuilding* commercial = new CommercialBuilding(
                    id, name, location, budget, startDate, endDate, status,
                    buildingType, floors, area, businessType, parkingSpaces
                );
                constructions.push_back(commercial);
            }
            else if (type == "I" && tokens.size() >= 14) {
                // Institutional building
                std::string buildingType = tokens[8];
                int floors = std::stoi(tokens[9]);
                double area = std::stod(tokens[10]);
                std::string institutionType = tokens[11];
                int classrooms = std::stoi(tokens[12]);
                int capacity = std::stoi(tokens[13]);
                
                InstitutionalBuilding* institutional = new InstitutionalBuilding(
                    id, name, location, budget, startDate, endDate, status,
                    buildingType, floors, area, institutionType, classrooms, capacity
                );
                constructions.push_back(institutional);
            }
        }
        
        // Update nextId to be greater than any loaded id
        if (id >= nextId) {
            nextId = id + 1;
        }
    }
    
    file.close();
}