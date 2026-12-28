#pragma once

#include <iomanip>
#include <iostream>
#include <string>

struct Location {
    std::string state;
    std::string city;
    std::string street;
    std::string apartmentNumber;
};

struct PropertyDetails {
    int rooms = 0;
    double areaInSquareMeters = 0.0;
    double price = 0.0;
};

class Property {
private:
    int id = 0;
    std::string name;
    std::string type;
    Location location;
    PropertyDetails details;
    bool highlighted = false;

public:
    Property() = default;
    Property(int id, const std::string& name, const std::string& type,
             const Location& location, const PropertyDetails& details,
             bool highlighted = false);

    void setName(const std::string& name);
    void setType(const std::string& type);
    void setLocation(const Location& location);
    void setRooms(int rooms);
    void setAreaInSquareMeters(double areaInSquareMeters);
    void setPrice(double price);
    void setHighlighted(bool highlighted);

    int getId() const;
    const std::string& getName() const;
    const std::string& getType() const;
    const Location& getLocation() const;
    int getRooms() const;
    double getAreaInSquareMeters() const;
    double getPrice() const;
    bool isHighlighted() const;

    void display() const;
};

inline Property::Property(int id, const std::string& name, const std::string& type,
                          const Location& location, const PropertyDetails& details,
                          bool highlighted)
    : id(id), name(name), type(type), location(location), details(details),
      highlighted(highlighted) {}

inline void Property::setName(const std::string& name) { this->name = name; }
inline void Property::setType(const std::string& type) { this->type = type; }
inline void Property::setLocation(const Location& location) { this->location = location; }
inline void Property::setRooms(int rooms) { this->details.rooms = rooms; }
inline void Property::setAreaInSquareMeters(double areaInSquareMeters) {
    this->details.areaInSquareMeters = areaInSquareMeters;
}
inline void Property::setPrice(double price) { this->details.price = price; }
inline void Property::setHighlighted(bool highlighted) { this->highlighted = highlighted; }

inline int Property::getId() const { return id; }
inline const std::string& Property::getName() const { return name; }
inline const std::string& Property::getType() const { return type; }
inline const Location& Property::getLocation() const { return location; }
inline int Property::getRooms() const { return details.rooms; }
inline double Property::getAreaInSquareMeters() const { return details.areaInSquareMeters; }
inline double Property::getPrice() const { return details.price; }
inline bool Property::isHighlighted() const { return highlighted; }

inline void Property::display() const {
    const char* highlight = highlighted ? " [HOT🔥]" : "";
    std::cout << "ID: " << id << "\nName: " << name << highlight
              << "\nType: " << type
              << "\nLocation: " << location.state << ", " << location.city
              << ", " << location.street << ", " << location.apartmentNumber
              << "\nRooms: " << details.rooms
              << "\nArea: " << details.areaInSquareMeters
              << "m²\nPrice: $" << std::fixed << std::setprecision(2) << details.price
              << std::endl;
}