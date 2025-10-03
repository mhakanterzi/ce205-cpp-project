/**
 * @file vehiclelogapp.cpp
 * @brief A simple program to demonstrate the usage of the vehiclelog model class.
 *
 * This program processes infix notations and calculates operations.
 */

 // Standard Libraries
#include <iostream>
#include <string>
#include <stdexcept>
#include "../../vehiclelog/header/vehiclelog.h"
  #include "../../vehiclelog/src/vehiclelog.cpp"

#ifdef _WIN32
// Windows-specific headers
#include <conio.h>
#include <windows.h>
#else
// Linux-specific headers
#include <termios.h>
#include <unistd.h>
#endif

using namespace Hakan::Vehiclelog;
using namespace std;

#ifdef _WIN32

// Windows-specific function for setting the console cursor position
int gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    return 0;
}
#else
// Linux-specific function for getting a character from the console
int _getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

// Linux-specific function for setting the console cursor position
int gotoxy(int x, int y) {
    printf("\033[%d;%dH", y, x);
}
#endif

int drawBox(int x, int y, int width, int height) {
    for (int i = 0; i < height; i++) {
        gotoxy(x, y + i);
        for (int j = 0; j < width; j++) {
            if (i == 0 || i == height - 1 || j == 0 || j == width - 1) {
                cout << "#"; // Draw box border
            }
            else {
                cout << " "; // Draw empty space inside the box
            }
        }
    }
    return 0;
}

int displayMenu(int choice) {
    system("cls"); // Clear screen
    drawBox(2,5,50,20);
    gotoxy(10, 6);
    cout << "------ Menu ------" << endl;
    for (int i = 1; i <= 5; i++) {
        gotoxy(10, 7 + i);
        cout << (choice == i ? "> " : "  ");
        switch (i) {
        case 1:
            cout << "Vehicle Details Management" << endl;
            break;
        case 2:
            cout << "Mileage Tracker" << endl;
            break;
        case 3:
            cout << "Fuel Log" << endl;
            break;
        case 4:
            cout << "Service Reminders" << endl;
            break;
        case 5:
            cout << "Exit" << endl;
            return 1;
        }
    }
}

int vehilceDetailMenu(int choice) {
    system("cls"); // Clear screen
    drawBox(2, 5, 50, 20);
    gotoxy(10, 6);
    cout << "------ User Authentication Menu ------" << endl;
    for (int i = 1; i <= 5; i++) {
        gotoxy(10, 7 + i);
        cout << (choice == i ? "> " : "  ");
        switch (i) {
        case 1:
            cout << "Add Vehicle" << endl;
            break;
        case 2:
            cout << "Update Vehicle" << endl;
            break;
        case 3:
            cout << "View Vehicle" << endl;
            break;
        case 4:
            cout << "Delete Vehicle" << endl;
            break;
        case 5:
            cout << "Exit" << endl;
            return 1;
        }
    }
    return 1;
}

int milageMenu(int choice) {
    system("cls"); // Clear screen
    drawBox(2, 5, 50, 20);
    gotoxy(10, 6);
    cout << "------ Milage Tracker ------" << endl;
    for (int i = 1; i <= 3; i++) {
        gotoxy(10, 7 + i);
        cout << (choice == i ? "> " : "  ");
        switch (i) {
        case 1:
            cout << "Log Milage" << endl;
            break;
        case 2:
            cout << "View Milage Trends" << endl;
            break;
        case 3:
            cout << "Exit" << endl;
            return 1;
        }
    }
    return 1;
}

int fuelLogMenu(int choice) {
    system("cls"); // Clear screen
    drawBox(2, 5, 50, 20);
    gotoxy(10, 6);
    cout << "------ Fuel Log ------" <<  endl;
    for (int i = 1; i <= 3; i++) {
        gotoxy(10, 7 + i);
        cout << (choice == i ? "> " : "  ");
        switch (i) {
        case 1:
            cout << "Log Fuel Purchase" << endl;
            break;
        case 2:
            cout << "View Fuel Efficiency" << endl;
            break;
        case 3:
            cout << "Exit" << endl;
            return 1;
        }
    }
    return 1;
}

int serviceRemindersMenu(int choice) {
    system("cls"); // Clear screen
    drawBox(2, 5, 50, 20);
    gotoxy(10, 6);
    cout << "------ Service Reminders ------" << endl;
    for (int i = 1; i <= 3; i++) {
        gotoxy(10, 7 + i);
        cout << (choice == i ? "> " : "  ");
        switch (i) {
        case 1:
            cout << "Schedule Remainder" << endl;
            break;
        case 2:
            cout << "View Remainder" << endl;
            break;
        case 3:
            cout << "Exit" << endl;
            return 1;
        }
    }
    return 1;
}

int serviceReminders() {
    int choice = 1;
    while (true) {
        serviceRemindersMenu(choice);

        char ch = _getch();
        if (ch == 72 && choice > 1) { // Up arrow key
            choice--;
        }
        else if (ch == 80 && choice < 3) { // Down arrow key
            choice++;
        }
        else if (ch == 13) { // Enter key
            switch (choice) {
            case 1:
                // Add functionality for user authentication
                break;
            case 2:
                // Add functionality for choice 2
                break;
            case 3:
                return 1; // Returning 1 as an example, you can modify as needed
            }
        }
    }
}

int fuelLog() {
    int choice = 1;
    while (true) {
        fuelLogMenu(choice);

        char ch = _getch();
        if (ch == 72 && choice > 1) { // Up arrow key
            choice--;
        }
        else if (ch == 80 && choice < 3) { // Down arrow key
            choice++;
        }
        else if (ch == 13) { // Enter key
            switch (choice) {
            case 1:
                // Add functionality for user authentication
                break;
            case 2:
                // Add functionality for choice 2
                break;
            case 3:
                return 1; // Returning 1 as an example, you can modify as needed
            }
        }
    }
}

int milage() {
    int choice = 1;
    while (true) {
        milageMenu(choice);

        char ch = _getch();
        if (ch == 72 && choice > 1) { // Up arrow key
            choice--;
        }
        else if (ch == 80 && choice < 3) { // Down arrow key
            choice++;
        }
        else if (ch == 13) { // Enter key
            switch (choice) {
            case 1:
                logMilage();
                break;
            case 2:
                listMilage();
                break;
            case 3:
                return 1; // Returning 1 as an example, you can modify as needed
            }
        }
    }
}

int vehilceDetail() {
    int choice = 1;
    while (true) {
        vehilceDetailMenu(choice);

        char ch = _getch();
        if (ch == 72 && choice > 1) { // Up arrow key
            choice--;
        }
        else if (ch == 80 && choice < 5) { // Down arrow key
            choice++;
        }
        else if (ch == 13) { // Enter key
            switch (choice) {
            case 1:
                addVehicle();
                break;
            case 2:
                updateVehicle();
                break;
            case 3:
                listVehicle();
                break;
            case 4:
                deleteVehicle();
                break;
            case 5:
                return 1; // Returning 1 as an example, you can modify as needed
            }
        }
    }
}

int main() {
    int choice = 1;

    while (true) {
        displayMenu(choice);

        char ch = _getch();
        if (ch == 72 && choice > 1) { // Up arrow key
            choice--;
        }
        else if (ch == 80 && choice < 5) { // Down arrow key
            choice++;
        }
        else if (ch == 13) { // Enter key
            switch (choice) {
            case 1:
                vehilceDetail();
                break;
            case 2:
                milage();
                break;
            case 3:
                fuelLog();
                break;
            case 4:
                serviceReminders();
                break;

            case 5:
                return 0;
            }
        }
    }
}
