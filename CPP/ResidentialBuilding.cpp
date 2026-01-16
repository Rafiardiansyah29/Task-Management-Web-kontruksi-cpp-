#include "ResidentialBuilding.h"
#include <iostream>

void ResidentialBuilding::displayInfo() const {
    BuildingProject::displayInfo();
    std::cout << "Kamar Tidur: " << bedrooms << std::endl;
    std::cout << "Kamar Mandi: " << bathrooms << std::endl;
}