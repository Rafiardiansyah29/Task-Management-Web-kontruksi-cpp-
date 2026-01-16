#include "BuildingProject.h"
#include <iostream>

void BuildingProject::displayInfo() const {
    Construction::displayInfo();
    std::cout << "Jenis Bangunan: " << buildingType << std::endl;
    std::cout << "Jumlah Lantai: " << floors << std::endl;
    std::cout << "Luas: " << area << " m²" << std::endl;
}