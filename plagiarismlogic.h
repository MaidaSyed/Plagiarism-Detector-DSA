#ifndef PLAGIARISMLOGIC_H
#define PLAGIARISMLOGIC_H
#include <string>
using namespace std;

struct ReportData {
    string file1Name;
    string file2Name;
    string message;
    int totalLines = 0;
    int exactMatches = 0;
    int partialMatches = 0;
    int different = 0;
    double avgWordSim = 0.0;
    double score = 0.0;

    string htmlHighlighted; // Colored text for UI
    double timeKMP = 0.0;   // Time for KMP
    double timeNaive = 0.0; // Time for Naive comparison
};

ReportData runPlagiarismCheck(const string &file1Path, const string &file2Path);

#endif
