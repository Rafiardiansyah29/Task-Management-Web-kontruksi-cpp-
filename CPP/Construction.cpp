#include "Construction.h"
#include <iostream>
#include <iomanip>

void Construction::displayInfo() const {
    std::cout << "ID Konstruksi: " << constructionId << std::endl;
    std::cout << "Nama: " << name << std::endl;
    std::cout << "Lokasi: " << location << std::endl;
    std::cout << "Anggaran: Rp" << std::fixed << std::setprecision(0) << budget << std::endl;
    std::cout << "Tanggal Mulai: " << startDate << std::endl;
    std::cout << "Tanggal Selesai: " << endDate << std::endl;
    std::cout << "Status: " << status << std::endl;
}