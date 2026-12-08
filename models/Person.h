#pragma once
// Person.h
// Base class for everyone who uses the system (students, faculty and admin staff).
// It holds what every person has - name, contact details and their sign in account -
// and the rules that apply to all of them. It is abstract: you always create a
// Student, Faculty or AdminStaff, never a plain Person.
#include "../database.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	public ref class Person abstract
	{
	public:
		literal String^ DefaultPicture = "uploads/avatars/default.png";

		property int id;                  // users.id, 0 until the person is saved
		property String^ fName;           // first name
		property String^ lName;           // last name
		property String^ otherNames;
		property String^ email;           // also the sign in name
		property String^ phone;
		property String^ password;        // only filled when it is being set or changed
		property String^ profilePicture;  // path relative to the program's folder
		property bool isActive;           // inactive people cannot sign in

		Person()
		{
			id = 0;
			fName = "";
			lName = "";
			otherNames = "";
			email = "";
			phone = "";
			password = "";
			profilePicture = DefaultPicture;
			isActive = true;
		}

		virtual String^ FullName()
		{
			return fName + " " + lName;
		}

		// "Student", "Lecturer" or "Admin". Every subclass has to answer this.
		virtual String^ RoleName() abstract;

		// Checks the rules every person must meet. Returns nullptr when all is well,
		// otherwise the message to show. Subclasses add their own rules on top.
		virtual String^ Validate()
		{
			if (String::IsNullOrWhiteSpace(fName)) {
				return "Please enter the First Name";
			}
			if (String::IsNullOrWhiteSpace(lName)) {
				return "Please enter the Last Name";
			}
			if (!IsValidEmail(email)) {
				return "Please enter a valid email address";
			}
			if (id == 0 && String::IsNullOrEmpty(password)) {
				return "Please enter a Password";// new people need one, existing ones keep theirs
			}
			if (!String::IsNullOrEmpty(password) && password->Length < 6) {
				return "The password must be at least 6 characters";
			}
			return nullptr;
		}

		// Activates or deactivates the sign in account. Records are never deleted.
		void SetActive(bool active)
		{
			Database::Execute("UPDATE users SET is_active = @active WHERE id = @id", "@active", active ? 1 : 0, "@id", id);
			isActive = active;
		}

		// Very small email check: something@something.something with no spaces
		static bool IsValidEmail(String^ text)
		{
			if (String::IsNullOrEmpty(text)) {
				return false;
			}
			int at = text->IndexOf('@');
			return at > 0 && text->LastIndexOf('.') > at + 1 && !text->EndsWith(".") && text->IndexOf(' ') < 0;
		}

		// Turns a saved picture path into the full path next to the program. "" if the file is missing.
		static String^ PicturePath(String^ path)
		{
			if (String::IsNullOrEmpty(path)) {
				return "";
			}
			if (!IO::Path::IsPathRooted(path)) {
				path = IO::Path::Combine(System::Windows::Forms::Application::StartupPath, path);
			}
			if (IO::File::Exists(path)) {
				return path;
			}
			return "";// no file, the picture box just stays empty
		}

		// Copies a chosen picture into uploads/avatars next to the program, under a new
		// name so two people never overwrite each other, and returns the path to save.
		static String^ SavePicture(String^ sourceFile)
		{
			String^ folder = IO::Path::Combine(System::Windows::Forms::Application::StartupPath, "uploads", "avatars");
			IO::Directory::CreateDirectory(folder);// does nothing if it is already there
			String^ fileName = "avatar_" + Guid::NewGuid().ToString("N") + IO::Path::GetExtension(sourceFile)->ToLower();
			IO::File::Copy(sourceFile, IO::Path::Combine(folder, fileName));
			return "uploads/avatars/" + fileName;
		}

	protected:
		// Saves the users row inside the subclass's transaction: inserts it for a new person,
		// updates it otherwise. The password only changes when one was entered.
		// Returns users.id so the subclass can link its own row to it.
		int SaveAccount(MySqlConnection^ conn, MySqlTransaction^ trans, String^ role)
		{
			if (id == 0) {
				id = (int)Database::ExecuteIn(conn, trans,
					"INSERT INTO users (first_name, last_name, other_names, email, phone, password_hash, role, is_active, profile_picture) "
					"VALUES (@first, @last, @other, @email, @phone, @password, @role, @active, @picture)",
					"@first", fName->Trim(), "@last", lName->Trim(), "@other", Database::NullIfEmpty(otherNames),
					"@email", email->Trim(), "@phone", Database::NullIfEmpty(phone),
					"@password", password,// plain text, the same as the sign in forms check
					"@role", role, "@active", isActive ? 1 : 0, "@picture", profilePicture);
			}
			else {
				Database::ExecuteIn(conn, trans,
					"UPDATE users SET first_name = @first, last_name = @last, other_names = @other, email = @email, "
					"phone = @phone, profile_picture = @picture WHERE id = @id",
					"@first", fName->Trim(), "@last", lName->Trim(), "@other", Database::NullIfEmpty(otherNames),
					"@email", email->Trim(), "@phone", Database::NullIfEmpty(phone),
					"@picture", profilePicture, "@id", id);
				if (!String::IsNullOrEmpty(password)) {
					Database::ExecuteIn(conn, trans, "UPDATE users SET password_hash = @password WHERE id = @id",
						"@password", password, "@id", id);
				}
			}
			return id;
		}

		// Fills the person's fields from a row that has the users columns in it
		void LoadAccount(DataRow^ row)
		{
			id = Database::ToInt(row["user_id"]);
			fName = Database::ToText(row["first_name"]);
			lName = Database::ToText(row["last_name"]);
			otherNames = Database::ToText(row["other_names"]);
			email = Database::ToText(row["email"]);
			phone = Database::ToText(row["phone"]);
			profilePicture = Database::ToText(row["profile_picture"]);
			if (profilePicture->Length == 0) {
				profilePicture = DefaultPicture;
			}
			isActive = Database::ToBool(row["is_active"]);
			password = "";// never kept in memory after loading
		}

		// The users columns every subclass query selects, so LoadAccount can read them
		literal String^ AccountColumns = "u.id AS user_id, u.first_name, u.last_name, u.other_names, u.email, u.phone, "
			"u.profile_picture, u.is_active";

		// Checks an email and password for one role. Returns users.id, or 0 if they don't match
		// or the account has been deactivated.
		static int CheckSignIn(String^ signInEmail, String^ signInPassword, String^ role)
		{
			Object^ value = Database::Scalar(
				"SELECT id FROM users WHERE email = @email AND password_hash = @password AND role = @role AND is_active = 1",
				"@email", signInEmail->Trim(), "@password", signInPassword, "@role", role);
			return Database::ToInt(value);
		}
	};
}
