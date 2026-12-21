/*
 * =========================================================================
 *  File   : progress_compare.h
 *  Member : Mst. Lamia Akter (Intake 57 / Sec-1)
 *  Role   : Previous/First Test Comparison, % Change & Progress Summary
 * =========================================================================
 */
#ifndef PROGRESS_COMPARE_H
#define PROGRESS_COMPARE_H

#include "user_auth.h"

// Features 4.9 & 4.10: Calculate difference & relative percentage change
void printChange(string label, double prev, double curr) {
  double diff = curr - prev;
  cout << "\n  [" << label << "]" << endl;
  cout << "    Previous: " << fixed << setprecision(2) << prev
       << "% | Current: " << curr << "%" << endl;
  cout << "    Difference      : " << (diff >= 0 ? "+" : "") << diff
       << " percentage points" << endl;

  if (prev == 0) {
    if (curr == 0)
      cout << "    Relative Change : 0.00%" << endl;
    else
      cout << "    Relative Change : Undefined (previous score is 0%; division "
              "by zero avoided)"
           << endl;
  } else {
    double pct = ((curr - prev) / prev) * 100.0;
    cout << "    Relative Change : " << (pct >= 0 ? "+" : "") << pct
         << "% in application score" << endl;
  }
}

// Compare current score with immediately previous and first recorded scores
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
  cout << "\nNote: Higher score means more app questions correct; NOT medical "
          "improvement."
       << endl;
  setColor(7);
}

// Feature 4.11: Chronological Progress Summary & ASCII Bar Chart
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

  if (count == 0) {
    cout << "No test sessions found yet." << endl;
    return;
  }

  int inc = 0, dec = 0;
  cout << "Timeline: ";
  for (int i = 0; i < count; i++) {
    cout << "Test " << (i + 1) << ": " << fixed << setprecision(1) << scores[i]
         << "%";
    if (i + 1 < count)
      cout << " -> ";
    if (i > 0) {
      if (scores[i] > scores[i - 1])
        inc++;
      else if (scores[i] < scores[i - 1])
        dec++;
    }
  }
  cout << "\n\n";

  // Simple ASCII bar chart
  for (int i = 0; i < count; i++) {
    int bar = (int)(scores[i] / 5.0 + 0.5);
    cout << "  Test " << (i + 1) << " |";
    setColor(11);
    for (int b = 0; b < bar; b++)
      cout << "#";
    setColor(7);
    for (int b = bar; b < 20; b++)
      cout << " ";
    cout << "| " << fixed << setprecision(2) << scores[i] << "%" << endl;
  }

  string trend = "Varied";
  if (count < 2)
    trend = "Single Session";
  else if (inc > 0 && dec == 0)
    trend = "Increasing";
  else if (dec > 0 && inc == 0)
    trend = "Decreasing";
  else if (inc == 0 && dec == 0)
    trend = "Stable";

  cout << "\nOverall Score Trend: " << trend << endl;
  setColor(14);
  cout << "Note: Score trend is NOT evidence of medical improvement." << endl;
  setColor(7);
}

#endif
