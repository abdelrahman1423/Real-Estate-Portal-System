#pragma once

#include <iostream>
#include <limits>
#include <string>
#include <vector>

#include "AccountsManager.h"
#include "PropertiesManager.h"

class RealEstatePortalSystem {
private:
    AccountsManager accountsManager;
    PropertiesManager propertiesManager;

    inline int promptChoice(int min, int max);
    inline void handleHomePageChoice(int choice);
    inline void adminPage(User& admin);
    inline std::vector<std::string> adminOptions();
    inline void displayOptions(const std::vector<std::string>& options);
    inline void handleAdminChoice(int choice);

    inline void manageUsers();
    inline std::vector<std::string> userManagementOptions();
    inline void handleUserManagementChoice(int choice);
    inline void removeUserById();
    inline int promptUserId();
    inline void editUserById();

    inline void manageProperties();
    inline std::vector<std::string> propertyManagementOptions();
    inline void handlePropertyManagementChoice(int choice);
    inline void removePropertyById();
    inline int promptPropertyId();
    inline void editPropertyById();
    inline void setHighlightById(bool highlight);
    inline void processPendingProperties();
    inline void processNextPendingProperty();

    inline void userPage(User& user);
    inline std::vector<std::string> userOptions();
    inline void handleUserChoice(int choice, User& user);
    inline void manageProfile(User& user);
    inline void submitNewProperty(bool isAdmin);
    inline void searchPropertiesWithFilters();
    inline std::vector<std::string> searchFilterOptions();
    inline void compareProperties();

    inline int promptInt(const std::string& label);
    inline double promptDouble(const std::string& label);

public:
    inline void homePage();
};

inline int RealEstatePortalSystem::promptInt(const std::string& label) {
    int value = 0;
    while (true) {
        std::cout << label;
        if (std::cin >> value) {
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a valid number.\n" << std::endl;
    }
}

inline double RealEstatePortalSystem::promptDouble(const std::string& label) {
    double value = 0.0;
    while (true) {
        std::cout << label;
        if (std::cin >> value) {
            return value;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter a valid number.\n" << std::endl;
    }
}

inline void RealEstatePortalSystem::homePage() {
    std::cout << "Welcome to the Real Estate Portal!" << std::endl;
    std::cout << "----------------------------------\n" << std::endl;

    int choice = 0;
    accountsManager.initialize();
    propertiesManager.initialize();

    do {
        std::cout << "1. Register\n" << "2. Login\n" << "3. Exit\n" << std::endl;
        choice = promptChoice(1, 3);
        std::cout << std::endl;
        handleHomePageChoice(choice);
    } while (choice != 3);
}

inline int RealEstatePortalSystem::promptChoice(int min, int max) {
    int choice = 0;

    do {
        choice = promptInt("Enter choice between " + std::to_string(min) + " and " + std::to_string(max) + ": ");

        if (choice < min || choice > max) {
            std::cout << "Invalid choice. Please try again.\n" << std::endl;
        }
    } while (choice < min || choice > max);

    return choice;
}

inline void RealEstatePortalSystem::handleHomePageChoice(int choice) {
    switch (choice) {
        case 1:
            accountsManager.registerPage();
            break;
        case 2:
            try {
                User user = accountsManager.loginPage();
                if (user.isAdmin()) {
                    adminPage(user);
                } else {
                    userPage(user);
                }
            } catch (const UserNotFoundException& e) {
                std::cout << e.what() << std::endl;
            }
            break;
        case 3:
            std::cout << "Exiting the system..." << std::endl;
            break;
        default:
            std::cout << "Invalid choice. Please try again." << std::endl;
            break;
    }
}

inline void RealEstatePortalSystem::adminPage(User& admin) {
    std::cout << "\nWelcome, " << admin.getUsername() << "!" << std::endl;

    std::vector<std::string> options = adminOptions();
    int choice = 0;
    const int exitChoice = static_cast<int>(options.size());

    do {
        displayOptions(options);
        choice = promptChoice(1, exitChoice);
        handleAdminChoice(choice);
    } while (choice != exitChoice);
}

inline std::vector<std::string> RealEstatePortalSystem::adminOptions() {
    return {
        "1. Manage Users",
        "2. Manage Properties",
        "3. Process Pending Properties",
        "4. Logout"
    };
}

inline void RealEstatePortalSystem::displayOptions(const std::vector<std::string>& options) {
    std::cout << "----------------------------------" << std::endl;
    for (const std::string& option : options) {
        std::cout << option << std::endl;
    }
    std::cout << "----------------------------------" << std::endl;
}

inline void RealEstatePortalSystem::handleAdminChoice(int choice) {
    switch (choice) {
        case 1:
            manageUsers();
            break;
        case 2:
            manageProperties();
            break;
        case 3:
            processPendingProperties();
            break;
        case 4:
            std::cout << "Logging out...\n" << std::endl;
            break;
        default:
            std::cout << "Invalid choice. Please try again.\n" << std::endl;
            break;
    }
}

inline void RealEstatePortalSystem::manageUsers() {
    std::vector<std::string> options = userManagementOptions();
    displayOptions(options);
    int choice = promptChoice(1, static_cast<int>(options.size()));
    handleUserManagementChoice(choice);
}

inline std::vector<std::string> RealEstatePortalSystem::userManagementOptions() {
    return {
        "1. Remove User",
        "2. Edit User"
    };
}

inline void RealEstatePortalSystem::handleUserManagementChoice(int choice) {
    switch (choice) {
        case 1:
            removeUserById();
            break;
        case 2:
            editUserById();
            break;
        default:
            std::cout << "Invalid choice. Please try again.\n" << std::endl;
            break;
    }
}

inline void RealEstatePortalSystem::removeUserById() {
    int id = promptUserId();

    try {
        accountsManager.removeUser(id);
        std::cout << "User has been removed." << std::endl;
    } catch (const UserNotFoundException& e) {
        std::cout << e.what() << std::endl;
    }
}

inline int RealEstatePortalSystem::promptUserId() {
    return promptInt("Enter user ID: ");
}

inline void RealEstatePortalSystem::editUserById() {
    std::vector<std::string> options = accountsManager.editOptions();
    displayOptions(options);

    int choice = promptChoice(1, static_cast<int>(options.size()));
    int id = promptUserId();

    try {
        accountsManager.editUser(id, choice);
    } catch (const UserNotFoundException& e) {
        std::cout << e.what() << std::endl;
    }
}

inline void RealEstatePortalSystem::manageProperties() {
    std::vector<std::string> options = propertyManagementOptions();
    displayOptions(options);
    int choice = promptChoice(1, static_cast<int>(options.size()));
    handlePropertyManagementChoice(choice);
}

inline std::vector<std::string> RealEstatePortalSystem::propertyManagementOptions() {
    return {
        "1. Submit New Property",
        "2. Remove Property",
        "3. Edit Property",
        "4. Highlight Property",
        "5. Unhighlight Property"
    };
}

inline void RealEstatePortalSystem::handlePropertyManagementChoice(int choice) {
    switch (choice) {
        case 1:
            submitNewProperty(true);
            break;
        case 2:
            removePropertyById();
            break;
        case 3:
            editPropertyById();
            break;
        case 4:
            setHighlightById(true);
            break;
        case 5:
            setHighlightById(false);
            break;
        default:
            std::cout << "Invalid choice. Please try again.\n" << std::endl;
            break;
    }
}

inline void RealEstatePortalSystem::removePropertyById() {
    int id = promptPropertyId();

    try {
        propertiesManager.removeProperty(id);
        std::cout << "Property has been removed." << std::endl;
    } catch (const PropertyNotFoundException& e) {
        std::cout << e.what() << std::endl;
    }
}

inline int RealEstatePortalSystem::promptPropertyId() {
    return promptInt("Enter property ID: ");
}

inline void RealEstatePortalSystem::editPropertyById() {
    std::vector<std::string> options = propertiesManager.editOptions();
    displayOptions(options);

    int choice = promptChoice(1, static_cast<int>(options.size()));
    int id = promptPropertyId();

    try {
        propertiesManager.editProperty(id, choice);
    } catch (const PropertyNotFoundException& e) {
        std::cout << e.what() << std::endl;
    }
}

inline void RealEstatePortalSystem::setHighlightById(bool highlight) {
    int id = promptPropertyId();

    try {
        if (highlight) {
            propertiesManager.highlightProperty(id);
            std::cout << "Property with ID " << id << " has been highlighted." << std::endl;
        } else {
            propertiesManager.unhighlightProperty(id);
            std::cout << "Property with ID " << id << " has been unhighlighted." << std::endl;
        }
    } catch (const PropertyNotFoundException& e) {
        std::cout << e.what() << std::endl;
    }
}

inline void RealEstatePortalSystem::processPendingProperties() {
    char choice = 'n';

    do {
        try {
            processNextPendingProperty();
            std::cout << "Do you want to process the next pending property? (y/n): ";
            std::cin >> choice;
        } catch (const PropertyNotFoundException& e) {
            std::cout << e.what() << std::endl;
            choice = 'n';
        }
    } while (choice == 'y' || choice == 'Y');
}

inline void RealEstatePortalSystem::processNextPendingProperty() {
    Property property = propertiesManager.getNextPendingProperty();
    std::cout << "\n----------------------------------" << std::endl;
    property.display();
    std::cout << "----------------------------------\n" << std::endl;

    std::cout << "Do you want to approve this property? (y/n): ";
    char choice = 'n';
    std::cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        propertiesManager.approvePendingProperty();
        std::cout << "The Property has been approved.\n" << std::endl;
    } else {
        propertiesManager.rejectPendingProperty();
        std::cout << "The Property has been rejected.\n" << std::endl;
    }
}

inline void RealEstatePortalSystem::userPage(User& user) {
    std::cout << "\nWelcome, " << user.getUsername() << "!" << std::endl;

    std::vector<std::string> options = userOptions();
    int choice = 0;
    const int exitChoice = static_cast<int>(options.size());

    do {
        displayOptions(options);
        choice = promptChoice(1, exitChoice);
        handleUserChoice(choice, user);
    } while (choice != exitChoice);
}

inline std::vector<std::string> RealEstatePortalSystem::userOptions() {
    return {
        "1. Manage Profile",
        "2. Submit New Property",
        "3. Display Properties",
        "4. Search Properties with Filters",
        "5. Compare Properties",
        "6. Logout"
    };
}

inline void RealEstatePortalSystem::handleUserChoice(int choice, User& user) {
    switch (choice) {
        case 1:
            manageProfile(user);
            break;
        case 2:
            submitNewProperty(false);
            break;
        case 3:
            propertiesManager.displayProperties();
            break;
        case 4:
            searchPropertiesWithFilters();
            break;
        case 5:
            compareProperties();
            break;
        case 6:
            std::cout << "Logging out...\n" << std::endl;
            break;
        default:
            std::cout << "Invalid choice. Please try again.\n" << std::endl;
            break;
    }
}

inline void RealEstatePortalSystem::manageProfile(User& user) {
    std::vector<std::string> options = accountsManager.editOptions();
    displayOptions(options);
    int choice = promptChoice(1, static_cast<int>(options.size()));

    try {
        accountsManager.editUser(user.getId(), choice);
    } catch (const UserNotFoundException& e) {
        std::cout << e.what() << std::endl;
    }
}

inline void RealEstatePortalSystem::submitNewProperty(bool isAdmin) {
    std::string name, type, state, city, street, apartmentNumber;

    std::cout << "----------------------------------" << std::endl;
    std::cout << "Enter property name: ";
    std::cin >> std::ws;
    std::getline(std::cin, name);

    std::cout << "Enter property type: ";
    std::cin >> std::ws;
    std::getline(std::cin, type);

    std::cout << "Enter property state: ";
    std::cin >> std::ws;
    std::getline(std::cin, state);

    std::cout << "Enter property city: ";
    std::cin >> std::ws;
    std::getline(std::cin, city);

    std::cout << "Enter property street: ";
    std::cin >> std::ws;
    std::getline(std::cin, street);

    std::cout << "Enter property apartement No.: ";
    std::cin >> std::ws;
    std::getline(std::cin, apartmentNumber);

    int rooms = promptInt("Enter number of rooms: ");
    double areaInSquareMeters = promptDouble("Enter property area in square meters: ");
    double price = promptDouble("Enter property price: $");

    Location location{state, city, street, apartmentNumber};
    PropertyDetails details{rooms, areaInSquareMeters, price};
    propertiesManager.submitPropertyData(name, type, location, details, isAdmin);
}

inline void RealEstatePortalSystem::searchPropertiesWithFilters() {
    std::vector<std::string> options = searchFilterOptions();
    displayOptions(options);
    int choice = promptChoice(1, static_cast<int>(options.size()));

    if (choice == 1) {
        std::string type;
        std::cout << "Enter property type: ";
        std::cin >> std::ws;
        std::getline(std::cin, type);
        propertiesManager.displayPropertiesByType(type);
    } else if (choice == 2) {
        std::string state;
        std::cout << "Enter property state: ";
        std::cin >> std::ws;
        std::getline(std::cin, state);
        propertiesManager.displayPropertiesByState(state);
    } else if (choice == 3) {
        int rooms = promptInt("Enter number of rooms: ");
        propertiesManager.displayPropertiesByRooms(rooms);
    } else if (choice == 4) {
        double area = promptDouble("Enter area in square meters: ");
        propertiesManager.displayPropertiesByArea(area);
    } else if (choice == 5) {
        double price = promptDouble("Enter price: ");
        propertiesManager.displayPropertiesByPrice(price);
    } else if (choice == 6) {
        double minPrice = promptDouble("Enter minimum price: ");
        double maxPrice = promptDouble("Enter maximum price: ");
        propertiesManager.displayPropertiesByPriceRange(minPrice, maxPrice);
    }
}

inline std::vector<std::string> RealEstatePortalSystem::searchFilterOptions() {
    return {
        "1. Search by Type",
        "2. Search by State",
        "3. Search by Rooms",
        "4. Search by Area",
        "5. Search by Price",
        "6. Search by Price Range"
    };
}

inline void RealEstatePortalSystem::compareProperties() {
    std::vector<int> propertyIds;
    int id = -1;

    std::cout << "Enter property IDs to compare (0 to stop): ";
    while (id != 0) {
        id = promptInt("");
        if (id != 0) {
            propertyIds.push_back(id);
        }
    }

    if (propertyIds.size() >= 2) {
        propertiesManager.compareProperties(propertyIds);
    } else {
        std::cout << "At least two properties are required for comparison." << std::endl;
    }
}