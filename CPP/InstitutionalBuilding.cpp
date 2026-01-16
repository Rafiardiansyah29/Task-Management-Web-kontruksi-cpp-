#include "InstitutionalBuilding.h"
#include <iostream>

void InstitutionalBuilding::displayInfo() const {
    BuildingProject::displayInfo();
    std::cout << "Jenis Institusi: " << institutionType << std::endl;
    std::cout << "Jumlah Ruang Kelas: " << classrooms << std::endl;
    std::cout << "Kapasitas: " << capacity << " orang" << std::endl;
}