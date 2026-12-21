/*
 * =========================================================================
 *  File   : main.cpp
 *  Member : Jannatul Ferdous Reya (Team Leader | Intake 57 / Sec-1)
 *  Role   : Main Menu, Patient Portal, System Integration & About/Exit
 *  Course : Software Development-1 (Dept. of CSE, BUBT)
 *  Submitted To: ASM Shafi
 *  Note   : Educational screening tool only (NOT a medical diagnosis).
 * =========================================================================
 */

#include "guidance_doctor.h"  // Member 5: Ankur Kundu
#include "progress_compare.h" // Member 4: Mst. Lamia Akter
#include "screening_test.h"   // Member 3: Abu Sufian Siam
#include "user_auth.h"        // Member 2: Tanzila Akhtar Liza

// Patient Portal Menu
void patientMenu(string id, string name, int age) {
  while (true) {
    showTitle("PATIENT PORTAL - " + name + " (ID: " + id + ")");
    cout << "  1. Start Screening Test (6 Visual Questions)" << endl;
    cout << "  2. View My Result History" << endl;
    cout << "  3. Compare Previous & First Test (% Change)" << endl;
    cout << "  4. View Progress Summary" << endl;
    cout << "  5. Everyday Guidance & Doctor's Advice" << endl;
    cout << "  6. Logout" << endl;

    int ch = getChoice("Select (1-6): ", 1, 6);
    if (ch == 1)
      startTest(id, name, age);
    else if (ch == 2)
      showHistory(id);
    else if (ch == 3)
      compareScores(id);
    else if (ch == 4)
      showProgress(id);
    else if (ch == 5)
      showGuidance(id, "Normal");
    else
      break;
  }
}

// Main Menu (Entry Point)
int main() {
  while (true) {
    showTitle("COLOR BLINDNESS SCREENING & ASSISTANCE SYSTEM");
    cout << "  1. Patient Registration" << endl;
    cout << "  2. Patient Login" << endl;
    cout << "  3. Doctor Login (Reports & Advice)" << endl;
    cout << "  4. About System & Limitations" << endl;
    cout << "  5. Exit Safely" << endl;

    int ch = getChoice("Select (1-5): ", 1, 5);
    if (ch == 1) {
      registerPatient();
    } else if (ch == 2) {
      string id, name;
      int age = 0;
      if (loginPatient(id, name, age)) {
        patientMenu(id, name, age);
      }
    } else if (ch == 3) {
      doctorPortal();
    } else if (ch == 4) {
      showTitle("ABOUT SYSTEM & LIMITATIONS");
      cout << "BUBT - Software Development-1 | Instructor: ASM Shafi" << endl;
      cout << "Team (57/1): Reya, Lamia, Siam, Ankur, Liza" << endl;
      setColor(14);
      cout << "MEDICAL LIMITATION: Academic tool only; NOT a replacement for "
              "an eye doctor."
           << endl;
      setColor(7);
    } else {
      setColor(10);
      cout << "Thank you! Goodbye!" << endl;
      setColor(7);
      break;
    }
  }
  return 0;
}
