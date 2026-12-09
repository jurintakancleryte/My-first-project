#ifndef CALCULATION_H
#define CALCULATION_H

#include <vector>

using namespace std;

// Forward declaration of Student to avoid circular header dependencies
class Student;

/**
 * @brief Calculates the average (mean) of a vector of homework grades.
 * @param homework Vector of integer homework grades.
 * @return Arithmetic mean, or 0.0 if the vector is empty.
 */

// Returns 0.0 if the vector is empty
double calAverage(const vector<int> &homework);

/**
 * @brief Calculates the median of a vector of homework grades.
 * @param homework Copy of the homework grades vector (sorted locally).
 * @return Median value, or 0.0 if the vector is empty.
 */

double calMedian(vector<int> homework);

/**
 * @brief Comparison helper to sort students alphabetically.
 * @param a First Student to compare.
 * @param b Second Student to compare.
 * @return True if a precedes b alphabetically by first name, then surname.
 */

// Comparison function to sort students alphabetically
// First compares by first name, then by last name (surname)
bool compareByName(const Student &a, const Student &b);

#endif