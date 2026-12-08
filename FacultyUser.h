#pragma once
#include "user.h"
#include "adminDb.h"

using namespace System;
using namespace System::Data;
using namespace System::Windows::Forms;
using namespace ICPFinal;

// The lecturer class (Faculty in the UML). Database errors are thrown to the caller.
public ref class Faculty : public User {
public:
    int department;             // department.id
    String^ dateOfEmployment;   // in the UML; the database has no column for it
    bool status;                // true = active

    Faculty() {
        roleNum = 1;
        department = 0;
        dateOfEmployment = "";
        status = true;
    }

    void addGrade(int enrollmentID, double score) {
        checkScore(score);
        int rows = AdminDb::Execute(
            "INSERT INTO grades (enrollment_id, score, grade_letter) "
            "SELECT e.id, @score, "
            "(SELECT grade_letter FROM grading_scale WHERE @score BETWEEN min_score AND max_score LIMIT 1) "
            "FROM enrollments e "
            "JOIN course_allocations ca ON ca.course_id = e.course_id AND ca.session_id = e.session_id "
            "AND ca.semester = e.semester "
            "JOIN lecturers l ON l.id = ca.lecturer_id "
            "WHERE e.id = @enrollment AND l.user_id = @user "
            "AND NOT EXISTS (SELECT 1 FROM grades g WHERE g.enrollment_id = e.id)",
            "@score", score, "@enrollment", enrollmentID, "@user", id);
        if (rows == 0) {
            throw gcnew InvalidOperationException("Grade not added: check the course is yours and has no grade yet");
        }
    }

    void updateGrade(int enrollmentID, double score) {
        checkScore(score);
        int rows = AdminDb::Execute(
            "UPDATE grades g "
            "JOIN enrollments e ON e.id = g.enrollment_id "
            "JOIN course_allocations ca ON ca.course_id = e.course_id AND ca.session_id = e.session_id "
            "AND ca.semester = e.semester "
            "JOIN lecturers l ON l.id = ca.lecturer_id "
            "SET g.score = @score, g.grade_letter = "
            "(SELECT grade_letter FROM grading_scale WHERE @score BETWEEN min_score AND max_score LIMIT 1) "
            "WHERE e.id = @enrollment AND l.user_id = @user",
            "@score", score, "@enrollment", enrollmentID, "@user", id);
        if (rows == 0) {
            throw gcnew InvalidOperationException("No grade was updated");
        }
    }

    void viewGrade(int enrollmentID) {
        DataTable^ dt = AdminDb::Query(
            "SELECT score, grade_letter FROM grades WHERE enrollment_id = @enrollment",
            "@enrollment", enrollmentID);
        if (dt->Rows->Count == 0) {
            MessageBox::Show("No grade has been entered");
            return;
        }
        MessageBox::Show("Score: " + dt->Rows[0]["score"] + "   Grade: " + dt->Rows[0]["grade_letter"]);
    }

private:
    void checkScore(double score) {
        if (score < 0 || score > 100) {
            throw gcnew ArgumentOutOfRangeException("score", "Score must be from 0 to 100");
        }
    }
};
