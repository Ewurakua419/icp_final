#pragma once
#include "user.h"
#include "frmstudentCourse.h"
#include "frmOverallGrades.h"
#include "frmStudentFees.h"

using namespace System;

public enum class StudentType { Undergraduate, Postgraduate };

// A Student is a User, so any form that accepts User^ also accepts Student^
public ref class Student : public User {
public:
    int gradYear;
    StudentType type;   // in the UML; the database has no column for it yet
    int majorID;        // programmes.id

    Student() {
        roleNum = 2;
        gradYear = 0;
        type = StudentType::Undergraduate;
        majorID = 0;
    }

    // Reuses the existing registration form and its checks
    void enrollCourse() {
        ICPFinal::frmstudentCourse form(this);
        form.ShowDialog();
    }

    // Reuses the existing grades form
    void viewGrades() {
        ICPFinal::frmOverallGrades form(this);
        form.ShowDialog();
    }

    // Shows this session's fee, what has been paid, the balance and the payment history
    void viewFees() {
        ICPFinal::frmStudentFees form(this);
        form.ShowDialog();
    }
};
