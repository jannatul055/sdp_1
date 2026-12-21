/*
 * =========================================================================
 *  File   : user_auth.h
 *  Member : Tanzila Akhtar Liza (Intake 57 / Sec-1)
 *  Role   : UI Formatting, Input Validation, User Registration, Login & History
 * =========================================================================
 */
#ifndef USER_AUTH_H
#define USER_AUTH_H

#include <fstream>
#include <iomanip>
#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

// Simple color function for Windows console graphics
void setColor(int c) {
  SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

// Simple title banner
void showTitle(string title) {
  cout << endl;
  setColor(11); // Cyan
  cout << "======================================================" << endl;
  cout << "  " << title << endl;
  cout << "======================================================" << endl;
  setColor(7); // Default white
}

// Feature 4.3: Simple & safe number input validation
int getChoice(string msg, int low, int high) {
  int x;
  while (true) {
    cout << msg;
    cin >> x;
    if (cin.fail() || x < low || x > high) {
      cin.clear();
      cin.ignore(1000, '\n');
      setColor(12); // Red
      cout << "Invalid option. Please enter a number from " << low << " to "
           << high << "." << endl;
      setColor(7);
    } else {
      return x;
    }
  }
}

// Feature 4.1: Patient Registration
void registerPatient() {
  showTitle("PATIENT REGISTRATION");
  string id, pass, name;
  cout << "Enter ID (no spaces)        : ";
  cin >> id;

  // Check if ID already exists
  ifstream in("users.txt");
  string fid, fpass, fname;
  int fage;
  while (in >> fid >> fpass >> fname >> fage) {
    if (fid == id) {
      in.close();
      setColor(12);
      cout << "ID already exists! Please login." << endl;
      setColor(7);
      return;
    }
  }
  in.close();

  cout << "Create Password (no spaces) : ";
  cin >> pass;
  cout << "Enter Name (one word)       : ";
  cin >> name;
  int age = getChoice("Enter Age (5-120)           : ", 5, 120);

  ofstream out("users.txt", ios::app);
  out << id << " " << pass << " " << name << " " << age << endl;
  out.close();

  setColor(10); // Green
  cout << "Registration successful! Now login with ID: " << id << endl;
  setColor(7);
}

// Patient Login
bool loginPatient(string &id, string &name, int &age) {
  showTitle("PATIENT LOGIN");
  string inId, inPass;
  cout << "Enter ID       : ";
  cin >> inId;
  cout << "Enter Password : ";
  cin >> inPass;

  ifstream in("users.txt");
  string fid, fpass, fname;
  int fage;
  while (in >> fid >> fpass >> fname >> fage) {
    if (fid == inId && fpass == inPass) {
      id = fid;
      name = fname;
      age = fage;
      in.close();
      setColor(10);
      cout << "Welcome, " << name << " (ID: " << id << ")!" << endl;
      setColor(7);
      return true;
    }
  }
  in.close();
  setColor(12);
  cout << "Invalid ID or Password!" << endl;
  setColor(7);
  return false;
}

// Feature 4.8: View Result History
void showHistory(string id) {
  showTitle("MY SAVED RESULT HISTORY");
  ifstream in("history.txt");
  string fid, fname, fdate, fcat, fpat;
  int fcorr, num = 0;
  double fscore;

  while (in >> fid >> fname >> fdate >> fcorr >> fscore >> fcat >> fpat) {
    if (fid == id) {
      num++;
      cout << "Test " << num << " | Date: " << fdate << " | " << fixed
           << setprecision(2) << fscore << "% | " << fcat << endl;
    }
  }
  in.close();
  if (num == 0)
    cout << "No test records found yet." << endl;
}

#endif
