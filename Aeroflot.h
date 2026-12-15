#pragma once
#include <iostream>
#include <cstring>

class Aeroflot {
private:
    char* destination;
    int flightNumber;
    char* planeType;
    void copyString(char*& dst, const char* src);

public:
    Aeroflot();
    Aeroflot(const char* dest, int num, const char* type);
    Aeroflot(const Aeroflot& other);
    ~Aeroflot();

    const char* getDestination() const;
    int getFlightNumber() const;
    const char* getPlaneType() const;

    void setDestination(const char* dest);
    void setFlightNumber(int num);
    void setPlaneType(const char* type);

    Aeroflot& operator=(const Aeroflot& other);
    friend std::ostream& operator<<(std::ostream& os, const Aeroflot& a);
    friend std::istream& operator>>(std::istream& is, Aeroflot& a);
};