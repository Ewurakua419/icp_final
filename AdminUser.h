#pragma once
#include "user.h"
#include "adminDb.h"
#include "Fee.h"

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

    // ---------- Fees ----------
    // A broken rule (e.g. paying more than the balance) is thrown as an ArgumentException
    // whose message can be shown to the user as it is.

    void addFee(Fee^ fee) {
        checkFee(fee);
        AdminDb::Execute(
            "INSERT INTO fee_structures (programme_id, session_id, level, total_amount, min_registration_pct, min_results_pct) "
            "VALUES (@programme, @session, @level, @amount, @register, @results)",
            "@programme", fee->programmeID, "@session", fee->sessionID, "@level", fee->level,
            "@amount", fee->amount, "@register", fee->minRegistrationPct, "@results", fee->minResultsPct);
    }

    void updateFee(Fee^ fee) {
        checkFee(fee);
        Fee^ saved = Fee::load(fee->id);
        if (saved == nullptr) {
            throw gcnew ArgumentException("That fee no longer exists");
        }
        // Once students have paid, the fee must stay on the same programme, session and level
        // and can't drop below what anyone has already paid
        double mostPaid = Convert::ToDouble(AdminDb::Scalar(
            "SELECT IFNULL(MAX(paid), 0) FROM (SELECT SUM(amount_paid) AS paid FROM fee_payments "
            "WHERE fee_structure_id = @fee AND payment_status = 'Successful' GROUP BY student_id) AS totals",
            "@fee", fee->id));
        int payments = Convert::ToInt32(AdminDb::Scalar(
            "SELECT COUNT(*) FROM fee_payments WHERE fee_structure_id = @fee", "@fee", fee->id));
        if (payments > 0 && (fee->programmeID != saved->programmeID || fee->sessionID != saved->sessionID || fee->level != saved->level)) {
            throw gcnew ArgumentException(
                "Payments have already been recorded against this fee, so only the amount and percentages can be changed");
        }
        if (fee->amount + 0.001 < mostPaid) {
            throw gcnew ArgumentException(String::Format(
                "A student has already paid GHS {0:N2} towards this fee, so the amount can't be less than that", mostPaid));
        }
        AdminDb::Execute(
            "UPDATE fee_structures SET programme_id = @programme, session_id = @session, level = @level, "
            "total_amount = @amount, min_registration_pct = @register, min_results_pct = @results WHERE id = @id",
            "@programme", fee->programmeID, "@session", fee->sessionID, "@level", fee->level,
            "@amount", fee->amount, "@register", fee->minRegistrationPct, "@results", fee->minResultsPct, "@id", fee->id);
    }

    // Fails with MySQL error 1451 if payments have been recorded against the fee
    void delFee(int feeID) {
        AdminDb::Execute("DELETE FROM fee_structures WHERE id = @id", "@id", feeID);
    }

    // studentID is students.id. Saves a successful payment and, if the student has now paid
    // enough, clears them for registration and/or results in the fee's session.
    void recordPayment(int studentID, int feeID, double amount, String^ method, String^ reference) {
        Fee^ fee = Fee::load(feeID);
        if (fee == nullptr) {
            throw gcnew ArgumentException("That fee no longer exists");
        }
        double paidBefore = fee->paidBy(studentID);
        checkPayment(fee, studentID, amount, method, paidBefore);

        MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
        MySqlTransaction^ trans = nullptr;
        try {
            conn->Open();
            trans = conn->BeginTransaction();
            AdminDb::ExecuteIn(conn, trans,
                "INSERT INTO fee_payments (student_id, fee_structure_id, amount_paid, payment_reference, payment_method, payment_status) "
                "VALUES (@student, @fee, @amount, @reference, @method, 'Successful')",
                "@student", studentID, "@fee", feeID, "@amount", amount,
                "@reference", referenceOrNull(reference), "@method", method);
            clearIfPaid(conn, trans, fee, studentID, paidBefore + amount);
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

    // Corrects the amount, method or reference of a payment
    void updatePayment(int paymentID, double amount, String^ method, String^ reference) {
        DataTable^ dt = AdminDb::Query(
            "SELECT student_id, fee_structure_id, amount_paid, payment_status FROM fee_payments WHERE id = @id",
            "@id", paymentID);
        if (dt->Rows->Count == 0) {
            throw gcnew ArgumentException("That payment no longer exists");
        }
        int studentID = Convert::ToInt32(dt->Rows[0]["student_id"]);
        Fee^ fee = Fee::load(Convert::ToInt32(dt->Rows[0]["fee_structure_id"]));
        bool successful = String::Equals(dt->Rows[0]["payment_status"]->ToString(), "Successful");

        // what the student has paid without this payment
        double paidOthers = fee->paidBy(studentID);
        if (successful) {
            paidOthers -= Convert::ToDouble(dt->Rows[0]["amount_paid"]);
        }
        checkPayment(fee, studentID, amount, method, paidOthers);

        MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
        MySqlTransaction^ trans = nullptr;
        try {
            conn->Open();
            trans = conn->BeginTransaction();
            AdminDb::ExecuteIn(conn, trans,
                "UPDATE fee_payments SET amount_paid = @amount, payment_method = @method, payment_reference = @reference "
                "WHERE id = @id",
                "@amount", amount, "@method", method, "@reference", referenceOrNull(reference), "@id", paymentID);
            if (successful) {
                clearIfPaid(conn, trans, fee, studentID, paidOthers + amount);
            }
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

    // Removes a payment entered by mistake. Clearance is left as it is, so the admin
    // can change it in Student Clearance if the payment was what cleared the student.
    void delPayment(int paymentID) {
        AdminDb::Execute("DELETE FROM fee_payments WHERE id = @id", "@id", paymentID);
    }

private:
    void checkFee(Fee^ fee) {
        String^ problem = fee->validate();
        if (problem != nullptr) {
            throw gcnew ArgumentException(problem);
        }
    }

    // paidSoFar is what the student has paid towards the fee without this payment
    void checkPayment(Fee^ fee, int studentID, double amount, String^ method, double paidSoFar) {
        Object^ programme = AdminDb::Scalar("SELECT programme_id FROM students WHERE id = @student", "@student", studentID);
        if (programme == nullptr) {
            throw gcnew ArgumentException("No student was found");
        }
        if (Convert::ToInt32(programme) != fee->programmeID) {
            throw gcnew ArgumentException("That fee is for a different programme from the student's");
        }
        if (amount <= 0) {
            throw gcnew ArgumentException("The amount must be more than 0");
        }
        if (method == nullptr || Array::IndexOf(Fee::paymentMethods(), method) < 0) {
            throw gcnew ArgumentException("Please select the payment method");
        }
        double balance = Math::Round(fee->amount - paidSoFar, 2);
        if (balance <= 0) {
            throw gcnew ArgumentException("This fee is already fully paid");
        }
        if (amount > balance + 0.001) {
            throw gcnew ArgumentException(String::Format("That is more than the balance of GHS {0:N2}", balance));
        }
    }

    // Switches clearance on once enough is paid. It never switches it off, so a clearance the
    // admin set by hand in Student Clearance is kept.
    void clearIfPaid(MySqlConnection^ conn, MySqlTransaction^ trans, Fee^ fee, int studentID, double paid) {
        int forRegistration = 0;
        int forResults = 0;
        if (fee->earnsRegistration(paid)) {
            forRegistration = 1;
        }
        if (fee->earnsResults(paid)) {
            forResults = 1;
        }
        if (forRegistration == 0 && forResults == 0) {
            return;
        }
        AdminDb::ExecuteIn(conn, trans,
            "INSERT INTO student_clearances (student_id, session_id, cleared_for_registration, cleared_for_results, updated_by) "
            "VALUES (@student, @session, @registration, @results, @admin) "
            "ON DUPLICATE KEY UPDATE "
            "cleared_for_registration = GREATEST(cleared_for_registration, VALUES(cleared_for_registration)), "
            "cleared_for_results = GREATEST(cleared_for_results, VALUES(cleared_for_results)), "
            "updated_by = VALUES(updated_by)",
            "@student", studentID, "@session", fee->sessionID, "@registration", forRegistration,
            "@results", forResults, "@admin", AdminDb::NullIfZero(id));
    }

    // An empty reference is saved as NULL
    Object^ referenceOrNull(String^ reference) {
        if (reference == nullptr) {
            return nullptr;
        }
        return AdminDb::NullIfEmpty(reference);
    }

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
