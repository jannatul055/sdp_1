/*
 * =========================================================================
 *  File   : screening_test.h
 *  Member : Abu Sufian Siam (Intake 57 / Sec-1)
 *  Role   : Visual Graphics, 6 Screening Questions, Scoring & Pattern Analysis
 * =========================================================================
 */
#ifndef SCREENING_TEST_H
#define SCREENING_TEST_H

#include "guidance_doctor.h"
#include "progress_compare.h"
#include "user_auth.h"

// Simple Console Graphics: Colored Dot-Matrix Plate (Feature 4.2)
void drawPlate(string row1, string row2, string row3, string row4, string row5,
               int fg, int bg) {
  string rows[5] = {row1, row2, row3, row4, row5};
  cout << "    +-----------------------+" << endl;
  for (int r = 0; r < 5; r++) {
    cout << "    | ";
    for (int c = 0; c < 11; c++) {
      if (rows[r][c] == '#') {
        setColor(fg);
        cout << "O ";
      } else {
        setColor(bg);
        cout << ". ";
      }
    }
    setColor(7);
    cout << "|" << endl;
  }
  cout << "    +-----------------------+" << endl;
}

// Simple Console Graphics: 4 Colored Blocks for Odd-One-Out
void drawFourBlocks(int c1, int c2, int c3, int c4) {
  int col[4] = {c1, c2, c3, c4};
  cout << "     [1]       [2]       [3]       [4]" << endl;
  for (int r = 0; r < 2; r++) {
    cout << "    ";
    for (int i = 0; i < 4; i++) {
      setColor(col[i]);
      cout << "#######";
      setColor(7);
      cout << "   ";
    }
    cout << endl;
  }
}

// Features 4.2 - 4.8: 6-Question Visual Screening Test, Scoring & Pattern
// Analysis
void startTest(string id, string name, int age) {
  showTitle("COLOR BLINDNESS SCREENING TEST (6 QUESTIONS)");
  string date;
  cout << "Enter Today's Date (e.g. 2026-10-06): ";
  cin >> date;

  int rg = 0, by = 0, gen = 0;

  // Q1: Red-Green Plate (74)
  setColor(11);
  cout << "\nQ1/6 [Red-Green Plate]" << endl;
  setColor(7);
  drawPlate(".####.#..#.", "....#.#..#.", "...#..####.", "..#......#.",
            "..#......#.", 12, 10);
  cout << "Which number do you see?  1. 74   2. 21   3. 71   4. None" << endl;
  if (getChoice("Choice (1-4): ", 1, 4) == 1)
    rg++;

  // Q2: Red-Green Odd-One-Out
  setColor(11);
  cout << "\nQ2/6 [Red-Green Odd-One-Out]" << endl;
  setColor(7);
  drawFourBlocks(12, 12, 10, 12);
  cout << "Which block (1-4) is DIFFERENT?" << endl;
  if (getChoice("Choice (1-4): ", 1, 4) == 3)
    rg++;

  // Q3: Blue-Yellow Plate (8)
  setColor(11);
  cout << "\nQ3/6 [Blue-Yellow Plate]" << endl;
  setColor(7);
  drawPlate("..#######..", "..#.....#..", "..#######..", "..#.....#..",
            "..#######..", 9, 14);
  cout << "Which digit do you see?  1. 3   2. 6   3. 8   4. None" << endl;
  if (getChoice("Choice (1-4): ", 1, 4) == 3)
    by++;

  // Q4: Blue-Yellow Color Matching
  setColor(11);
  cout << "\nQ4/6 [Blue-Yellow Color Match]" << endl;
  setColor(7);
  cout << "    Sample Block: ";
  setColor(9);
  cout << "##############" << endl;
  setColor(7);
  cout << "Which color matches?  1. Yellow   2. Green   3. Blue   4. Red"
       << endl;
  if (getChoice("Choice (1-4): ", 1, 4) == 3)
    by++;

  // Q5: Control Plate (12)
  setColor(11);
  cout << "\nQ5/6 [Control Plate]" << endl;
  setColor(7);
  drawPlate(".##..#####.", "..#......#.", "..#..#####.", "..#..#.....",
            ".###.#####.", 15, 9);
  cout << "Which number do you see?  1. 12   2. 17   3. 42   4. None" << endl;
  if (getChoice("Choice (1-4): ", 1, 4) == 1)
    gen++;

  // Q6: General Odd-One-Out
  setColor(11);
  cout << "\nQ6/6 [General Odd-One-Out]" << endl;
  setColor(7);
  drawFourBlocks(15, 13, 15, 15);
  cout << "Which block (1-4) is DIFFERENT?" << endl;
  if (getChoice("Choice (1-4): ", 1, 4) == 2)
    gen++;

  // Automatic Scoring (4.4), Pattern (4.5), Category (4.6)
  int correct = rg + by + gen;
  double score = (correct * 100.0) / 6.0;

  string pat = "Normal";
  if (gen < 2)
    pat = "Control-Issue";
  else if (rg < 2 && by < 2)
    pat = "Mixed";
  else if (rg < 2)
    pat = "Red-Green";
  else if (by < 2)
    pat = "Blue-Yellow";

  string cat = "Notable_Difficulty";
  if (score >= 85.0)
    cat = "Typical_Response";
  else if (score >= 65.0)
    cat = "Possible_Difficulty";

  // Save result to history.txt (4.8)
  ofstream out("history.txt", ios::app);
  out << id << " " << name << " " << date << " " << correct << " " << fixed
      << setprecision(2) << score << " " << cat << " " << pat << endl;
  out.close();

  showTitle("SCREENING RESULT REPORT");
  cout << "Patient  : " << name << " (ID: " << id << ", Age: " << age << ")"
       << endl;
  cout << "Score    : " << correct << "/6 = " << fixed << setprecision(2)
       << score << "%" << endl;
  cout << "Groups   : Red-Green " << rg << "/2 | Blue-Yellow " << by
       << "/2 | General " << gen << "/2" << endl;
  cout << "Pattern  : " << pat << " | Category: " << cat << endl;
  setColor(14);
  cout
      << "DISCLAIMER: Educational screening tool only; NOT a medical diagnosis."
      << endl;
  setColor(7);

  compareScores(id);
  if (getChoice("\nView Guidance & Doctor Advice? (1=Yes, 2=No): ", 1, 2) ==
      1) {
    showGuidance(id, pat);
  }
}

#endif
