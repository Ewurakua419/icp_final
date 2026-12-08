#pragma once
#include "user.h"
#include "adminDb.h"

using namespace System;
using namespace System::Data;
using namespace MySql::Data::MySqlClient;
using namespace ICPFinal;

// Database errors are thrown to the caller, so call these inside try/catch
public ref class Admin : public User {
public:
    Admin() {
        roleNum = 3;
    }

    // headStaffId is the head's staff ID, or "" for no head
    void addDept(String^ name, String^ headStaffId) {
        Object^ head = nullptr;
        if (!String::IsNullOrEmpty(headStaffId)) {
            head = AdminDb::Scalar("SELECT id FROM lecturers WHERE staff_id = @staff", "@staff", headStaffId);
            if (head == nullptr) {
                throw gcnew ArgumentException("No lecturer has that staff ID");
            }
        }
        AdminDb::Execute("INSERT INTO department (department_name, hod_lecturer_id) VALUES (@name, @head)",
            "@name", name, "@head", head == nullptr ? safe_cast<Object^>(DBNull::Value) : head);
    }

    void delDept(int deptID) {
        AdminDb::Execute("DELETE FROM department WHERE id = @id", "@id", deptID);
    }

    // The courses table has no department column, so the number is the credit value
    void addCourse(String^ title, int credit) {
        AdminDb::Execute(
            "INSERT INTO courses (course_code, course_title, course_credit) "
            "SELECT CONCAT('CRS', COALESCE(MAX(id), 0) + 1), @title, @credit FROM courses",
            "@title", title, "@credit", credit);
    }

    void delCourse(int courseID) {
        MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
        MySqlTransaction^ trans = nullptr;
        try {
            conn->Open();
            trans = conn->BeginTransaction();
            AdminDb::ExecuteIn(conn, trans, "DELETE FROM programme_courses WHERE course_id = @id", "@id", courseID);
            AdminDb::ExecuteIn(conn, trans, "DELETE FROM course_prerequisites WHERE course_id = @id", "@id", courseID);
            AdminDb::ExecuteIn(conn, trans, "DELETE FROM courses WHERE id = @id", "@id", courseID);
            trans->Commit();
        }
        catch (Exception^) {
            AdminDb::Rollback(trans);
            throw;
        }
        finally {
            conn->Close();
        }
    }

    // dob and type are in the UML but have no database column, so they are not saved
    void addStudent(String^ firstName, String^ lastName, String^ email, String^ password,
        String^ dob, String^ phone, int gradYear, String^ type, int majorID) {
        int session = AdminDb::ActiveSessionId();
        if (session == 0) {
            throw gcnew InvalidOperationException("There is no active academic session");
        }
        addPerson(firstName, lastName, email, password, phone, "student", 1,
            "INSERT INTO students (user_id, index_number, programme_id, admission_session_id, current_level, "
            "expected_graduation_year, enrollment_status) "
            "VALUES (@user, CONCAT(@a - 4, LPAD(@user, 4, '0')), @b, @c, 100, @a, 'Active')",
            gradYear, majorID, session);
    }

    // IDs below are users.id. Accounts are deactivated so their records are kept.
    void delStudent(int userID) {
        AdminDb::Execute("UPDATE users SET is_active = 0 WHERE id = @id AND role = 'student'", "@id", userID);
    }

    // dob and employmentDate have no database column, so they are not saved
    void addFaculty(String^ firstName, String^ lastName, String^ email, String^ password,
        String^ dob, String^ phone, int department, String^ employmentDate, int status) {
        addPerson(firstName, lastName, email, password, phone, "lecturer", status,
            "INSERT INTO lecturers (user_id, staff_id, department_id) "
            "VALUES (@user, CONCAT('STF', 100 + @user), @a)",
            department, 0, 0);
    }

    void delFaculty(int userID) {
        AdminDb::Execute("UPDATE users SET is_active = 0 WHERE id = @id AND role = 'lecturer'", "@id", userID);
    }

    void addFacultyToCourse(int userID, int courseID) {
        AdminDb::Execute(
            "INSERT INTO course_allocations (lecturer_id, course_id, session_id, semester) "
            "SELECT l.id, @course, s.id, s.current_semester FROM lecturers l, academic_sessions s "
            "WHERE l.user_id = @user AND s.is_active = 1",
            "@user", userID, "@course", courseID);
    }

    void removeFacultyFromCourse(int userID, int courseID) {
        AdminDb::Execute(
            "DELETE ca FROM course_allocations ca "
            "JOIN lecturers l ON l.id = ca.lecturer_id "
            "JOIN academic_sessions s ON s.id = ca.session_id "
            "WHERE l.user_id = @user AND ca.course_id = @course AND s.is_active = 1",
            "@user", userID, "@course", courseID);
    }

private:
    // Saves the users row and the matching role row together
    void addPerson(String^ firstName, String^ lastName, String^ email, String^ password, String^ phone,
        String^ role, int active, String^ roleSql, int a, int b, int c) {
        MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
        MySqlTransaction^ trans = nullptr;
        try {
            conn->Open();
            trans = conn->BeginTransaction();
            long long newID = AdminDb::ExecuteIn(conn, trans,
                "INSERT INTO users (first_name, last_name, email, phone, password_hash, role, is_active) "
                "VALUES (@first, @last, @email, @phone, @password, @role, @active)",
                "@first", firstName, "@last", lastName, "@email", email, "@phone", phone,
                "@password", password, "@role", role, "@active", active);
            AdminDb::ExecuteIn(conn, trans, roleSql, "@user", newID, "@a", a, "@b", b, "@c", c);
            trans->Commit();
        }
        catch (Exception^) {
            AdminDb::Rollback(trans);
            throw;
        }
        finally {
            conn->Close();
        }
    }
};
