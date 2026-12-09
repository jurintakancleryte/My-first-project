#ifndef STUDENT_CLASS
#define STUDENT_CLASS

#include "Human.h"

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <fstream>
#include <algorithm>
#include <numeric>
#include <iomanip>
#include <sstream>
#include <iterator>
#include <utility>

using namespace std;

/**
 * @class Student
 * @brief Represents a student with homework grades, an exam grade, and grade calculation logic.
 *
 * Inherits firstName_ and lastName_ from the abstract base class Human,
 * implements polymorphic print(), explicitly defines the Rule of Three
 * special member functions, and provides stream extraction/insertion operators.
 */

// declare but not define!!!!
class Student : public Human
{
private:
    // string name_;
    // string surname_;
    vector<int> homework_; ///< List of homework assignment grades (1-10)
    double exam_;          ///< Final exam grade (1-10)

public:
    /**
     * @brief Default constructor initializing an empty Student with exam grade 0.0.
     */

    // constructors
    Student();

    /**
     * @brief Parameterized constructor creating a Student with specified values.
     * @param name Student's first name (forwarded to Human).
     * @param surname Student's last name (forwarded to Human).
     * @param homework Vector of integer homework grades.
     * @param exam Final exam score.
     */

    Student(const string &name, const string &surname, const vector<int> &homework, double exam);

    // --- Rule of Three Special Member Functions ---

    /**
     * @brief Destructor overriding Human's virtual destructor.
     */

    // destructor
    ~Student() override;

    /**
     * @brief Copy constructor performing a deep copy of all Student and Human fields.
     * @param other Source Student object to copy from.
     */

    // copy constructor
    Student(const Student &other);

    /**
     * @brief Copy assignment operator with self-assignment protection.
     * @param other Source Student object to assign from.
     * @return Reference to *this to support assignment chaining.
     */

    // Copy assignment operator
    Student &operator=(const Student &other);

    // --- Pure Virtual Function Implementation ---

    /**
     * @brief Polymorphic output function overriding Human::print().
     * @param out Destination output stream.
     */

    void print(ostream &out) const override;

    // --- Getters (const member functions) ---

    /** @brief Gets the student's first name. @return First name string. */

    string getName() const;

    /** @brief Gets the student's last name. @return Last name string. */

    string getSurname() const;

    /** @brief Gets the student's homework grades. @return Const reference to homework vector. */

    const vector<int> getHomework() const;

    /** @brief Gets the student's exam score. @return Exam grade as double. */

    double getExam() const;

    // --- Setters / Mutators ---

    /** @brief Updates the student's first name. @param name New first name. */

    void setName(const string &name);

    /** @brief Updates the student's last name. @param surname New last name. */

    void setSurname(const string &surname);

    /** @brief Appends a single homework grade. @param grade Homework mark (1-10). */

    void addHomework(int grade);

    /** @brief Replaces the homework grade vector. @param homework New vector of grades. */

    void setHomework(const vector<int> &homework);

    /** @brief Updates the final exam score. @param exam New exam grade. */

    void setExam(double exam); // shouldnt be a const bcwe calculate it (set it by formules)

    // --- Calculations ---

    /**
     * @brief Calculates the arithmetic mean of homework grades.
     * @return Homework average, or 0.0 if no homework grades exist.
     */

    double calculateHomeworkAverage() const;

    /**
     * @brief Calculates the median of homework grades.
     * @return Homework median, or 0.0 if no homework grades exist.
     */

    double calculateHomeworkMedian() const;

    /**
     * @brief Calculates the weighted final grade: 0.4 * homework + 0.6 * exam.
     * @param useMedian If true, uses homework median; if false (default), uses homework average.
     * @return Computed final grade.
     */

    double calculateFinalGrade(bool useMedian = false) const; // default value

    // --- Input Functionality ---

    /**
     * @brief Reads student data (name, surname, fixed homework count, exam) from a stream.
     * @param is Input stream to read from.
     * @param homeworkCount Exact number of homework grades expected per record.
     * @return True if a valid student record was read; false on EOF or invalid grade.
     */

    // read from a file
    bool readFromStream(istream &is, int homeworkCount);

    // --- Stream Operator Overloads ---
    friend ostream &operator<<(ostream &os, const Student &s);
    friend istream &operator>>(istream &is, Student &s);
};

// Overloaded stream operators (non-member declarations)

/**
 * @brief Inserts a formatted Student record into an output stream using print().
 * @param os Output stream.
 * @param s Student object to output.
 * @return Reference to os for stream chaining.
 */

ostream &operator<<(ostream &os, const Student &s);

/**
 * @brief Extracts and validates a Student record line from an input stream.
 * @param is Input stream.
 * @param s Student object to populate.
 * @return Reference to is for stream chaining.
 */

istream &operator>>(istream &is, Student &s);

#endif // STUDENT_H