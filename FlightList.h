#pragma once
#include "Aeroflot.h"

class FlightList {
private:
    Aeroflot* data;
    int size;
    int capacity;
    void resize(int newCap);

public:
    FlightList();
    FlightList(const FlightList& other);
    ~FlightList();

    int getSize() const;
    void add(const Aeroflot& item, int pos);
    void remove(int pos);
    void edit(int pos);
    void sortByDestination();
    void printAll() const;
    void findByPlaneType(const char* type) const;

    Aeroflot& operator[](int idx);
    const Aeroflot& operator[](int idx) const;
};