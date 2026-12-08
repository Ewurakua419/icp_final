#pragma once
// AcademicSession.h
// One academic year, e.g. 2026/2027. Only one session is active at a time, and the
// active session's flags decide whether students can register and lecturers can enter grades.
#include "../database.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	public ref class AcademicSession
	{
	public:
		property int id;
		property String^ name;            // e.g. 2026/2027
		property int currentSemester;     // 1 or 2
		property DateTime startDate;
		property DateTime endDate;
		property bool isActive;
		property bool registrationOpen;
		property bool gradeEntryOpen;

		AcademicSession()
		{
			id = 0;
			name = "";
			currentSemester = 1;
			startDate = DateTime::Today;
			endDate = DateTime::Today.AddMonths(10);
			isActive = false;
			registrationOpen = false;
			gradeEntryOpen = false;
		}

		// Returns nullptr when the session can be saved, otherwise the message to show
		String^ Validate()
		{
			if (String::IsNullOrWhiteSpace(name)) {
				return "Please enter the Session name, e.g. 2026/2027";
			}
			if (currentSemester != 1 && currentSemester != 2) {
				return "The current semester must be 1 or 2";
			}
			if (endDate.Date <= startDate.Date) {
				return "The end date must be after the start date";
			}
			return nullptr;
		}

		// Inserts a new session (id 0) or updates this one. Runs in a transaction because
		// making a session active also switches every other session off.
		void Save()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(Database::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				if (isActive) {
					Database::ExecuteIn(conn, trans, "UPDATE academic_sessions SET is_active = 0 WHERE id <> @id", "@id", id);
				}
				String^ sql;
				if (id == 0) {
					sql = "INSERT INTO academic_sessions (session_name, current_semester, is_active, registration_open, grade_entry_open, start_date, end_date) "
						"VALUES (@name, @semester, @active, @registration, @grades, @start, @end)";
				}
				else {
					sql = "UPDATE academic_sessions SET session_name = @name, current_semester = @semester, is_active = @active, "
						"registration_open = @registration, grade_entry_open = @grades, start_date = @start, end_date = @end "
						"WHERE id = @id";
				}
				long long newId = Database::ExecuteIn(conn, trans, sql,
					"@name", name->Trim(), "@semester", currentSemester.ToString(),
					"@active", isActive ? 1 : 0, "@registration", registrationOpen ? 1 : 0,
					"@grades", gradeEntryOpen ? 1 : 0,
					"@start", startDate.Date, "@end", endDate.Date, "@id", id);
				trans->Commit();
				if (id == 0) {
					id = (int)newId;
				}
			}
			catch (Exception^) {
				Database::Rollback(trans);
				throw;// the form shows the message
			}
			finally {
				conn->Close();
			}
		}

		// Fails with MySQL error 1451 if anything still points at the session
		void Delete()
		{
			Database::Execute("DELETE FROM academic_sessions WHERE id = @id", "@id", id);
		}

		// Reads one session, nullptr if the id doesn't exist
		static AcademicSession^ Load(int sessionId)
		{
			DataTable^ dt = Database::Query(
				"SELECT id, session_name, current_semester, is_active, registration_open, grade_entry_open, start_date, end_date "
				"FROM academic_sessions WHERE id = @id", "@id", sessionId);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			return FromRow(dt->Rows[0]);
		}

		// The session that is running now, nullptr if none is active
		static AcademicSession^ Active()
		{
			int activeId = ActiveId();
			if (activeId == 0) {
				return nullptr;
			}
			return Load(activeId);
		}

		// Just the active session's id, 0 if none is active
		static int ActiveId()
		{
			return Database::ToInt(Database::Scalar("SELECT id FROM academic_sessions WHERE is_active = 1 ORDER BY id DESC LIMIT 1"));
		}

	private:
		static AcademicSession^ FromRow(DataRow^ row)
		{
			AcademicSession^ s = gcnew AcademicSession();
			s->id = Database::ToInt(row["id"]);
			s->name = Database::ToText(row["session_name"]);
			s->currentSemester = Database::ToInt(row["current_semester"]);
			s->isActive = Database::ToBool(row["is_active"]);
			s->registrationOpen = Database::ToBool(row["registration_open"]);
			s->gradeEntryOpen = Database::ToBool(row["grade_entry_open"]);
			if (row["start_date"] != DBNull::Value) {
				s->startDate = Convert::ToDateTime(row["start_date"]);
			}
			if (row["end_date"] != DBNull::Value) {
				s->endDate = Convert::ToDateTime(row["end_date"]);
			}
			return s;
		}
	};
}
