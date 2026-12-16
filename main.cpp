#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <limits>
#include <stdexcept>
#include "FlightList.h"
#include "FileProcessor.h"

void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    FlightList list;
    int choice = 0;

    while (true) {
        std::cout << "\n=== MENU ===\n"
            << "1. Add flight\n"
            << "2. Remove flight\n"
            << "3. Edit flight\n"
            << "4. Show all flights\n"
            << "5. Sort by destination\n"
            << "6. Find by plane type\n"
            << "7. Process file (3 sentences in reverse order)\n"
            << "0. Exit\n"
            << "Choice: ";
        std::cin >> choice;
        if (std::cin.fail()) { clearInput(); std::cout << "Invalid input\n"; continue; }

        try {
            if (choice == 1) {
                Aeroflot a;
                std::cin >> a;
                int pos;
                std::cout << "Insert position (0.." << list.getSize() << "): ";
                std::cin >> pos;
                list.add(a, pos);
            }
            else if (choice == 2) {
                int pos;
                std::cout << "Position to remove: ";
                std::cin >> pos;
                list.remove(pos);
            }
            else if (choice == 3) {
                int pos;
                std::cout << "Position to edit: ";
                std::cin >> pos;
                list.edit(pos);
            }
            else if (choice == 4) {
                list.printAll();
            }
            else if (choice == 5) {
                list.sortByDestination();
                std::cout << "Sorted.\n";
            }
            else if (choice == 6) {
                char type[256];
                std::cout << "Enter plane type: ";
                std::cin >> type;
                list.findByPlaneType(type);
            }
            else if (choice == 7) {
                std::string fn;
                std::cout << "File name: ";
                std::cin >> fn;
                processFileReverseThreeSentences(fn);
            }
            else if (choice == 0) {
                break;
            }
            else {
                std::cout << "No such option.\n";
            }
        }
        catch (const std::exception& e) {
            std::cout << "ERROR: " << e.what() << "\n";
            clearInput();
        }
    }
    return 0;
}