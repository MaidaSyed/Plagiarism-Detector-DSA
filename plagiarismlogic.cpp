//plagiarismlogic.cpp
#include "plagiarismlogic.h"
#include <fstream>
#include <sstream>
#include <cctype>
#include <QFileInfo>
#include <vector>
#include <string>
#include <chrono>
#include "hashset.h"
using namespace std;
using namespace std::chrono;

//List of c++ Keywords to preserve
const unordered_set<string> cppKeywords = {
    "int", "float", "double", "char", "string", "bool", "void", "auto",
    "if", "else", "for", "while", "do", "switch", "case", "break", "continue", "return",
    "class", "struct", "public", "private", "protected", "virtual", "static", "const",
    "using", "namespace", "std", "cout", "cin", "endl", "#include", "main",
    "true", "false", "new", "delete", "this", "friend", "template", "typename"
};

bool isDigits(const string &str) {
    for (char c : str) {
        if (!isdigit(c) && c != '.') return false;
    }
    return !str.empty();
}

//Smart Tokenizer Function
string tokenizeCode(const string &code) {
    string result = "";
    string word = "";
    bool inBlockComment = false;
    bool inLineComment = false;
    bool inString = false;

    for (size_t i = 0; i < code.length(); i++) {
        char c = code[i];

        //dont count comments
        if (!inLineComment && !inBlockComment && !inString && i + 1 < code.length() && code[i] == '/' && code[i+1] == '*') {
            inBlockComment = true; i++; continue;
        }
        if (inBlockComment && i + 1 < code.length() && code[i] == '*' && code[i+1] == '/') {
            inBlockComment = false; i++; continue;
        }
        if (inBlockComment) continue;

        if (!inLineComment && !inString && (code[i] == '#' || (i + 1 < code.length() && code[i] == '/' && code[i+1] == '/'))) {
            inLineComment = true;
        }
        if (code[i] == '\n') {
            inLineComment = false;
            // Flush any existing word
            if (!word.empty()) {
                if (cppKeywords.count(word)) result += word + " ";
                else if (isDigits(word)) result += "NUM ";
                else result += "VAR ";
                word = "";
            }
            result += '\n'; // Keep newline for line-by-line check
            continue;\
        }
        if (inLineComment) continue;

        // String literal handling (e.g. "Hello World") -> Convert to "STR"
        if (c == '"' && !inBlockComment && !inLineComment) {
            if (inString) { inString = false; result += " STR "; }
            else { inString = true; } // Start string
            continue;
        }
        if (inString) continue;

        //Tokenization
        if (isalnum(c) || c == '_') {
            word += c; //build word
        } else {
            //a symbol(space, +, -, ;, ...)
            if (!word.empty()) {
                if (cppKeywords.count(word)) result += word + " "; // Keep keyword
                else if (isDigits(word)) result += "NUM ";     // Replace number
                else result += "VAR ";                         // Replace variable name
                word = "";
            }
            // Add the symbol itself if it's not a space (like brackets, semicolons)
            if (!isspace(c)) {
                result += c;
            }
        }
    }
    return result;
}

string readFileToString(const string &path) {
    ifstream file(path);
    if (!file.is_open()) return "";
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

std::string preProcessCode(std::string code) {
    std::string clean = "";

    for (size_t i = 0; i < code.length(); i++) {
        //handle newlines
        if (code[i] == '\n') {
            clean += '\n';
            continue;
        }

        // Keep non-whitespace characters and convert to lowercase
        if (!isspace(code[i])) clean += tolower(code[i]);
    }
    return clean;
}

vector<string> splitToLines(const string &text) {
    vector<string> lines;
    stringstream ss(text);  //treat line by line
    string line;

    while (getline(ss, line, '\n')) {
        size_t first = line.find_first_not_of(" \t\r"); //first non white space char of line
        size_t last = line.find_last_not_of(" \t\r"); //last non white space char
        if (first == string::npos) continue; //no normal characters
        line = line.substr(first, (last - first + 1));

        lines.push_back(line);
    }
    return lines;
}

unsigned long long computeHash(const string &s) {
    const int p = 31;
    const int HASH_TABLE_SIZE = 1e9 + 9; //very large prime number (serve as table size)
    unsigned long long hash_value = 0;
    unsigned long long p_pow = 1;

    //Hash Function
    for (char c : s) {
        hash_value = (hash_value + ((unsigned long long)(unsigned char)c * p_pow)) % HASH_TABLE_SIZE;
        p_pow = (p_pow * p) % HASH_TABLE_SIZE;
    }
    return hash_value;
}

//Brute Force (naive) Algorithm (For Baseline Timing Comparison)
bool areStringsEqual(const string &a, const string &b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); i++) {
        if (a[i] != b[i]) return false;
    }
    return true;
}
//atleast 60% match
bool naivePartialSearch(const string &text, const string &pattern) {
    if (pattern.empty() || text.empty() || pattern.size() > text.size()) return false;

    // The O(L1 * L2) search loop
    for (size_t i = 0; i <= text.size() - pattern.size(); ++i) {
        size_t j = 0;
        while (j < pattern.size() && text[i + j] == pattern[j]) {
            j++;
        }
        if (j == pattern.size()) {
            return true;
        }
    }
    return false;
}

void runNaiveCheck(const vector<string>& f1, const vector<string>& f2) {
    volatile int matches = 0;

    for (const string &s1 : f1) {
        for (const string &s2 : f2) {
            //exact Match Check O(L)
            if (s1.size() == s2.size() && areStringsEqual(s1, s2)) {
                matches++;
                break; //move to the next line in f1
            }
            // Partial Match Check (Checking all 60% segments)
            if (s1.size() >= 5 && s2.size() >= 5) {
                // Calculate the fixed length of the pattern (at least 60%)
                size_t pattern_len = s1.size() * 0.6;

                for (size_t k = 0; k <= s1.size() - pattern_len; ++k) {
                    // extract the substring: start at k, take pattern_len
                    string pattern = s1.substr(k, pattern_len);

                    if (naivePartialSearch(s2, pattern)) {
                        matches++;
                        goto next_s1_line; // Jumps out of both loops to the next line in f1
                    }
                }
            }
        }
    next_s1_line:; //for goto
    }
}

// --- KMP Algorithm
vector<int> buildLPS(const string &pat) {
    vector<int> lps(pat.size(), 0);
    int j = 0;

    for (int i = 1; i < pat.size(); ) {
        if (pat[i] == pat[j]) {
            lps[i++] = ++j;
        } else {
            if (j != 0) j = lps[j - 1];
            else lps[i++] = 0;
        }
    }
    return lps;
}

//Optimized KMP search that accepts a pre-computed LPS array.
bool kmpSearchOptimized(const string &text, const string &pattern, const vector<int>& lps) {
    if (pattern.empty() || text.empty() || pattern.size() > text.size()) return false;

    int i = 0, j = 0;
    while (i < text.size()) {
        if (text[i] == pattern[j]) {
            i++; j++;
        }

        if (j == pattern.size()) {
            return true;
        }
        else if (i < text.size() && text[i] != pattern[j]) {
            if (j != 0) j = lps[j - 1];
            else i++;
        }
    }
    return false;
}

HashSet extractUniqueWords(const std::string &codeText) {
    HashSet uniqueWords;
    std::string currentWord = "";

    for (char c : codeText) {
        if (std::isalnum(c)) {
            currentWord += c;
        } else {
            if (!currentWord.empty()) {
                if (currentWord.length() > 1) {
                    uniqueWords.insert(currentWord);
                }
            }
            currentWord = ""; // empty for the next word
        }
    }
    // Handle the last word
    if (!currentWord.empty() && currentWord.length() > 1) {
        uniqueWords.insert(currentWord);
    }
    return uniqueWords;
}

//MAIN LOGIC (Optimized Hash & KMP)
ReportData runPlagiarismCheck(const string &file1Path, const string &file2Path) {
    ReportData report;

    string raw1 = readFileToString(file1Path);
    string raw2 = readFileToString(file2Path);
    if (raw1.empty() || raw2.empty()) {
        report.message = "Error: Files are empty.";
        return report;
    }

    bool isCodeFile = false;
    if (file1Path.find(".cpp") != string::npos ||
        file1Path.find(".c") != string::npos ||
        file1Path.find(".h") != string::npos ) {
        isCodeFile = true;
    }

    string clean1, clean2;

    if (isCodeFile) {
        // Code file -> use Tokenizer(Variables -> VAR)
        clean1 = tokenizeCode(raw1);
        clean2 = tokenizeCode(raw2);
    } else {
        // Normal text file -> preprocessor (Exact word match)
        clean1 = preProcessCode(raw1);
        clean2 = preProcessCode(raw2);
    }

    vector<string> f1 = splitToLines(clean1);
    vector<string> f2 = splitToLines(clean2);
    report.totalLines = f1.size();

    //AVERAGE WORD SIMILARITY
    HashSet words1 = extractUniqueWords(raw1);
    HashSet words2 = extractUniqueWords(raw2);

    int intersection = 0; //count of shared words
    for (const std::string& word : words1.getAllElements()) {
        if (words2.find(word))
            intersection++;
    }

    // Calculate Union: |A| + |B| - |A n B|
    int unionSize = words1.size() + words2.size() - intersection;

    double avgWordSim = 0.0;
    if (unionSize > 0) {
        avgWordSim = (static_cast<double>(intersection) / unionSize) * 100.0;
    }
    report.avgWordSim = avgWordSim;

    //NAIVE TIME (For Baseline)
    auto startNaive = high_resolution_clock::now();
    runNaiveCheck(f1, f2);
    auto stopNaive = high_resolution_clock::now();
    report.timeNaive = duration_cast<microseconds>(stopNaive - startNaive).count() / 1000.0;

    //KMP + Hash Computation
    //Build a Hash Map for File 2 for O(1) exact lookups
    LineHashMap hashMap2;

    // Use const string& for iteration to reduce unnecessary copy overhead
    for (const string &l2 : f2) {
        hashMap2.insert(computeHash(l2), l2);
    }

    int exactMatches = 0, partialMatches = 0;
    struct LineResult { string line; bool isExact; bool isPartial; };
    vector<LineResult> results;

    auto startKMP = high_resolution_clock::now(); // timing starts

    for (const string &l1 : f1) {
        unsigned long long h1 = computeHash(l1);
        bool isExact = false, isPartial = false;

        // --- 1. Fast Exact Match Check (O(1) average lookup) ---
        std::string foundLine = hashMap2.find(h1); if (!foundLine.empty() && foundLine == l1) {
            isExact = true;
        }

        // --- 2. Partial Match Check (Optimized KMP) ---
        if (!isExact && l1.size() >= 5) {

            // Build the pattern and LPS array ONCE per l1 line
            std::string pattern = l1.substr(0, l1.size() * 0.6);
            vector<int> lps = buildLPS(pattern);

            for (const string &l2 : f2) {
                if (l2.size() >= 5) {
                    // Use the optimized search function
                    if (kmpSearchOptimized(l2, pattern, lps)) {
                        isPartial = true;
                        break;
                    }
                }
            }
        }

        if (isExact) exactMatches++;
        else if (isPartial) partialMatches++;

        results.push_back({l1, isExact, isPartial});
    }

    auto stopKMP = high_resolution_clock::now(); // timing ends
    report.timeKMP = duration_cast<microseconds>(stopKMP - startKMP).count() / 1000.0;

    //Build HTML
    string htmlBuilder = "";
    for (auto &res : results) {
        if (res.isExact) htmlBuilder += "<div style='background-color:#ffcccc; color:#b30000;'>[EXACT] " + res.line + "</div>";
        else if (res.isPartial) htmlBuilder += "<div style='background-color:#ffe6b3; color:#b36b00;'>[PARTIAL] " + res.line + "</div>";
        else htmlBuilder += "<div style='background-color:#C1E1C1; color:green;'>[UNIQUE] " + res.line + "</div>";
    }
    report.htmlHighlighted = htmlBuilder;

    // ---------------- Scoring ----------------
    report.exactMatches = exactMatches;
    report.partialMatches = partialMatches;
    report.different = f1.size() - exactMatches - partialMatches;

    double score = 0;
    if (!f1.empty()) score = (exactMatches * 1.0 + partialMatches * 0.5) * 100.0 / f1.size();
    report.score = score;

    report.file1Name = QFileInfo(QString::fromStdString(file1Path)).fileName().toStdString();
    report.file2Name = QFileInfo(QString::fromStdString(file2Path)).fileName().toStdString();

    if (score > 80) report.message = "High plagiarism detected!";
    else if (score > 40) report.message = "Moderate plagiarism.";
    else report.message = "Low/No plagiarism.";

    return report;
}
