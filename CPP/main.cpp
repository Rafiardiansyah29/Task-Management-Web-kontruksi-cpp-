#include <iostream>
#include <string>
#include <limits>
#include "User.h"
#include "AdminUser.h"
#include "Construction.h"
#include "BuildingProject.h"
#include "ResidentialBuilding.h"
#include "CommercialBuilding.h"
#include "InstitutionalBuilding.h"
#include "UserManager.h"
#include "ConstructionManager.h"

// File paths for data storage
const std::string USER_FILE = "users.dat";
const std::string CONSTRUCTION_FILE = "constructions.dat";

// Function prototypes
void showMainMenu();
void showUserMenu();
void showAdminMenu();
void registerUser(UserManager& userManager);
bool loginUser(UserManager& userManager);
void manageConstructions(ConstructionManager& constructionManager);
void addConstruction(ConstructionManager& constructionManager);
void viewConstruction(ConstructionManager& constructionManager);
void updateConstructionMenu(ConstructionManager& constructionManager);
void deleteConstructionMenu(ConstructionManager& constructionManager);
void searchConstructions(ConstructionManager& constructionManager);
void manageUsers(UserManager& userManager);
void clearScreen();
void pauseScreen();

int main() {
    UserManager userManager;
    ConstructionManager constructionManager;
    
    // Load data from files
    userManager.loadFromFile(USER_FILE);
    constructionManager.loadFromFile(CONSTRUCTION_FILE);
    
    // Create default admin if no users exist
    if (userManager.searchUsers("").empty()) {
        AdminUser* admin = new AdminUser(userManager.getNextId(), "admin", "admin123", "admin@example.com", 1);
        userManager.createUser(admin);
        std::cout << "Akun admin default telah dibuat." << std::endl;
        std::cout << "Username: admin, Password: admin123" << std::endl;
        pauseScreen();
    }
    
    bool exit = false;
    while (!exit) {
        clearScreen();
        showMainMenu();
        
        int choice;
        std::cout << "Masukkan pilihan Anda: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                if (loginUser(userManager)) {
                    // Check if admin or regular user
                    AdminUser* admin = dynamic_cast<AdminUser*>(userManager.getCurrentUser());
                    if (admin) {
                        bool adminExit = false;
                        while (!adminExit) {
                            clearScreen();
                            showAdminMenu();
                            
                            int adminChoice;
                            std::cout << "Masukkan pilihan Anda: ";
                            std::cin >> adminChoice;
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            
                            switch (adminChoice) {
                                case 1:
                                    manageConstructions(constructionManager);
                                    break;
                                case 2:
                                    manageUsers(userManager);
                                    break;
                                case 3:
                                    searchConstructions(constructionManager);
                                    break;
                                case 4:
                                    userManager.logout();
                                    adminExit = true;
                                    break;
                                case 5:
                                    userManager.logout();
                                    adminExit = true;
                                    exit = true;
                                    break;
                                default:
                                    std::cout << "Pilihan tidak valid. Silakan coba lagi." << std::endl;
                                    pauseScreen();
                            }
                        }
                    } else {
                        // Regular user menu
                        bool userExit = false;
                        while (!userExit) {
                            clearScreen();
                            showUserMenu();
                            
                            int userChoice;
                            std::cout << "Masukkan pilihan Anda: ";
                            std::cin >> userChoice;
                            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                            
                            switch (userChoice) {
                                case 1:
                                    viewConstruction(constructionManager);
                                    break;
                                case 2:
                                    searchConstructions(constructionManager);
                                    break;
                                case 3:
                                    userManager.logout();
                                    userExit = true;
                                    break;
                                case 4:
                                    userManager.logout();
                                    userExit = true;
                                    exit = true;
                                    break;
                                default:
                                    std::cout << "Pilihan tidak valid. Silakan coba lagi." << std::endl;
                                    pauseScreen();
                            }
                        }
                    }
                }
                break;
            case 2:
                registerUser(userManager);
                break;
            case 3:
                exit = true;
                break;
            default:
                std::cout << "Pilihan tidak valid. Silakan coba lagi." << std::endl;
                pauseScreen();
        }
    }
    
    // Save data to files before exiting
    userManager.saveToFile(USER_FILE);
    constructionManager.saveToFile(CONSTRUCTION_FILE);
    
    std::cout << "Terima kasih telah menggunakan Sistem Manajemen Konstruksi Bangunan!" << std::endl;
    return 0;
}

void showMainMenu() {
    std::cout << "===== Sistem Manajemen Konstruksi Bangunan =====" << std::endl;
    std::cout << "1. Masuk" << std::endl;
    std::cout << "2. Daftar" << std::endl;
    std::cout << "3. Keluar" << std::endl;
}

void showUserMenu() {
    std::cout << "===== Menu Pengguna =====" << std::endl;
    std::cout << "1. Lihat Proyek Konstruksi" << std::endl;
    std::cout << "2. Cari Proyek Konstruksi" << std::endl;
    std::cout << "3. Keluar Akun" << std::endl;
    std::cout << "4. Keluar Aplikasi" << std::endl;
}

void showAdminMenu() {
    std::cout << "===== Menu Admin =====" << std::endl;
    std::cout << "1. Kelola Proyek Konstruksi" << std::endl;
    std::cout << "2. Kelola Pengguna" << std::endl;
    std::cout << "3. Cari Proyek Konstruksi" << std::endl;
    std::cout << "4. Keluar Akun" << std::endl;
    std::cout << "5. Keluar Aplikasi" << std::endl;
}

void registerUser(UserManager& userManager) {
    clearScreen();
    std::cout << "===== Pendaftaran Pengguna =====" << std::endl;
    
    std::string username, password, email;
    
    std::cout << "Masukkan username: ";
    std::getline(std::cin, username);
    
    std::cout << "Masukkan password: ";
    std::getline(std::cin, password);
    
    std::cout << "Masukkan email: ";
    std::getline(std::cin, email);
    
    // Check if username already exists
    if (!userManager.searchUsers(username).empty()) {
        std::cout << "Username sudah ada. Silakan pilih yang lain." << std::endl;
        pauseScreen();
        return;
    }
    
    User* newUser = new User(userManager.getNextId(), username, password, email);
    userManager.createUser(newUser);
    userManager.saveToFile(USER_FILE);
    
    std::cout << "Pendaftaran berhasil! Anda sekarang dapat masuk." << std::endl;
    pauseScreen();
}

bool loginUser(UserManager& userManager) {
    clearScreen();
    std::cout << "===== Login Pengguna =====" << std::endl;
    
    std::string username, password;
    
    std::cout << "Masukkan username: ";
    std::getline(std::cin, username);
    
    std::cout << "Masukkan password: ";
    std::getline(std::cin, password);
    
    User* user = userManager.authenticateUser(username, password);
    if (user) {
        userManager.setCurrentUser(user);
        std::cout << "Login berhasil! Selamat datang, " << user->getUsername() << "!" << std::endl;
        pauseScreen();
        return true;
    } else {
        std::cout << "Username atau password tidak valid. Silakan coba lagi." << std::endl;
        pauseScreen();
        return false;
    }
}

void manageConstructions(ConstructionManager& constructionManager) {
    bool back = false;
    while (!back) {
        clearScreen();
        std::cout << "===== Manajemen Konstruksi =====" << std::endl;
        std::cout << "1. Tambah Konstruksi Baru" << std::endl;
        std::cout << "2. Lihat Semua Konstruksi" << std::endl;
        std::cout << "3. Perbarui Konstruksi" << std::endl;
        std::cout << "4. Hapus Konstruksi" << std::endl;
        std::cout << "5. Kembali ke Menu Utama" << std::endl;
        
        int choice;
        std::cout << "Masukkan pilihan Anda: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1:
                addConstruction(constructionManager);
                break;
            case 2:
                viewConstruction(constructionManager);
                break;
            case 3:
                updateConstructionMenu(constructionManager);
                break;
            case 4:
                deleteConstructionMenu(constructionManager);
                break;
            case 5:
                back = true;
                break;
            default:
                std::cout << "Pilihan tidak valid. Silakan coba lagi." << std::endl;
                pauseScreen();
        }
    }
}

void addConstruction(ConstructionManager& constructionManager) {
    clearScreen();
    std::cout << "===== Tambah Konstruksi Baru =====" << std::endl;
    
    int id = constructionManager.getNextId();
    std::string name, location, startDate, endDate, status;
    double budget;
    
    std::cout << "Masukkan nama konstruksi: ";
    std::getline(std::cin, name);
    
    std::cout << "Masukkan lokasi: ";
    std::getline(std::cin, location);
    
    std::cout << "Masukkan anggaran: ";
    std::cin >> budget;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    std::cout << "Masukkan tanggal mulai (YYYY-MM-DD): ";
    std::getline(std::cin, startDate);
    
    std::cout << "Masukkan tanggal selesai (YYYY-MM-DD): ";
    std::getline(std::cin, endDate);
    
    std::cout << "Masukkan status (Direncanakan/Dalam Proses/Selesai): ";
    std::getline(std::cin, status);
    
    std::cout << "Pilih jenis bangunan:" << std::endl;
    std::cout << "1. Bangunan Residensial" << std::endl;
    std::cout << "2. Bangunan Komersial" << std::endl;
    std::cout << "3. Bangunan Institusi/Pendidikan" << std::endl;
    
    int buildingChoice;
    std::cout << "Masukkan pilihan Anda: ";
    std::cin >> buildingChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (buildingChoice == 1) {
        // Residential Building
        std::string buildingType;
        int floors, bedrooms, bathrooms;
        double area;
        
        std::cout << "Masukkan jenis bangunan (mis., Rumah, Apartemen): ";
        std::getline(std::cin, buildingType);
        
        std::cout << "Masukkan jumlah lantai: ";
        std::cin >> floors;
        
        std::cout << "Masukkan luas (m²): ";
        std::cin >> area;
        
        std::cout << "Masukkan jumlah kamar tidur: ";
        std::cin >> bedrooms;
        
        std::cout << "Masukkan jumlah kamar mandi: ";
        std::cin >> bathrooms;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        ResidentialBuilding* residential = new ResidentialBuilding(
            id, name, location, budget, startDate, endDate, status,
            buildingType, floors, area, bedrooms, bathrooms
        );
        constructionManager.createConstruction(residential);
    }
    else if (buildingChoice == 2) {
        // Commercial Building
        std::string buildingType, businessType;
        int floors, parkingSpaces;
        double area;
        
        std::cout << "Masukkan jenis bangunan (mis., Kantor, Mall): ";
        std::getline(std::cin, buildingType);
        
        std::cout << "Masukkan jumlah lantai: ";
        std::cin >> floors;
        
        std::cout << "Masukkan luas (m²): ";
        std::cin >> area;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        std::cout << "Masukkan jenis bisnis: ";
        std::getline(std::cin, businessType);
        
        std::cout << "Masukkan jumlah tempat parkir: ";
        std::cin >> parkingSpaces;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        CommercialBuilding* commercial = new CommercialBuilding(
            id, name, location, budget, startDate, endDate, status,
            buildingType, floors, area, businessType, parkingSpaces
        );
        constructionManager.createConstruction(commercial);
    }
    else if (buildingChoice == 3) {
        // Institutional Building
        std::string buildingType, institutionType;
        int floors, classrooms, capacity;
        double area;
        
        std::cout << "Masukkan jenis bangunan (mis., Sekolah, Universitas): ";
        std::getline(std::cin, buildingType);
        
        std::cout << "Masukkan jumlah lantai: ";
        std::cin >> floors;
        
        std::cout << "Masukkan luas (m²): ";
        std::cin >> area;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        std::cout << "Masukkan jenis institusi: ";
        std::getline(std::cin, institutionType);
        
        std::cout << "Masukkan jumlah ruang kelas: ";
        std::cin >> classrooms;
        
        std::cout << "Masukkan kapasitas total: ";
        std::cin >> capacity;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        InstitutionalBuilding* institutional = new InstitutionalBuilding(
            id, name, location, budget, startDate, endDate, status,
            buildingType, floors, area, institutionType, classrooms, capacity
        );
        constructionManager.createConstruction(institutional);
    }
    else {
        std::cout << "Pilihan tidak valid. Konstruksi tidak ditambahkan." << std::endl;
        pauseScreen();
        return;
    }
    
    constructionManager.saveToFile(CONSTRUCTION_FILE);
    std::cout << "Konstruksi berhasil ditambahkan!" << std::endl;
    pauseScreen();
}

void viewConstruction(ConstructionManager& constructionManager) {
    clearScreen();
    std::cout << "===== Proyek Konstruksi =====" << std::endl;
    constructionManager.displayAllConstructions();
    pauseScreen();
}

void updateConstructionMenu(ConstructionManager& constructionManager) {
    clearScreen();
    std::cout << "===== Perbarui Konstruksi =====" << std::endl;
    
    int id;
    std::cout << "Masukkan ID konstruksi yang akan diperbarui: ";
    std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    Construction* construction = constructionManager.readConstruction(id);
    if (!construction) {
        std::cout << "Konstruksi tidak ditemukan." << std::endl;
        pauseScreen();
        return;
    }
    
    // Display current information
    std::cout << "Informasi saat ini:" << std::endl;
    construction->displayInfo();
    
    // Get updated information
    std::string name, location, startDate, endDate, status;
    double budget;
    
    std::cout << "\nMasukkan nama konstruksi baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
    std::getline(std::cin, name);
    if (name.empty()) name = construction->getName();
    
    std::cout << "Masukkan lokasi baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
    std::getline(std::cin, location);
    if (location.empty()) location = construction->getLocation();
    
    std::cout << "Masukkan anggaran baru (atau 0 untuk mempertahankan yang saat ini): ";
    std::cin >> budget;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (budget == 0) budget = construction->getBudget();
    
    std::cout << "Masukkan tanggal mulai baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
    std::getline(std::cin, startDate);
    if (startDate.empty()) startDate = construction->getStartDate();
    
    std::cout << "Masukkan tanggal selesai baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
    std::getline(std::cin, endDate);
    if (endDate.empty()) endDate = construction->getEndDate();
    
    std::cout << "Masukkan status baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
    std::getline(std::cin, status);
    if (status.empty()) status = construction->getStatus();
    
    // Check type and update specific fields
    ResidentialBuilding* residential = dynamic_cast<ResidentialBuilding*>(construction);
    if (residential) {
        std::string buildingType;
        int floors = 0, bedrooms = 0, bathrooms = 0;
        double area = 0;
        
        std::cout << "Masukkan jenis bangunan baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
        std::getline(std::cin, buildingType);
        if (buildingType.empty()) buildingType = residential->getBuildingType();
        
        std::cout << "Masukkan jumlah lantai baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> floors;
        if (floors == 0) floors = residential->getFloors();
        
        std::cout << "Masukkan luas baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> area;
        if (area == 0) area = residential->getArea();
        
        std::cout << "Masukkan jumlah kamar tidur baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> bedrooms;
        if (bedrooms == 0) bedrooms = residential->getBedrooms();
        
        std::cout << "Masukkan jumlah kamar mandi baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> bathrooms;
        if (bathrooms == 0) bathrooms = residential->getBathrooms();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        ResidentialBuilding* newResidential = new ResidentialBuilding(
            id, name, location, budget, startDate, endDate, status,
            buildingType, floors, area, bedrooms, bathrooms
        );
        constructionManager.updateConstruction(id, newResidential);
    }
    
    CommercialBuilding* commercial = dynamic_cast<CommercialBuilding*>(construction);
    if (commercial) {
        std::string buildingType, businessType;
        int floors = 0, parkingSpaces = 0;
        double area = 0;
        
        std::cout << "Masukkan jenis bangunan baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
        std::getline(std::cin, buildingType);
        if (buildingType.empty()) buildingType = commercial->getBuildingType();
        
        std::cout << "Masukkan jumlah lantai baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> floors;
        if (floors == 0) floors = commercial->getFloors();
        
        std::cout << "Masukkan luas baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> area;
        if (area == 0) area = commercial->getArea();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        std::cout << "Masukkan jenis bisnis baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
        std::getline(std::cin, businessType);
        if (businessType.empty()) businessType = commercial->getBusinessType();
        
        std::cout << "Masukkan jumlah tempat parkir baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> parkingSpaces;
        if (parkingSpaces == 0) parkingSpaces = commercial->getParkingSpaces();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        CommercialBuilding* newCommercial = new CommercialBuilding(
            id, name, location, budget, startDate, endDate, status,
            buildingType, floors, area, businessType, parkingSpaces
        );
        constructionManager.updateConstruction(id, newCommercial);
    }
    
    InstitutionalBuilding* institutional = dynamic_cast<InstitutionalBuilding*>(construction);
    if (institutional) {
        std::string buildingType, institutionType;
        int floors = 0, classrooms = 0, capacity = 0;
        double area = 0;
        
        std::cout << "Masukkan jenis bangunan baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
        std::getline(std::cin, buildingType);
        if (buildingType.empty()) buildingType = institutional->getBuildingType();
        
        std::cout << "Masukkan jumlah lantai baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> floors;
        if (floors == 0) floors = institutional->getFloors();
        
        std::cout << "Masukkan luas baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> area;
        if (area == 0) area = institutional->getArea();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        std::cout << "Masukkan jenis institusi baru (atau tekan Enter untuk mempertahankan yang saat ini): ";
        std::getline(std::cin, institutionType);
        if (institutionType.empty()) institutionType = institutional->getInstitutionType();
        
        std::cout << "Masukkan jumlah ruang kelas baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> classrooms;
        if (classrooms == 0) classrooms = institutional->getClassrooms();
        
        std::cout << "Masukkan kapasitas baru (atau 0 untuk mempertahankan yang saat ini): ";
        std::cin >> capacity;
        if (capacity == 0) capacity = institutional->getCapacity();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        InstitutionalBuilding* newInstitutional = new InstitutionalBuilding(
            id, name, location, budget, startDate, endDate, status,
            buildingType, floors, area, institutionType, classrooms, capacity
        );
        constructionManager.updateConstruction(id, newInstitutional);
    }
    
    constructionManager.saveToFile(CONSTRUCTION_FILE);
    std::cout << "Konstruksi berhasil diperbarui!" << std::endl;
    pauseScreen();
}

void deleteConstructionMenu(ConstructionManager& constructionManager) {
    clearScreen();
    std::cout << "===== Hapus Konstruksi =====" << std::endl;
    
    int id;
    std::cout << "Masukkan ID konstruksi yang akan dihapus: ";
    std::cin >> id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    Construction* construction = constructionManager.readConstruction(id);
    if (!construction) {
        std::cout << "Konstruksi tidak ditemukan." << std::endl;
        pauseScreen();
        return;
    }
    
    // Display information and confirm deletion
    std::cout << "Konstruksi yang akan dihapus:" << std::endl;
    construction->displayInfo();
    
    char confirm;
    std::cout << "\nApakah Anda yakin ingin menghapus konstruksi ini? (y/n): ";
    std::cin >> confirm;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    
    if (confirm == 'y' || confirm == 'Y') {
        if (constructionManager.deleteConstruction(id)) {
            constructionManager.saveToFile(CONSTRUCTION_FILE);
            std::cout << "Konstruksi berhasil dihapus!" << std::endl;
        } else {
            std::cout << "Gagal menghapus konstruksi." << std::endl;
        }
    } else {
        std::cout << "Penghapusan dibatalkan." << std::endl;
    }
    
    pauseScreen();
}

void searchConstructions(ConstructionManager& constructionManager) {
    clearScreen();
    std::cout << "===== Cari Konstruksi =====" << std::endl;
    
    std::string keyword;
    std::cout << "Masukkan kata kunci pencarian: ";
    std::getline(std::cin, keyword);
    
    std::vector<Construction*> results = constructionManager.searchConstructions(keyword);
    
    if (results.empty()) {
        std::cout << "Tidak ditemukan konstruksi yang cocok dengan '" << keyword << "'." << std::endl;
    } else {
        std::cout << "Hasil pencarian untuk '" << keyword << "':" << std::endl;
        std::cout << "------------------------" << std::endl;
        
        for (auto construction : results) {
            construction->displayInfo();
            std::cout << "------------------------" << std::endl;
        }
    }
    
    pauseScreen();
}

void manageUsers(UserManager& userManager) {
    bool back = false;
    while (!back) {
        clearScreen();
        std::cout << "===== Manajemen Pengguna =====" << std::endl;
        std::cout << "1. Lihat Semua Pengguna" << std::endl;
        std::cout << "2. Tambah Admin Baru" << std::endl;
        std::cout << "3. Hapus Pengguna" << std::endl;
        std::cout << "4. Cari Pengguna" << std::endl;
        std::cout << "5. Kembali ke Menu Utama" << std::endl;
        
        int choice;
        std::cout << "Masukkan pilihan Anda: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        
        switch (choice) {
            case 1: {
                clearScreen();
                std::cout << "===== Semua Pengguna =====" << std::endl;
                userManager.displayAllUsers();
                pauseScreen();
                break;
            }
            case 2: {
                clearScreen();
                std::cout << "===== Tambah Admin Baru =====" << std::endl;
                
                std::string username, password, email;
                int adminLevel;
                
                std::cout << "Masukkan username: ";
                std::getline(std::cin, username);
                
                std::cout << "Masukkan password: ";
                std::getline(std::cin, password);
                
                std::cout << "Masukkan email: ";
                std::getline(std::cin, email);
                
                std::cout << "Masukkan level admin (1-3): ";
                std::cin >> adminLevel;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                // Check if username already exists
                if (!userManager.searchUsers(username).empty()) {
                    std::cout << "Username sudah ada. Silakan pilih yang lain." << std::endl;
                    pauseScreen();
                    break;
                }
                
                AdminUser* admin = new AdminUser(userManager.getNextId(), username, password, email, adminLevel);
                userManager.createUser(admin);
                userManager.saveToFile(USER_FILE);
                
                std::cout << "Admin berhasil ditambahkan!" << std::endl;
                pauseScreen();
                break;
            }
            case 3: {
                clearScreen();
                std::cout << "===== Hapus Pengguna =====" << std::endl;
                
                int id;
                std::cout << "Masukkan ID pengguna yang akan dihapus: ";
                std::cin >> id;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                User* user = userManager.readUser(id);
                if (!user) {
                    std::cout << "Pengguna tidak ditemukan." << std::endl;
                    pauseScreen();
                    break;
                }
                
                // Display information and confirm deletion
                std::cout << "Pengguna yang akan dihapus:" << std::endl;
                user->displayInfo();
                
                char confirm;
                std::cout << "\nApakah Anda yakin ingin menghapus pengguna ini? (y/n): ";
                std::cin >> confirm;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                
                if (confirm == 'y' || confirm == 'Y') {
                    if (userManager.deleteUser(id)) {
                        userManager.saveToFile(USER_FILE);
                        std::cout << "Pengguna berhasil dihapus!" << std::endl;
                    } else {
                        std::cout << "Gagal menghapus pengguna." << std::endl;
                    }
                } else {
                    std::cout << "Penghapusan dibatalkan." << std::endl;
                }
                
                pauseScreen();
                break;
            }
            case 4: {
                clearScreen();
                std::cout << "===== Cari Pengguna =====" << std::endl;
                
                std::string keyword;
                std::cout << "Masukkan kata kunci pencarian: ";
                std::getline(std::cin, keyword);
                
                std::vector<User*> results = userManager.searchUsers(keyword);
                
                if (results.empty()) {
                    std::cout << "Tidak ditemukan pengguna yang cocok dengan '" << keyword << "'." << std::endl;
                } else {
                    std::cout << "Hasil pencarian untuk '" << keyword << "':" << std::endl;
                    std::cout << "------------------------" << std::endl;
                    
                    for (auto user : results) {
                        user->displayInfo();
                        std::cout << "------------------------" << std::endl;
                    }
                }
                
                pauseScreen();
                break;
            }
            case 5:
                back = true;
                break;
            default:
                std::cout << "Pilihan tidak valid. Silakan coba lagi." << std::endl;
                pauseScreen();
        }
    }
}

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void pauseScreen() {
    std::cout << "\nTekan Enter untuk melanjutkan...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}