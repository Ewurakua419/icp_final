#pragma once
// AdminStaff.h
// An admin staff member is a Person with a staff ID and an office (e.g. Academic Registrar).
// Their admins row is linked to their users row by user_id.
#include "Person.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	public ref class AdminStaff : public Person
	{
	public:
		property int adminId;             // admins.id, 0 until saved
		property String^ staffId;
		property String^ officeTitle;

		AdminStaff()
		{
			adminId = 0;
			staffId = "";
			officeTitle = "";
		}

		virtual String^ RoleName() override
		{
			return "Admin";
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
			if (String::IsNullOrWhiteSpace(officeTitle)) {
				return "Please enter the Office Title";
			}
			return nullptr;
		}

		// Saves the users row and the admins row together
		void Save()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(Database::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				SaveAccount(conn, trans, "admin");
				if (adminId == 0) {
					adminId = (int)Database::ExecuteIn(conn, trans,
						"INSERT INTO admins (user_id, staff_id, office_title) VALUES (@user, @staff, @office)",
						"@user", id, "@staff", staffId->Trim(), "@office", officeTitle->Trim());
				}
				else {
					Database::ExecuteIn(conn, trans,
						"UPDATE admins SET staff_id = @staff, office_title = @office WHERE id = @id",
						"@staff", staffId->Trim(), "@office", officeTitle->Trim(), "@id", adminId);
				}
				trans->Commit();
			}
			catch (Exception^) {
				Database::Rollback(trans);
				if (adminId == 0) {
					id = 0;// the users row was rolled back too
				}
				throw;
			}
			finally {
				conn->Close();
			}
		}

		// By admins.id. nullptr if not found.
		static AdminStaff^ Load(int id)
		{
			return LoadWhere("a.id = @id", id);
		}

		// By users.id. nullptr if not found.
		static AdminStaff^ LoadByUser(int userId)
		{
			return LoadWhere("a.user_id = @id", userId);
		}

		// Checks the email and password. Returns the signed in admin, or nullptr.
		static AdminStaff^ SignIn(String^ signInEmail, String^ signInPassword)
		{
			int userId = CheckSignIn(signInEmail, signInPassword, "admin");
			if (userId == 0) {
				return nullptr;
			}
			return LoadByUser(userId);
		}

	private:
		static AdminStaff^ LoadWhere(String^ condition, int value)
		{
			DataTable^ dt = Database::Query(
				"SELECT a.id, a.staff_id, a.office_title, " + AccountColumns + " "
				"FROM admins a JOIN users u ON u.id = a.user_id WHERE " + condition, "@id", value);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			DataRow^ row = dt->Rows[0];
			AdminStaff^ a = gcnew AdminStaff();
			a->LoadAccount(row);
			a->adminId = Database::ToInt(row["id"]);
			a->staffId = Database::ToText(row["staff_id"]);
			a->officeTitle = Database::ToText(row["office_title"]);
			return a;
		}
	};
}
