/**
 * =========================================================================
 * PROJECT TITLE : Color Vision & Eye Screening System 
 * MODULE        : Main Menu & Welcome Portal (First Phase)
 * LANGUAGE      : C++
 * =========================================================================
 */

#include <iostream>
#include <string>

using namespace std;

void showWelcomeBanner() {
    cout << "\n";
    cout << "=================================================================\n";
    cout << "       COLOR VISION & OPHTHALMIC SCREENING SYSTEM         \n";
    cout << "=================================================================\n";
    cout << "   Welcome to the Automated Clinical Vision Assessment Portal!   \n";
    cout << "-----------------------------------------------------------------\n";
}

void showAboutInfo() {
    cout << "\n-------------------- ABOUT THIS SYSTEM --------------------\n";
    cout << "This software is designed to screen and diagnose various\n";
    cout << "types of Color Vision Deficiencies (CVD), including:\n";
    cout << "  1. Protanopia (Red Blindness)\n";
    cout << "  2. Deuteranopia (Green Blindness)\n";
    cout << "  3. Tritanopia (Blue-Yellow Blindness)\n";
    cout << "It also evaluates career suitability (Aviation, Railway, etc.)\n";
    cout << "-----------------------------------------------------------\n";
}

int main() {
    int choice;

    while (true) {
        showWelcomeBanner();
        cout << " [1] Patient Registration (New Account)\n";
        cout << " [2] Patient Login & Take Vision Test\n";
        cout << " [3] Doctor / Clinical Examiner Portal\n";
        cout << " [4] About Color Vision Deficiency (Information)\n";
        cout << " [5] Exit System\n";
        cout << "-----------------------------------------------------------------\n";
        cout << "Enter your choice (1-5): ";


        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "\n[!] Invalid input! Please enter a number between 1 and 5.\n";
            continue;
        }

    
        if (choice == 1) {
            cout << "\n>>> [Patient Registration Module Selected]\n";
            cout << "(Registration form will open here...)\n";
        } 
        else if (choice == 2) {
            cout << "\n>>> [Patient Login & Vision Test Module Selected]\n";
            cout << "(Login and eye testing will start here...)\n";
        } 
        else if (choice == 3) {
            cout << "\n>>> [Doctor / Examiner Portal Selected]\n";
            cout << "(Doctor dashboard and medical logs will appear here...)\n";
        } 
        else if (choice == 4) {
            showAboutInfo();
        } 
        else if (choice == 5) {
            cout << "\n=================================================================\n";
            cout << "  Thank you for using the system. Best of luck for your SDP-1!   \n";
            cout << "=================================================================\n";
            break;
        } 
        else {
            cout << "\n[!] Please select a valid option between 1 and 5.\n";
        }
    }

    return 0;
}
