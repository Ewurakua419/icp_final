#pragma once
// Faculty.h
// A faculty member (lecturer) is a Person with a staff ID, an academic title and a department.
// Their lecturers row is linked to their users row by user_id.
#include "Person.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	public ref class Faculty : public Person
	{
	public:
		property int lecturerId;          // lecturers.id, 0 until saved
		property String^ staffId;
		property String^ academicTitle;   // Dr., Prof., Mr., ... (optional)
		property int departmentId;
		property String^ departmentName;  // for showing only, saved through departmentId

		Faculty()
		{
			lecturerId = 0;
			staffId = "";
			academicTitle = "";
			departmentId = 0;
			departmentName = "";
		}

		// Lecturers are addressed with their title, e.g. "Dr. Ama Owusu"
		virtual String^ FullName() override
		{
			if (String::IsNullOrWhiteSpace(academicTitle)) {
				return Person::FullName();
			}
			return academicTitle->Trim() + " " + Person::FullName();
		}

		virtual String^ RoleName() override
		{
			return "Lecturer";
		}

		virtual String^ Validate() override
		{
			String^ error = Person::Validate();
			if (error != nullptr) {
				return error;
			}
			if (String::IsNullOrWhiteSpace(staffId)) {
				return "Please enter the Staff ID";
			}
			if (departmentId == 0) {
				return "Please select a Department";
			}
			return nullptr;
		}

		// Saves the users row and the lecturers row together
		void Save()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(Database::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				SaveAccount(conn, trans, "lecturer");
				if (lecturerId == 0) {
					lecturerId = (int)Database::ExecuteIn(conn, trans,
						"INSERT INTO lecturers (user_id, staff_id, department_id, academic_title) VALUES (@user, @staff, @dept, @title)",
						"@user", id, "@staff", staffId->Trim(), "@dept", departmentId, "@title", Database::NullIfEmpty(academicTitle));
				}
				else {
					Database::ExecuteIn(conn, trans,
						"UPDATE lecturers SET staff_id = @staff, department_id = @dept, academic_title = @title WHERE id = @id",
						"@staff", staffId->Trim(), "@dept", departmentId, "@title", Database::NullIfEmpty(academicTitle),
						"@id", lecturerId);
				}
				trans->Commit();
			}
			catch (Exception^) {
				Database::Rollback(trans);
				if (lecturerId == 0) {
					id = 0;// the users row was rolled back too
				}
				throw;
			}
			finally {
				conn->Close();
			}
		}

		// By lecturers.id. nullptr if not found.
		static Faculty^ Load(int id)
		{
			return LoadWhere("l.id = @id", id);
		}

		// By users.id. nullptr if not found.
		static Faculty^ LoadByUser(int userId)
		{
			return LoadWhere("l.user_id = @id", userId);
		}

		// Checks the email and password. Returns the signed in lecturer, or nullptr.
		static Faculty^ SignIn(String^ signInEmail, String^ signInPassword)
		{
			int userId = CheckSignIn(signInEmail, signInPassword, "lecturer");
			if (userId == 0) {
				return nullptr;
			}
			return LoadByUser(userId);
		}

	private:
		static Faculty^ LoadWhere(String^ condition, int value)
		{
			DataTable^ dt = Database::Query(
				"SELECT l.id, l.staff_id, l.academic_title, l.department_id, d.department_name, " + AccountColumns + " "
				"FROM lecturers l JOIN users u ON u.id = l.user_id JOIN department d ON d.id = l.department_id "
				"WHERE " + condition, "@id", value);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			DataRow^ row = dt->Rows[0];
			Faculty^ f = gcnew Faculty();
			f->LoadAccount(row);
			f->lecturerId = Database::ToInt(row["id"]);
			f->staffId = Database::ToText(row["staff_id"]);
			f->academicTitle = Database::ToText(row["academic_title"]);
			f->departmentId = Database::ToInt(row["department_id"]);
			f->departmentName = Database::ToText(row["department_name"]);
			return f;
		}
	};
}
