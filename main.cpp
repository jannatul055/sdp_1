/*
 * Color Blindness Screening & Assistance System (SDP-1, BUBT)
 * Submitted To: ASM Shafi | Team (57/Sec-1): Reya, Lamia, Siam, Ankur, Liza
 * Note: Educational screening tool only (NOT a medical diagnosis).
 */
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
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
    setColor(7);  // Default white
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
            cout << "Invalid option. Please enter a number from " << low << " to " << high << "." << endl;
            setColor(7);
        } else {
            return x;
        }
    }
}

// --- Simple Console Graphics for Visual Test (Feature 4.2) ---
void drawPlate(string row1, string row2, string row3, string row4, string row5, int fg, int bg) {
    string rows[5] = {row1, row2, row3, row4, row5};
    cout << "    +-----------------------+" << endl;
    for (int r = 0; r < 5; r++) {
        cout << "    | ";
        for (int c = 0; c < 11; c++) {
            if (rows[r][c] == '#') { setColor(fg); cout << "O "; }
            else                   { setColor(bg); cout << ". "; }
        }
        setColor(7);
        cout << "|" << endl;
    }
    cout << "    +-----------------------+" << endl;
}

void drawFourBlocks(int c1, int c2, int c3, int c4) {
    int col[4] = {c1, c2, c3, c4};
    cout << "     [1]       [2]       [3]       [4]" << endl;
    for (int r = 0; r < 2; r++) {
        cout << "    ";
        for (int i = 0; i < 4; i++) {
            setColor(col[i]); cout << "#######";
            setColor(7);      cout << "   ";
        }
        cout << endl;
    }
}

// --- Feature 4.1: Patient Registration & Login ---
void registerPatient() {
    showTitle("PATIENT REGISTRATION");
    string id, pass, name;
    cout << "Enter ID (no spaces)        : "; cin >> id;

    // Check if ID already exists
    ifstream in("users.txt");
    string fid, fpass, fname;
    int fage;
    while (in >> fid >> fpass >> fname >> fage) {
        if (fid == id) {
            in.close();
            setColor(12); cout << "ID already exists! Please login." << endl; setColor(7);
            return;
        }
    }
    in.close();

    cout << "Create Password (no spaces) : "; cin >> pass;
    cout << "Enter Name (one word)       : "; cin >> name;
    int age = getChoice("Enter Age (5-120)           : ", 5, 120);

    ofstream out("users.txt", ios::app);
    out << id << " " << pass << " " << name << " " << age << endl;
    out.close();

    setColor(10); // Green
    cout << "Registration successful! Now login with ID: " << id << endl;
    setColor(7);
}

bool loginPatient(string &id, string &name, int &age) {
    showTitle("PATIENT LOGIN");
    string inId, inPass;
    cout << "Enter ID       : "; cin >> inId;
    cout << "Enter Password : "; cin >> inPass;

    ifstream in("users.txt");
    string fid, fpass, fname;
    int fage;
    while (in >> fid >> fpass >> fname >> fage) {
        if (fid == inId && fpass == inPass) {
            id = fid; name = fname; age = fage;
            in.close();
            setColor(10); cout << "Welcome, " << name << " (ID: " << id << ")!" << endl; setColor(7);
            return true;
        }
    }
    in.close();
    setColor(12); cout << "Invalid ID or Password!" << endl; setColor(7);
    return false;
}

// --- Features 4.9 & 4.10: Previous & First Test Comparison (% Change) ---
void printChange(string label, double prev, double curr) {
    double diff = curr - prev;
    cout << "\n  [" << label << "]" << endl;
    cout << "    Previous: " << fixed << setprecision(2) << prev << "% | Current: " << curr << "%" << endl;
    cout << "    Difference      : " << (diff >= 0 ? "+" : "") << diff << " percentage points" << endl;

    if (prev == 0) {
        if (curr == 0) cout << "    Relative Change : 0.00%" << endl;
        else cout << "    Relative Change : Undefined (previous score is 0%; division by zero avoided)" << endl;
    } else {
        double pct = ((curr - prev) / prev) * 100.0;
        cout << "    Relative Change : " << (pct >= 0 ? "+" : "") << pct << "% in application score" << endl;
    }
}

void compareScores(string id) {
    showTitle("PREVIOUS-TEST & FIRST-TEST COMPARISON");
    double scores[100];
    int count = 0;

    ifstream in("history.txt");
    string fid, fname, fdate, fcat, fpat;
    int fcorr;
    double fscore;
    while (in >> fid >> fname >> fdate >> fcorr >> fscore >> fcat >> fpat) {
        if (fid == id && count < 100) {
            scores[count] = fscore;
            count++;
        }
    }
    in.close();

    if (count < 2) {
        cout << "Take at least 2 tests to compare scores." << endl;
        return;
    }

    printChange("Current vs Previous Test", scores[count - 2], scores[count - 1]);
    if (count > 2) {
        printChange("Current vs First Test", scores[0], scores[count - 1]);
    }
    setColor(14); // Yellow
    cout << "\nNote: Higher score means more app questions correct; NOT medical improvement." << endl;
    setColor(7);
}

// --- Feature 4.8: View Result History ---
void showHistory(string id) {
    showTitle("MY SAVED RESULT HISTORY");
    ifstream in("history.txt");
    string fid, fname, fdate, fcat, fpat;
    int fcorr, num = 0;
    double fscore;

    while (in >> fid >> fname >> fdate >> fcorr >> fscore >> fcat >> fpat) {
        if (fid == id) {
            num++;
            cout << "Test " << num << " | Date: " << fdate << " | "
                 << fixed << setprecision(2) << fscore << "% | " << fcat << endl;
        }
    }
    in.close();
    if (num == 0) cout << "No test records found yet." << endl;
}

// --- Feature 4.11: Chronological Progress Summary ---
void showProgress(string id) {
    showTitle("CHRONOLOGICAL PROGRESS SUMMARY");
    double scores[100];
    int count = 0;

    ifstream in("history.txt");
    string fid, fname, fdate, fcat, fpat;
    int fcorr;
    double fscore;
    while (in >> fid >> fname >> fdate >> fcorr >> fscore >> fcat >> fpat) {
        if (fid == id && count < 100) {
            scores[count] = fscore;
            count++;
        }
    }
    in.close();

    if (count == 0) { cout << "No test sessions found yet." << endl; return; }

    int inc = 0, dec = 0;
    cout << "Timeline: ";
    for (int i = 0; i < count; i++) {
        cout << "Test " << (i + 1) << ": " << fixed << setprecision(1) << scores[i] << "%";
        if (i + 1 < count) cout << " -> ";
        if (i > 0) {
            if (scores[i] > scores[i - 1]) inc++;
            else if (scores[i] < scores[i - 1]) dec++;
        }
    }
    cout << "\n\n";

    // Simple ASCII bar chart
    for (int i = 0; i < count; i++) {
        int bar = (int)(scores[i] / 5.0 + 0.5);
        cout << "  Test " << (i + 1) << " |";
        setColor(11);
        for (int b = 0; b < bar; b++) cout << "#";
        setColor(7);
        for (int b = bar; b < 20; b++) cout << " ";
        cout << "| " << fixed << setprecision(2) << scores[i] << "%" << endl;
    }

    string trend = "Varied";
    if (count < 2)                trend = "Single Session";
    else if (inc > 0 && dec == 0) trend = "Increasing";
    else if (dec > 0 && inc == 0) trend = "Decreasing";
    else if (inc == 0 && dec == 0) trend = "Stable";

    cout << "\nOverall Score Trend: " << trend << endl;
    setColor(14);
    cout << "Note: Score trend is NOT evidence of medical improvement." << endl;
    setColor(7);
}

// --- Feature 4.7: Everyday Guidance & Doctor's Advice ---
void showGuidance(string id, string pattern) {
    showTitle("EVERYDAY GUIDANCE & DOCTOR ADVICE");
    cout << "1. Charts & Study : Use labels, patterns, or symbols along with color." << endl;
    cout << "2. Traffic Signals: Follow signal position (top/middle/bottom) & road rules." << endl;
    cout << "3. Devices        : Enable Color Filters in Windows/Phone Accessibility settings." << endl;
    setColor(14);
    if (pattern == "Red-Green")   cout << "Tip (Red-Green)  : Rely on icons/text alongside red/green lights." << endl;
    if (pattern == "Blue-Yellow") cout << "Tip (Blue-Yellow): Use high-contrast or dark-mode themes." << endl;
    setColor(11);
    cout << "\n--- Doctor's Advice for ID: " << id << " ---" << endl;
    setColor(7);

    ifstream in("advice.txt");
    string fid, advLine;
    bool found = false;
    while (in >> fid) {
        getline(in, advLine);
        if (fid == id) {
            setColor(10); cout << "  Dr. Advice:" << advLine << endl; setColor(7);
            found = true;
        }
    }
    in.close();
    if (!found) cout << "  No doctor advice added yet for your ID." << endl;
}

// --- Features 4.2 - 4.8: 6-Question Visual Screening Test ---
void startTest(string id, string name, int age) {
    showTitle("COLOR BLINDNESS SCREENING TEST (6 QUESTIONS)");
    string date;
    cout << "Enter Today's Date (e.g. 2026-10-06): ";
    cin >> date;

    int rg = 0, by = 0, gen = 0;

    // Q1: Red-Green Plate (74)
    setColor(11); cout << "\nQ1/6 [Red-Green Plate]" << endl; setColor(7);
    drawPlate(".####.#..#.", "....#.#..#.", "...#..####.", "..#......#.", "..#......#.", 12, 10);
    cout << "Which number do you see?  1. 74   2. 21   3. 71   4. None" << endl;
    if (getChoice("Choice (1-4): ", 1, 4) == 1) rg++;

    // Q2: Red-Green Odd-One-Out
    setColor(11); cout << "\nQ2/6 [Red-Green Odd-One-Out]" << endl; setColor(7);
    drawFourBlocks(12, 12, 10, 12);
    cout << "Which block (1-4) is DIFFERENT?" << endl;
    if (getChoice("Choice (1-4): ", 1, 4) == 3) rg++;

    // Q3: Blue-Yellow Plate (8)
    setColor(11); cout << "\nQ3/6 [Blue-Yellow Plate]" << endl; setColor(7);
    drawPlate("..#######..", "..#.....#..", "..#######..", "..#.....#..", "..#######..", 9, 14);
    cout << "Which digit do you see?  1. 3   2. 6   3. 8   4. None" << endl;
    if (getChoice("Choice (1-4): ", 1, 4) == 3) by++;

    // Q4: Blue-Yellow Color Matching
    setColor(11); cout << "\nQ4/6 [Blue-Yellow Color Match]" << endl; setColor(7);
    cout << "    Sample Block: "; setColor(9); cout << "##############" << endl; setColor(7);
    cout << "Which color matches?  1. Yellow   2. Green   3. Blue   4. Red" << endl;
    if (getChoice("Choice (1-4): ", 1, 4) == 3) by++;

    // Q5: Control Plate (12)
    setColor(11); cout << "\nQ5/6 [Control Plate]" << endl; setColor(7);
    drawPlate(".##..#####.", "..#......#.", "..#..#####.", "..#..#.....", ".###.#####.", 15, 9);
    cout << "Which number do you see?  1. 12   2. 17   3. 42   4. None" << endl;
    if (getChoice("Choice (1-4): ", 1, 4) == 1) gen++;

    // Q6: General Odd-One-Out
    setColor(11); cout << "\nQ6/6 [General Odd-One-Out]" << endl; setColor(7);
    drawFourBlocks(15, 13, 15, 15);
    cout << "Which block (1-4) is DIFFERENT?" << endl;
    if (getChoice("Choice (1-4): ", 1, 4) == 2) gen++;

    // Automatic Scoring (4.4), Pattern (4.5), Category (4.6)
    int correct = rg + by + gen;
    double score = (correct * 100.0) / 6.0;

    string pat = "Normal";
    if (gen < 2)               pat = "Control-Issue";
    else if (rg < 2 && by < 2) pat = "Mixed";
    else if (rg < 2)           pat = "Red-Green";
    else if (by < 2)           pat = "Blue-Yellow";

    string cat = "Notable_Difficulty";
    if (score >= 85.0)      cat = "Typical_Response";
    else if (score >= 65.0) cat = "Possible_Difficulty";

    // Save result to history.txt (4.8)
    ofstream out("history.txt", ios::app);
    out << id << " " << name << " " << date << " " << correct << " "
        << fixed << setprecision(2) << score << " " << cat << " " << pat << endl;
    out.close();

    showTitle("SCREENING RESULT REPORT");
    cout << "Patient  : " << name << " (ID: " << id << ", Age: " << age << ")" << endl;
    cout << "Score    : " << correct << "/6 = " << fixed << setprecision(2) << score << "%" << endl;
    cout << "Groups   : Red-Green " << rg << "/2 | Blue-Yellow " << by << "/2 | General " << gen << "/2" << endl;
    cout << "Pattern  : " << pat << " | Category: " << cat << endl;
    setColor(14);
    cout << "DISCLAIMER: Educational screening tool only; NOT a medical diagnosis." << endl;
    setColor(7);

    compareScores(id);
    if (getChoice("\nView Guidance & Doctor Advice? (1=Yes, 2=No): ", 1, 2) == 1) {
        showGuidance(id, pat);
    }
}

// --- Patient Portal ---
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
        if (ch == 1)      startTest(id, name, age);
        else if (ch == 2) showHistory(id);
        else if (ch == 3) compareScores(id);
        else if (ch == 4) showProgress(id);
        else if (ch == 5) showGuidance(id, "Normal");
        else break;
    }
}

// --- Doctor Portal (View Reports & Give Advice) ---
void doctorPortal() {
    showTitle("DOCTOR LOGIN (ID: doctor | Pass: admin123)");
    string did, dpass;
    cout << "Doctor ID : "; cin >> did;
    cout << "Password  : "; cin >> dpass;

    if (did != "doctor" || dpass != "admin123") {
        setColor(12); cout << "Access Denied!" << endl; setColor(7);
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
                     << fixed << setprecision(2) << fscore << "% | " << fcat << " | " << fpat << endl;
            }
            in.close();
            if (count == 0) cout << "No patient reports yet." << endl;
        } else if (ch == 2) {
            string pid, adv;
            cout << "Enter Patient ID      : "; cin >> pid;
            cin.ignore(1000, '\n');
            cout << "Enter Doctor's Advice : "; getline(cin, adv);
            ofstream out("advice.txt", ios::app);
            out << pid << " " << adv << endl;
            out.close();
            setColor(10); cout << "Advice saved for ID: " << pid << endl; setColor(7);
        } else break;
    }
}

// --- Main Menu ---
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
            cout << "MEDICAL LIMITATION: Academic tool only; NOT a replacement for an eye doctor." << endl;
            setColor(7);
        } else {
            setColor(10); cout << "Thank you! Goodbye!" << endl; setColor(7);
            break;
        }
    }
    return 0;
}
