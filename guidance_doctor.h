/*
 * =========================================================================
 *  File   : guidance_doctor.h
 *  Member : Ankur Kundu (Intake 57 / Sec-1)
 *  Role   : Everyday Guidance Module, Doctor Portal & Patient Advice
 * =========================================================================
 */
#ifndef GUIDANCE_DOCTOR_H
#define GUIDANCE_DOCTOR_H

#include "user_auth.h"

// Feature 4.7: Everyday Guidance & Doctor's Advice Viewer
void showGuidance(string id, string pattern) {
  showTitle("EVERYDAY GUIDANCE & DOCTOR ADVICE");
  cout << "1. Charts & Study : Use labels, patterns, or symbols along with "
          "color."
       << endl;
  cout << "2. Traffic Signals: Follow signal position (top/middle/bottom) & "
          "road rules."
       << endl;
  cout << "3. Devices        : Enable Color Filters in Windows/Phone "
          "Accessibility settings."
       << endl;
  setColor(14);
  if (pattern == "Red-Green")
    cout << "Tip (Red-Green)  : Rely on icons/text alongside red/green lights."
         << endl;
  if (pattern == "Blue-Yellow")
    cout << "Tip (Blue-Yellow): Use high-contrast or dark-mode themes." << endl;
  setColor(11);
  cout << "\n--- Doctor's Advice for ID: " << id << " ---" << endl;
  setColor(7);

  ifstream in("advice.txt");
  string fid, advLine;
  bool found = false;
  while (in >> fid) {
    getline(in, advLine);
    if (fid == id) {
      setColor(10);
      cout << "  Dr. Advice:" << advLine << endl;
      setColor(7);
      found = true;
    }
  }
  in.close();
  if (!found)
    cout << "  No doctor advice added yet for your ID." << endl;
}

// Doctor Portal: View All Patient Reports & Give Advice by ID
void doctorPortal() {
  showTitle("DOCTOR LOGIN (ID: doctor | Pass: admin123)");
  string did, dpass;
  cout << "Doctor ID : ";
  cin >> did;
  cout << "Password  : ";
  cin >> dpass;

  if (did != "doctor" || dpass != "admin123") {
    setColor(12);
    cout << "Access Denied!" << endl;
    setColor(7);
    return;
  }

  while (true) {
    showTitle("DOCTOR PORTAL");
    cout << "  1. View All Patient Reports" << endl;
    cout << "  2. Give Advice to a Patient (by ID)" << endl;
    cout << "  3. Logout" << endl;

    int ch = getChoice("Select (1-3): ", 1, 3);
    if (ch == 1) {
      ifstream in("history.txt");
      string fid, fname, fdate, fcat, fpat;
      int fcorr, count = 0;
      double fscore;
      while (in >> fid >> fname >> fdate >> fcorr >> fscore >> fcat >> fpat) {
        count++;
        cout << "ID: " << fid << " | " << fname << " | " << fdate << " | "
             << fixed << setprecision(2) << fscore << "% | " << fcat << " | "
             << fpat << endl;
      }
      in.close();
      if (count == 0)
        cout << "No patient reports yet." << endl;
    } else if (ch == 2) {
      string pid, adv;
      cout << "Enter Patient ID      : ";
      cin >> pid;
      cin.ignore(1000, '\n');
      cout << "Enter Doctor's Advice : ";
      getline(cin, adv);
      ofstream out("advice.txt", ios::app);
      out << pid << " " << adv << endl;
      out.close();
      setColor(10);
      cout << "Advice saved for ID: " << pid << endl;
      setColor(7);
    } else
      break;
  }
}

#endif
