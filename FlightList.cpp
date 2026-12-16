#define _CRT_SECURE_NO_WARNINGS
#include "FlightList.h"
#include <stdexcept>
#include <cstring>

void FlightList::resize(int newCap) {
    Aeroflot* nd = new Aeroflot[newCap];
    for (int i = 0; i < size; ++i) nd[i] = data[i];
    delete[] data;
    data = nd;
    capacity = newCap;
}

FlightList::FlightList() : data(nullptr), size(0), capacity(0) {
    std::cout << "[Constructor] FlightList\n";
}

FlightList::FlightList(const FlightList& other) : size(other.size), capacity(other.capacity) {
    data = new Aeroflot[capacity];
    for (int i = 0; i < size; ++i) data[i] = other.data[i];
    std::cout << "[Copy constructor] FlightList\n";
}

FlightList::~FlightList() {
    std::cout << "[Destructor] FlightList\n";
    delete[] data;
}

int FlightList::getSize() const { return size; }

void FlightList::add(const Aeroflot& item, int pos) {
    if (pos < 0 || pos > size)
        throw std::out_of_range("Add position out of range");
    if (size == capacity) resize(capacity == 0 ? 1 : capacity * 2);
    for (int i = size; i > pos; --i) data[i] = data[i - 1];
    data[pos] = item;
    ++size;
}

void FlightList::remove(int pos) {
    if (size == 0) throw std::logic_error("List is empty - nothing to remove");
    if (pos < 0 || pos >= size) throw std::out_of_range("Remove position out of range");
    for (int i = pos; i < size - 1; ++i) data[i] = data[i + 1];
    --size;
}

void FlightList::edit(int pos) {
    if (pos < 0 || pos >= size) throw std::out_of_range("Edit position out of range");
    std::cout << "Editing record #" << pos << "\n";
    std::cin >> data[pos];
}

void FlightList::sortByDestination() {
    for (int i = 0; i < size - 1; ++i)
        for (int j = 0; j < size - i - 1; ++j)
            if (strcmp(data[j].getDestination(), data[j + 1].getDestination()) > 0) {
                Aeroflot tmp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = tmp;
            }
}

void FlightList::printAll() const {
    if (size == 0) { std::cout << "List is empty.\n"; return; }
    for (int i = 0; i < size; ++i)
        std::cout << i << ": " << data[i] << "\n";
}

void FlightList::findByPlaneType(const char* type) const {
    bool found = false;
    for (int i = 0; i < size; ++i)
        if (strcmp(data[i].getPlaneType(), type) == 0) {
            std::cout << data[i].getDestination() << " - flight " << data[i].getFlightNumber() << "\n";
            found = true;
        }
    if (!found) std::cout << "No flights found with this plane type.\n";
}

Aeroflot& FlightList::operator[](int idx) {
    if (idx < 0 || idx >= size) throw std::out_of_range("Index out of range");
    return data[idx];
}

const Aeroflot& FlightList::operator[](int idx) const {
    if (idx < 0 || idx >= size) throw std::out_of_range("Index out of range");
    return data[idx];
}