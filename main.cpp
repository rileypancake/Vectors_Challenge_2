/**
 * Name: Riley Pancake
 * Date: December 4, 2026
 * Program: Vectors_Challenge_2
 * Purpose: Dynamically stores student grades in a std::vector<double> and
 *          performs statistical analysis via menu-driven custom functions.
 */

#include <iostream>
#include <vector>
#include <string>
#include <numeric>
#include <algorithm>
#include <limits>
#include <iomanip>

// Menu and input helper prototypes
void displayMenu();
int getValidatedMenuChoice(int min, int max);
double getValidatedDouble(const std::string& prompt, bool enforceGradeRange);

// Custom grade analysis function prototypes
void addGrade(std::vector<double>& grades);
void displayGrades(const std::vector<double>& grades);
void calculateAverageGrade(const std::vector<double>& grades);
void findHighestAndLowest(const std::vector<double>& grades);
void countGradesAboveThreshold(const std::vector<double>& grades);

int main() {
    std::vector<double> grades;
    int choice = 0;

    std::cout << std::fixed << std::setprecision(2);

    do {
        displayMenu();
        choice = getValidatedMenuChoice(1, 6);

        switch (choice) {
            case 1:
                addGrade(grades);
                break;
            case 2:
                displayGrades(grades);
                break;
            case 3:
                calculateAverageGrade(grades);
                break;
            case 4:
                findHighestAndLowest(grades);
                break;
            case 5:
                countGradesAboveThreshold(grades);
                break;
            case 6:
                std::cout << "Exiting Dynamic Grade Analysis. Goodbye!\n";
                break;
        }
    } while (choice != 6);

    return 0;
}

// --- Custom Grade Analysis Functions ---

void addGrade(std::vector<double>& grades) {
    double grade = getValidatedDouble("Enter a grade (0 - 100): ", true);
    grades.push_back(grade);
    std::cout << "Grade " << grade << " added successfully.\n\n";
}

void displayGrades(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades stored yet.\n\n";
        return;
    }

    std::cout << "Stored Grades (" << grades.size() << "): ";
    for (size_t i = 0; i < grades.size(); ++i) {
        std::cout << grades[i];
        if (i + 1 < grades.size()) {
            std::cout << ", ";
        }
    }
    std::cout << "\n\n";
}

void calculateAverageGrade(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "Cannot calculate average: no grades stored yet.\n\n";
        return;
    }

    double sum = std::accumulate(grades.begin(), grades.end(), 0.0);
    double average = sum / static_cast<double>(grades.size());
    std::cout << "Average Grade: " << average << "\n\n";
}

void findHighestAndLowest(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "Cannot find highest/lowest: no grades stored yet.\n\n";
        return;
    }

    auto result = std::minmax_element(grades.begin(), grades.end());
    std::cout << "Lowest Grade:  " << *result.first << "\n"
              << "Highest Grade: " << *result.second << "\n\n";
}

void countGradesAboveThreshold(const std::vector<double>& grades) {
    if (grades.empty()) {
        std::cout << "No grades stored yet to compare against a threshold.\n\n";
        return;
    }

    double threshold = getValidatedDouble("Enter threshold grade: ", false);
    auto count = std::count_if(grades.begin(), grades.end(),
                               [threshold](double g) { return g > threshold; });

    std::cout << "Number of grades strictly above " << threshold << ": " << count << "\n\n";
}

// --- Menu & Input Validation Helpers ---

void displayMenu() {
    std::cout << "=== Dynamic Grade Analysis ===\n"
              << "1. Add a Grade\n"
              << "2. Display All Grades\n"
              << "3. Calculate Average Grade\n"
              << "4. Find Highest and Lowest Grade\n"
              << "5. Count Grades Above Threshold\n"
              << "6. Quit\n"
              << "Enter your choice (1-6): ";
}

int getValidatedMenuChoice(int min, int max) {
    int choice;
    while (true) {
        if (std::cin >> choice && choice >= min && choice <= max) {
            return choice;
        }
        std::cout << "Invalid choice. Please enter a number between " << min << " and " << max << ": ";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

double getValidatedDouble(const std::string& prompt, bool enforceGradeRange) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            if (!enforceGradeRange || (value >= 0.0 && value <= 100.0)) {
                return value;
            }
            std::cout << "Invalid grade. Please enter a number between 0 and 100.\n";
        } else {
            std::cout << "Invalid input. Please enter a valid numeric value.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }
}