#include "CommercialBuilding.h"
#include <iostream>

void CommercialBuilding::displayInfo() const {
    BuildingProject::displayInfo();
    std::cout << "Jenis Bisnis: " << businessType << std::endl;
    std::cout << "Tempat Parkir: " << parkingSpaces << std::endl;
}