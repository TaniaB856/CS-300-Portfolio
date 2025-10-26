/*
 * ProjectTwo.cpp
 *
 *  Created on: Oct 25, 2025
 *  Author: Tania Boursiquot
 *
 *  Academic advising tool for CS300 Project Two.
 *  Loads course data from a file, prints course list,
 *  and prints info (title + prerequisites) for a single course.
 */

#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <sstream>
#include <fstream>
#include <cctype>

using namespace std;

// =======================
// Struct to hold 1 course
// =======================
struct Course {
    string courseNumber;            // e.g. "CSCI200"
    string courseTitle;             // e.g. "Data Structures"
    vector<string> prerequisites;   // e.g. ["CSCI101", "MATH201"]
};

// =======================
// Global data store
// =======================
//
// We'll load all courses into this map after reading the file.
// Key: course number (e.g. "CSCI200")
// Value: Course info
unordered_map<string, Course> courseTable;


// =======================
// Function declarations
// =======================

// Loads courses from a CSV file into courseTable
void loadDataStructure(const string& filename);

// Prints all courses in alphanumeric order
void printCourseList();

// Prints info (title + prereqs) for one specific course
void printCourseInfo(const string& courseNum);

// Helper to convert a string like "csci200" -> "CSCI200"
string normalizeCourseNumber(const string& input);

// Helper to trim whitespace off ends of strings
string trim(const string& s);

// Menu function
void displayMenu();


// =======================
// Helper: trim whitespace from both ends
// =======================
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

// =======================
// Helper: normalize course number to uppercase
// ex: "csci200" -> "CSCI200"
// =======================
string normalizeCourseNumber(const string& input) {
    string out = input;
    for (char& c : out) {
        c = toupper(static_cast<unsigned char>(c));
    }
    return out;
}

// =======================
// loadDataStructure
// Reads the CSV/text file and fills courseTable
// Each line format:
// CSCI100,Introduction to Computer Science
// CSCI101,Introduction to Programming in C++,CSCI100
// etc.
// =======================
void loadDataStructure(const string& filename) {
    // Clear any previous data so we don't load duplicates
    courseTable.clear();

    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error: Could not open file \"" << filename << "\"." << endl << endl;
        return;
    }

    string line;
    while (getline(file, line)) {
        if (line.size() == 0) {
            continue; // skip blank lines
        }

        // Split the line by commas
        vector<string> tokens;
        string token;
        stringstream ss(line);
        while (getline(ss, token, ',')) {
            tokens.push_back(trim(token));
        }

        // tokens[0] = courseNumber
        // tokens[1] = courseTitle
        // tokens[2..] = prerequisites
        if (tokens.size() >= 2) {
            Course c;
            c.courseNumber = normalizeCourseNumber(tokens[0]);
            c.courseTitle = tokens[1];

            for (size_t i = 2; i < tokens.size(); ++i) {
                if (!tokens[i].empty()) {
                    c.prerequisites.push_back(normalizeCourseNumber(tokens[i]));
                }
            }

            // Store this course in the global map
            courseTable[c.courseNumber] = c;
        }
    }

    file.close();

    cout << "Data loaded successfully." << endl << endl;
}

// =======================
// printCourseList
// Prints all courses sorted alphanumerically by course number
// Matches "Here is a sample schedule:" behavior
// =======================
void printCourseList() {
    // Collect all keys (course numbers)
    vector<string> keys;
    keys.reserve(courseTable.size());
    for (const auto& entry : courseTable) {
        keys.push_back(entry.first);
    }

    // Sort them
    sort(keys.begin(), keys.end());

    // Print each in order
    for (const string& courseNum : keys) {
        const Course& c = courseTable[courseNum];
        cout << c.courseNumber << ", " << c.courseTitle << endl;
    }
}

// =======================
// printCourseInfo
// Ask about one course, show title + prereqs list
// =======================
void printCourseInfo(const string& courseNumRaw) {
    // Normalize user input (csci400 -> CSCI400)
    string courseNum = normalizeCourseNumber(courseNumRaw);

    // Look up in map
    auto it = courseTable.find(courseNum);
    if (it == courseTable.end()) {
        cout << "Course not found: " << courseNumRaw << endl;
        return;
    }

    const Course& c = it->second;

    // Print the course line like sample output:
    // CSCI400, Large Software Development
    cout << c.courseNumber << ", " << c.courseTitle << endl;

    // Print prerequisites
    cout << "Prerequisites: ";
    if (c.prerequisites.empty()) {
        cout << "None" << endl;
    } else {
        // Print like "CSCI301, CSCI350"
        for (size_t i = 0; i < c.prerequisites.size(); ++i) {
            cout << c.prerequisites[i];
            if (i < c.prerequisites.size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

// =======================
// Menu function
// =======================
void displayMenu() {
    cout << "Welcome to the course planner." << endl << endl;

    cout << "   1. Load Data Structure." << endl;
    cout << "   2. Print Course List." << endl;
    cout << "   3. Print Course." << endl;
    cout << "   9. Exit" << endl << endl;
}


// =======================
// main()
// =======================
int main() {
    bool running = true;
    bool dataLoaded = false;

    while (running) {

        displayMenu();

        cout << "What would you like to do? ";
        string choice;
        cin >> choice;
        cout << endl;

        // Option 1: Load Data Structure
        if (choice == "1") {
            string filename;
            cout << "Enter the filename to load: ";
            cin >> filename;
            cout << endl;

            loadDataStructure(filename);
            // If the load succeeded, courseTable won't be empty
            if (!courseTable.empty()) {
                dataLoaded = true;
            }

        // Option 2: Print Course List
        } else if (choice == "2") {
            if (!dataLoaded) {
                cout << "Please load the data structure first (option 1)." << endl << endl;
            } else {
                cout << "Here is a sample schedule:" << endl << endl;
                printCourseList();
                cout << endl;
            }

        // Option 3: Print single course info
        } else if (choice == "3") {
            if (!dataLoaded) {
                cout << "Please load the data structure first (option 1)." << endl << endl;
            } else {
                cout << "What course do you want to know about? ";
                string courseQuery;
                cin >> courseQuery;
                cout << endl;

                printCourseInfo(courseQuery);
                cout << endl;
            }

        // Option 9: Exit
        } else if (choice == "9") {
            cout << "Thank you for using the course planner!" << endl;
            running = false;

        // Anything else: invalid menu option
        } else {
            cout << choice << " is not a valid option." << endl << endl;
        }
    }

    return 0;
}
