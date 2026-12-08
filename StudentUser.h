#pragma once
#include "user.h"
#include "adminDb.h" // CHANGED: added for getCourses
#include "frmstudentCourse1.h"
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

    // CHANGED: added. The courses this student has registered for
    System::Data::DataTable^ getCourses() {
        return ICPFinal::AdminDb::Query(
            "SELECT c.course_code AS 'Course Code', c.course_title AS 'Course Title', "
            "c.course_credit AS 'Credits', a.session_name AS 'Session', e.semester AS 'Semester' "
            "FROM enrollments e "
            "JOIN students s ON s.id = e.student_id "
            "JOIN courses c ON c.id = e.course_id "
            "JOIN academic_sessions a ON a.id = e.session_id "
            "WHERE s.user_id = @id "
            "ORDER BY a.start_date DESC, e.semester DESC, c.course_code",
            "@id", id);
    }

    // Reuses the existing registration form and its checks
    void enrollCourse() {
        ICPFinal::frmstudentCourse1 form(this);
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
