#pragma once
#include "adminDb.h"

using namespace System;
using namespace System::Data;
using namespace ICPFinal;

// One fee from fee_structures: what students on one programme, at one level, pay in one session.
// Payments towards it are rows in fee_payments, recorded through Admin::recordPayment.
// Database errors are thrown to the caller, so call these inside try/catch.
public ref class Fee {
public:
    int id;                     // fee_structures.id, 0 for a fee that isn't saved yet
    int programmeID;            // programmes.id
    String^ programmeName;      // filled in by load / forStudent, for showing on screen
    int sessionID;              // academic_sessions.id
    String^ sessionName;
    int level;                  // 100, 200, 300 ...
    double amount;              // the full fee in GHS
    double minRegistrationPct;  // % of the fee a student must pay before they are cleared to register
    double minResultsPct;       // % of the fee a student must pay before they are cleared to see results

    Fee() {
        id = 0;
        programmeID = 0;
        programmeName = "";
        sessionID = 0;
        sessionName = "";
        level = 0;
        amount = 0;
        minRegistrationPct = 60;// the database defaults
        minResultsPct = 100;
    }

    // Returns nullptr when the fee can be saved, otherwise the problem to show the user
    String^ validate() {
        if (programmeID == 0) {
            return "Please select the Programme";
        }
        if (sessionID == 0) {
            return "Please select the Academic Session";
        }
        if (level < 100 || level % 100 != 0) {
            return "Please select the Level";
        }
        if (amount <= 0) {
            return "The amount must be more than 0";
        }
        if (minRegistrationPct < 0 || minRegistrationPct > 100 || minResultsPct < 0 || minResultsPct > 100) {
            return "The percentages must be from 0 to 100";
        }
        return nullptr;
    }

    // The payment methods fee_payments.payment_method allows
    static array<String^>^ paymentMethods() {
        return gcnew array<String^> { "Cash", "Mobile Money", "Bank Transfer", "Card" };
    }

    // e.g. "BSc Computer Science, Level 100, 2025/2026"
    String^ describe() {
        return String::Format("{0}, Level {1}, {2}", programmeName, level, sessionName);
    }

    // Total of the student's successful payments towards this fee (students.id)
    double paidBy(int studentID) {
        Object^ total = AdminDb::Scalar(
            "SELECT IFNULL(SUM(amount_paid), 0) FROM fee_payments "
            "WHERE student_id = @student AND fee_structure_id = @fee AND payment_status = 'Successful'",
            "@student", studentID, "@fee", id);
        return Convert::ToDouble(total);
    }

    double balanceFor(int studentID) {
        return Math::Round(amount - paidBy(studentID), 2);
    }

    // How much of the fee is paid, from 0 to 100
    double percentPaid(double paid) {
        if (amount <= 0) {
            return 100;
        }
        return Math::Round(paid * 100 / amount, 1);
    }

    // The smallest payment total that clears the student
    double neededToRegister() {
        return Math::Round(amount * minRegistrationPct / 100, 2);
    }

    double neededForResults() {
        return Math::Round(amount * minResultsPct / 100, 2);
    }

    // 0.001 allows for rounding in the cents
    bool earnsRegistration(double paid) {
        return paid + 0.001 >= neededToRegister();
    }

    bool earnsResults(double paid) {
        return paid + 0.001 >= neededForResults();
    }

    // The fee with this id, or nullptr if there isn't one
    static Fee^ load(int feeID) {
        DataTable^ dt = AdminDb::Query(SelectSql() + "WHERE f.id = @fee", "@fee", feeID);
        if (dt->Rows->Count == 0) {
            return nullptr;
        }
        return fromRow(dt->Rows[0]);
    }

    // The fee for the student's programme and current level in this session (students.id),
    // or nullptr if the admin hasn't set one yet
    static Fee^ forStudent(int studentID, int sessionID) {
        DataTable^ dt = AdminDb::Query(SelectSql() +
            "JOIN students st ON st.programme_id = f.programme_id AND st.current_level = f.level "
            "WHERE st.id = @student AND f.session_id = @session",
            "@student", studentID, "@session", sessionID);
        if (dt->Rows->Count == 0) {
            return nullptr;
        }
        return fromRow(dt->Rows[0]);
    }

private:
    static String^ SelectSql() {
        return "SELECT f.id, f.programme_id, f.session_id, f.level, f.total_amount, f.min_registration_pct, f.min_results_pct, "
            "CONCAT(p.programme_type, ' ', p.programme_name) AS programme_name, s.session_name "
            "FROM fee_structures f "
            "JOIN programmes p ON p.id = f.programme_id "
            "JOIN academic_sessions s ON s.id = f.session_id ";
    }

    static Fee^ fromRow(DataRow^ row) {
        Fee^ fee = gcnew Fee();
        fee->id = Convert::ToInt32(row["id"]);
        fee->programmeID = Convert::ToInt32(row["programme_id"]);
        fee->programmeName = row["programme_name"]->ToString();
        fee->sessionID = Convert::ToInt32(row["session_id"]);
        fee->sessionName = row["session_name"]->ToString();
        fee->level = Convert::ToInt32(row["level"]);
        fee->amount = Convert::ToDouble(row["total_amount"]);
        fee->minRegistrationPct = Convert::ToDouble(row["min_registration_pct"]);
        fee->minResultsPct = Convert::ToDouble(row["min_results_pct"]);
        return fee;
    }
};
