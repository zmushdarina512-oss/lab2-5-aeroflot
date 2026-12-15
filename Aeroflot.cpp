#define _CRT_SECURE_NO_WARNINGS
#include "Aeroflot.h"
#include <stdexcept>

void Aeroflot::copyString(char*& dst, const char* src) {
    if (src == nullptr) { dst = nullptr; return; }
    dst = new char[strlen(src) + 1];
    strcpy(dst, src);
}

Aeroflot::Aeroflot() : flightNumber(0) {
    copyString(destination, "Unknown");
    copyString(planeType, "Unknown");
    std::cout << "[Default constructor] Aeroflot\n";
}

Aeroflot::Aeroflot(const char* dest, int num, const char* type) : flightNumber(num) {
    if (dest == nullptr || strlen(dest) == 0)
        throw std::invalid_argument("Destination cannot be empty");
    if (num <= 0)
        throw std::invalid_argument("Flight number must be positive");
    copyString(destination, dest);
    copyString(planeType, type);
    std::cout << "[Parameterized constructor] Aeroflot (flight " << flightNumber << ")\n";
}

Aeroflot::Aeroflot(const Aeroflot& other) : flightNumber(other.flightNumber) {
    copyString(destination, other.destination);
    copyString(planeType, other.planeType);
    std::cout << "[Copy constructor] Aeroflot (flight " << flightNumber << ")\n";
}

Aeroflot::~Aeroflot() {
    std::cout << "[Destructor] Aeroflot (flight " << flightNumber << ")\n";
    delete[] destination;
    delete[] planeType;
}

const char* Aeroflot::getDestination() const { return destination; }
int Aeroflot::getFlightNumber() const { return flightNumber; }
const char* Aeroflot::getPlaneType() const { return planeType; }

void Aeroflot::setDestination(const char* dest) {
    if (dest == nullptr || strlen(dest) == 0)
        throw std::invalid_argument("Destination cannot be empty");
    delete[] destination;
    copyString(destination, dest);
}

void Aeroflot::setFlightNumber(int num) {
    if (num <= 0)
        throw std::invalid_argument("Flight number must be positive");
    flightNumber = num;
}

void Aeroflot::setPlaneType(const char* type) {
    delete[] planeType;
    copyString(planeType, type);
}

Aeroflot& Aeroflot::operator=(const Aeroflot& other) {
    if (this == &other) return *this;
    delete[] destination;
    delete[] planeType;
    flightNumber = other.flightNumber;
    copyString(destination, other.destination);
    copyString(planeType, other.planeType);
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Aeroflot& a) {
    os << "Destination: " << a.destination << " | Flight: " << a.flightNumber
        << " | Plane: " << a.planeType;
    return os;
}

std::istream& operator>>(std::istream& is, Aeroflot& a) {
    char buf[256];
    std::cout << "Enter destination: ";
    is >> buf;
    a.setDestination(buf);
    std::cout << "Enter flight number: ";
    is >> a.flightNumber;
    if (a.flightNumber <= 0)
        throw std::invalid_argument("Flight number must be positive");
    std::cout << "Enter plane type: ";
    is >> buf;
    a.setPlaneType(buf);
    return is;
}