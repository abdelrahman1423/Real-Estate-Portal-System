#pragma once

#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <queue>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "Property.h"
#include "PropertyNotFoundException.h"

class PropertiesManager {
private:
    std::unordered_map<int, Property> properties;
    std::unordered_map<std::string, std::unordered_set<int>> propertiesByType;
    std::unordered_map<std::string, std::unordered_set<int>> propertiesByState;
    std::map<int, std::unordered_set<int>> propertiesByRooms;
    std::map<double, std::unordered_set<int>> propertiesByArea;
    std::map<double, std::unordered_set<int>> propertiesByPrice;

    std::queue<Property> pendingProperties;
    int currentPropertyId = 0;

    template <typename IndexMap, typename Key>
    static void eraseFromIndex(IndexMap& index, const Key& key, int id);

    void displayPropertyMap(const std::unordered_set<int>& ids) const;

public:
    inline void submitPropertyData(const std::string& name, const std::string& type,
                                   const Location& location, const PropertyDetails& details,
                                   bool isAdmin);
    inline void insertProperty(const Property& property);
    inline void removeProperty(int id);
    inline Property getNextPendingProperty() const;
    inline void approvePendingProperty();
    inline void rejectPendingProperty();

    inline void displayProperties() const;
    inline void dispalayProperties() const;
    inline void displayPropertiesByType(const std::string& type) const;
    inline void displayPropertiesByState(const std::string& state) const;
    inline void displayPropertiesByRooms(int rooms) const;
    inline void dispalayPropertiesByRooms(int rooms) const;
    inline void displayPropertiesByArea(double area) const;
    inline void dispalayPropertiesByArea(double area) const;
    inline void displayPropertiesByPrice(double price) const;
    inline void displayPropertiesByPriceRange(double minPrice, double maxPrice) const;

    inline void compareProperties(const std::vector<int>& ids) const;
    inline void highlightProperty(int id);
    inline void unhighlightProperty(int id);

    inline std::vector<std::string> editOptions() const;
    inline void editProperty(int id, int choice);
    inline void editName(Property& property);
    inline void editType(Property& property);
    inline void editState(Property& property);
    inline void editCity(Property& property);
    inline void editStreet(Property& property);
    inline void editApartmentNumber(Property& property);
    inline void editRooms(Property& property);
    inline void editArea(Property& property);
    inline void editPrice(Property& property);

    inline void initialize();
};

template <typename IndexMap, typename Key>
inline void PropertiesManager::eraseFromIndex(IndexMap& index, const Key& key, int id) {
    auto it = index.find(key);
    if (it != index.end()) {
        it->second.erase(id);
        if (it->second.empty()) {
            index.erase(it);
        }
    }
}

inline void PropertiesManager::displayPropertyMap(const std::unordered_set<int>& ids) const {
    for (int id : ids) {
        auto it = properties.find(id);
        if (it != properties.end()) {
            std::cout << "----------------------------------" << std::endl;
            it->second.display();
        }
    }
    std::cout << "----------------------------------" << std::endl;
}

inline void PropertiesManager::submitPropertyData(const std::string& name, const std::string& type,
                                                const Location& location,
                                                const PropertyDetails& details, bool isAdmin) {
    Property property(++currentPropertyId, name, type, location, details);

    if (isAdmin) {
        insertProperty(property);
        std::cout << "The property has been added successfully." << std::endl;
    } else {
        pendingProperties.push(property);
        std::cout << "The property has been added to pending properties successfully." << std::endl;
    }
}

inline void PropertiesManager::insertProperty(const Property& property) {
    properties[property.getId()] = property;
    propertiesByType[property.getType()].insert(property.getId());
    propertiesByState[property.getLocation().state].insert(property.getId());
    propertiesByRooms[property.getRooms()].insert(property.getId());
    propertiesByArea[property.getAreaInSquareMeters()].insert(property.getId());
    propertiesByPrice[property.getPrice()].insert(property.getId());
}

inline void PropertiesManager::removeProperty(int id) {
    auto it = properties.find(id);
    if (it == properties.end()) {
        throw PropertyNotFoundException("Property not found.");
    }

    const Property property = it->second; // Copy before erasing to avoid use-after-erase UB
    properties.erase(it);

    eraseFromIndex(propertiesByType, property.getType(), id);
    eraseFromIndex(propertiesByState, property.getLocation().state, id);
    eraseFromIndex(propertiesByRooms, property.getRooms(), id);
    eraseFromIndex(propertiesByArea, property.getAreaInSquareMeters(), id);
    eraseFromIndex(propertiesByPrice, property.getPrice(), id);
}

inline Property PropertiesManager::getNextPendingProperty() const {
    if (pendingProperties.empty()) {
        throw PropertyNotFoundException("No pending properties available.");
    }
    return pendingProperties.front();
}

inline void PropertiesManager::approvePendingProperty() {
    if (pendingProperties.empty()) {
        throw PropertyNotFoundException("No pending properties available.");
    }
    Property property = pendingProperties.front();
    pendingProperties.pop();
    insertProperty(property);
}

inline void PropertiesManager::rejectPendingProperty() {
    if (pendingProperties.empty()) {
        throw PropertyNotFoundException("No pending properties available.");
    }
    pendingProperties.pop();
}

inline void PropertiesManager::displayProperties() const {
    if (properties.empty()) {
        std::cout << "No available properties." << std::endl;
        return;
    }
    for (const auto& entry : properties) {
        std::cout << "----------------------------------" << std::endl;
        entry.second.display();
    }
    std::cout << "----------------------------------" << std::endl;
}

inline void PropertiesManager::dispalayProperties() const {
    displayProperties();
}

inline void PropertiesManager::displayPropertiesByType(const std::string& type) const {
    auto it = propertiesByType.find(type);
    if (it == propertiesByType.end() || it->second.empty()) {
        std::cout << "No properties found of type " << type << "." << std::endl;
        return;
    }
    displayPropertyMap(it->second);
}

inline void PropertiesManager::displayPropertiesByState(const std::string& state) const {
    auto it = propertiesByState.find(state);
    if (it == propertiesByState.end() || it->second.empty()) {
        std::cout << "No properties found in state " << state << "." << std::endl;
        return;
    }
    displayPropertyMap(it->second);
}

inline void PropertiesManager::displayPropertiesByRooms(int rooms) const {
    auto it = propertiesByRooms.find(rooms);
    if (it == propertiesByRooms.end() || it->second.empty()) {
        std::cout << "No properties found with " << rooms << " rooms." << std::endl;
        return;
    }
    displayPropertyMap(it->second);
}

inline void PropertiesManager::dispalayPropertiesByRooms(int rooms) const {
    displayPropertiesByRooms(rooms);
}

inline void PropertiesManager::displayPropertiesByArea(double area) const {
    auto it = propertiesByArea.find(area);
    if (it == propertiesByArea.end() || it->second.empty()) {
        std::cout << "No properties found with area of " << area << " square meters." << std::endl;
        return;
    }
    displayPropertyMap(it->second);
}

inline void PropertiesManager::dispalayPropertiesByArea(double area) const {
    displayPropertiesByArea(area);
}

inline void PropertiesManager::displayPropertiesByPrice(double price) const {
    auto it = propertiesByPrice.find(price);
    if (it == propertiesByPrice.end() || it->second.empty()) {
        std::cout << "No properties found with price of $" << price << "." << std::endl;
        return;
    }
    displayPropertyMap(it->second);
}

inline void PropertiesManager::displayPropertiesByPriceRange(double minPrice, double maxPrice) const {
    auto start = propertiesByPrice.lower_bound(minPrice);
    auto end = propertiesByPrice.upper_bound(maxPrice);

    bool found = false;
    for (auto it = start; it != end; ++it) {
        if (!it->second.empty()) {
            found = true;
            displayPropertyMap(it->second);
        }
    }

    if (!found) {
        std::cout << "No properties found in the price range $" << minPrice << " - $" << maxPrice << "." << std::endl;
    }
}

inline void PropertiesManager::compareProperties(const std::vector<int>& ids) const {
    std::map<int, double> pricePerArea;

    for (int id : ids) {
        auto it = properties.find(id);

        std::cout << "----------------------------------" << std::endl;
        if (it != properties.end()) {
            const Property& property = it->second;
            const double area = property.getAreaInSquareMeters();
            if (area > 0.0) {
                pricePerArea.emplace(id, property.getPrice() / area);
            }
            property.display();
        } else {
            std::cout << "Property with ID " << id << " not found." << std::endl;
        }
    }

    if (!pricePerArea.empty()) {
        std::cout << "----------------------------------" << std::endl;
        std::cout << "Price per area comparison:" << std::endl;

        for (const auto& entry : pricePerArea) {
            std::cout << "Property ID: " << entry.first << ", Price per area: $"
                      << std::fixed << std::setprecision(2) << entry.second << std::endl;
        }
        std::cout << "----------------------------------" << std::endl;
    }
}

inline void PropertiesManager::highlightProperty(int id) {
    auto it = properties.find(id);
    if (it == properties.end()) {
        throw PropertyNotFoundException("Property not found.");
    }
    it->second.setHighlighted(true);
}

inline void PropertiesManager::unhighlightProperty(int id) {
    auto it = properties.find(id);
    if (it == properties.end()) {
        throw PropertyNotFoundException("Property not found.");
    }
    it->second.setHighlighted(false);
}

inline std::vector<std::string> PropertiesManager::editOptions() const {
    return {
        "1. Edit Name",
        "2. Edit Type",
        "3. Edit State",
        "4. Edit City",
        "5. Edit Street",
        "6. Edit Apartment Number",
        "7. Edit Rooms",
        "8. Edit Area",
        "9. Edit Price"
    };
}

inline void PropertiesManager::editProperty(int id, int choice) {
    auto it = properties.find(id);
    if (it == properties.end()) {
        throw PropertyNotFoundException("Property not found.");
    }

    Property property = it->second;
    removeProperty(id);

    switch (choice) {
        case 1:
            editName(property);
            break;
        case 2:
            editType(property);
            break;
        case 3:
            editState(property);
            break;
        case 4:
            editCity(property);
            break;
        case 5:
            editStreet(property);
            break;
        case 6:
            editApartmentNumber(property);
            break;
        case 7:
            editRooms(property);
            break;
        case 8:
            editArea(property);
            break;
        case 9:
            editPrice(property);
            break;
        default:
            std::cout << "Invalid choice." << std::endl;
            break;
    }

    insertProperty(property);
}

inline void PropertiesManager::editName(Property& property) {
    std::string name;
    std::cout << "Enter new property name: ";
    std::cin >> std::ws;
    std::getline(std::cin, name);
    property.setName(name);
    std::cout << "Property name updated successfully." << std::endl;
}

inline void PropertiesManager::editType(Property& property) {
    std::string type;
    std::cout << "Enter new property type: ";
    std::cin >> std::ws;
    std::getline(std::cin, type);
    property.setType(type);
    std::cout << "Property type updated successfully." << std::endl;
}

inline void PropertiesManager::editState(Property& property) {
    std::string state;
    std::cout << "Enter new state: ";
    std::cin >> std::ws;
    std::getline(std::cin, state);
    Location location = property.getLocation();
    location.state = state;
    property.setLocation(location);
    std::cout << "Property state updated successfully." << std::endl;
}

inline void PropertiesManager::editCity(Property& property) {
    std::string city;
    std::cout << "Enter new city: ";
    std::cin >> std::ws;
    std::getline(std::cin, city);
    Location location = property.getLocation();
    location.city = city;
    property.setLocation(location);
    std::cout << "Property city updated successfully." << std::endl;
}

inline void PropertiesManager::editStreet(Property& property) {
    std::string street;
    std::cout << "Enter new street: ";
    std::cin >> std::ws;
    std::getline(std::cin, street);
    Location location = property.getLocation();
    location.street = street;
    property.setLocation(location);
    std::cout << "Property street updated successfully." << std::endl;
}

inline void PropertiesManager::editApartmentNumber(Property& property) {
    std::string apartmentNumber;
    std::cout << "Enter new apartment number: ";
    std::cin >> std::ws;
    std::getline(std::cin, apartmentNumber);
    Location location = property.getLocation();
    location.apartmentNumber = apartmentNumber;
    property.setLocation(location);
    std::cout << "Property number updated successfully." << std::endl;
}

inline void PropertiesManager::editRooms(Property& property) {
    int rooms;
    std::cout << "Enter new number of rooms: ";
    std::cin >> rooms;
    property.setRooms(rooms);
    std::cout << "Property rooms updated successfully." << std::endl;
}

inline void PropertiesManager::editArea(Property& property) {
    double area;
    std::cout << "Enter new area in square meters: ";
    std::cin >> area;
    property.setAreaInSquareMeters(area);
    std::cout << "Property area updated successfully." << std::endl;
}

inline void PropertiesManager::editPrice(Property& property) {
    double price;
    std::cout << "Enter new price: ";
    std::cin >> price;
    property.setPrice(price);
    std::cout << "Property price updated successfully." << std::endl;
}

inline void PropertiesManager::initialize() {
    submitPropertyData("Cozy Apartment", "Apartment",
                       {"California", "Los Angeles", "Sunset Blvd", "101"},
                       {2, 55.5, 250000}, true);
    submitPropertyData("Spacious House", "House",
                       {"California", "Los Angeles", "Elm St", "202"},
                       {4, 150.0, 850000}, true);
    submitPropertyData("Traditional House", "House",
                       {"Texas", "Houston", "Main St", "606"},
                       {4, 180.0, 700000}, false);
    submitPropertyData("Cozy Cabin", "Cabin",
                       {"Colorado", "Denver", "Mountain Rd", "707"},
                       {2, 100.0, 400000}, false);

    currentPropertyId = 4;
}