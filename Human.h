#ifndef HUMAN_H
#define HUMAN_H

#include <bits/stdc++.h>
using namespace std;

/**
 * @class Human
 * @brief Abstract base class representing a person with a first and last name.
 *
 * Defines the common name attributes and a pure virtual print() interface
 * that derived classes (such as Student) must implement. Cannot be
 * instantiated directly.
 */

class Human{
protected:
    string firstName_;
    ///< Person's first name
    string lastName_;
    ///< Person's last name

public:
    /**
     * @brief Default constructor initializing first and last names to empty strings.
     */

    Human() // constructor
    {
        firstName_ = "";
        lastName_ = "";
    }

    /**
     * @brief Parameterized constructor initializing a Human with given names.
     * @param firstName The person's first name.
     * @param lastName The person's last name.
     */

    Human(string firstName, string lastName) // perametrised constructor
    {
        firstName_ = firstName;
        lastName_ = lastName;
    }

    /**
     * @brief Virtual destructor to ensure proper cleanup in derived classes.
     */

    virtual ~Human() = default; // cleaning the storage after the class is completed

    /**
     * @brief Pure virtual function to output object details to a stream.
     * @param out Output stream where the object data will be written.
     */

    virtual void print(ostream &out) const = 0; // pure virtual function (no objects)

    /**
     * @brief Gets the person's first name.
     * @return The first name string.
     */

    string getFirstName() const { return firstName_; } // getters

    /**
     * @brief Gets the person's last name.
     * @return The last name string.
     */

    string getLastName() const { return lastName_; }

    /**
     * @brief Sets the person's first name.
     * @param firstName New first name value.
     */

    void setFirstName(const string &firstName) // setters
    {
        firstName_ = firstName;
    }

    /**
     * @brief Sets the person's last name.
     * @param lastName New last name value.
     */

    void setLastName(const string &lastName)
    {
        lastName_ = lastName;
    }
};

#endif