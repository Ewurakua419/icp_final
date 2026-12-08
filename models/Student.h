#pragma once
// Student.h
// A student is a Person with an index number, a programme and a level.
// Their own students row is linked to their users row by user_id.
#include "Person.h"
#include "AcademicSession.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;
	using namespace MySql::Data::MySqlClient;

	public ref class Student : public Person
	{
	public:
		property int studentId;           // students.id, 0 until saved
		property String^ indexNumber;
		property int programmeId;
		property String^ programmeName;   // for showing only, saved through programmeId
		property int admissionSessionId;
		property int level;               // 100 to 600
		property int graduationYear;      // expected year of graduation
		property String^ status;          // Active, Deferred, Graduated, Withdrawn or Timed Out

		Student()
		{
			studentId = 0;
			indexNumber = "";
			programmeId = 0;
			programmeName = "";
			admissionSessionId = 0;
			level = 100;
			graduationYear = DateTime::Today.Year + 4;
			status = "Active";
		}

		virtual String^ RoleName() override
		{
			return "Student";
		}

		// The Person rules first, then the student ones
		virtual String^ Validate() override
		{
			String^ error = Person::Validate();
			if (error != nullptr) {
				return error;
			}
			if (String::IsNullOrWhiteSpace(indexNumber)) {
				return "Please enter the Index Number";
			}
			if (programmeId == 0) {
				return "Please select a Programme";
			}
			if (admissionSessionId == 0) {
				return "Please select the Admission Session";
			}
			if (level < 100 || level > 600 || level % 100 != 0) {
				return "The level must be 100, 200, 300, 400, 500 or 600";
			}
			if (graduationYear < 2000 || graduationYear > 2100) {
				return "Please enter a sensible graduation year";
			}
			return nullptr;
		}

		// Saves the users row and the students row together, so neither is saved without the other
		void Save()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(Database::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				SaveAccount(conn, trans, "student");
				if (studentId == 0) {
					studentId = (int)Database::ExecuteIn(conn, trans,
						"INSERT INTO students (user_id, index_number, programme_id, admission_session_id, current_level, "
						"expected_graduation_year, enrollment_status) "
						"VALUES (@user, @index, @prog, @session, @level, @year, @status)",
						"@user", id, "@index", indexNumber->Trim(), "@prog", programmeId, "@session", admissionSessionId,
						"@level", level, "@year", graduationYear, "@status", status);
				}
				else {
					Database::ExecuteIn(conn, trans,
						"UPDATE students SET index_number = @index, programme_id = @prog, admission_session_id = @session, "
						"current_level = @level, expected_graduation_year = @year, enrollment_status = @status WHERE id = @id",
						"@index", indexNumber->Trim(), "@prog", programmeId, "@session", admissionSessionId,
						"@level", level, "@year", graduationYear, "@status", status, "@id", studentId);
				}
				trans->Commit();
			}
			catch (Exception^) {
				Database::Rollback(trans);
				if (studentId == 0) {
					id = 0;// the users row was rolled back too, so this is still a new student
				}
				throw;// the form shows the message
			}
			finally {
				conn->Close();
			}
		}

		// ---------- Registration ----------

		// Has the admin cleared this student to register in that session? (Administration > Student Clearance)
		bool IsClearedForRegistration(int sessionId)
		{
			return Database::ToInt(Database::Scalar(
				"SELECT COUNT(*) FROM student_clearances WHERE student_id = @student AND session_id = @session "
				"AND cleared_for_registration = 1", "@student", studentId, "@session", sessionId)) > 0;
		}

		// Registers the student for a course in the active session.
		// Returns nullptr when it worked, otherwise the reason it didn't.
		String^ RegisterForCourse(String^ courseCode, int semester)
		{
			if (semester != 1 && semester != 2) {
				return "Please pick semester 1 or 2";
			}
			AcademicSession^ session = AcademicSession::Active();
			if (session == nullptr || !session->registrationOpen) {
				return "Registration is not open right now";
			}
			if (!IsClearedForRegistration(session->id)) {
				return "You have not been cleared for registration this session. Please contact the Registry.";
			}
			int courseId = Database::ToInt(Database::Scalar("SELECT id FROM courses WHERE course_code = @code", "@code", courseCode));
			if (courseId == 0) {
				return "There is no course with the code " + courseCode;
			}
			if (HasPassed(courseId)) {
				return "You have already passed " + courseCode;
			}
			String^ missing = MissingPrerequisites(courseId);
			if (missing->Length > 0) {
				return "You need to pass " + missing + " before you can register for " + courseCode;
			}
			// taking a course again after an earlier attempt is a retake
			bool retake = Database::ToInt(Database::Scalar(
				"SELECT COUNT(*) FROM enrollments WHERE student_id = @student AND course_id = @course",
				"@student", studentId, "@course", courseId)) > 0;
			try {
				Database::Execute(
					"INSERT INTO enrollments (student_id, course_id, session_id, semester, is_retake) "
					"VALUES (@student, @course, @session, @semester, @retake)",
					"@student", studentId, "@course", courseId, "@session", session->id, "@semester", semester.ToString(),
					"@retake", retake ? 1 : 0);
			}
			catch (MySqlException^ ex) {
				if (ex->Number == 1062) {// duplicate entry
					return "You are already registered for " + courseCode;
				}
				throw;
			}
			return nullptr;
		}

		// Has the student passed this course? Only published grades count, and E is a fail.
		bool HasPassed(int courseId)
		{
			return Database::ToInt(Database::Scalar(
				"SELECT COUNT(*) FROM enrollments e JOIN grades g ON g.enrollment_id = e.id "
				"JOIN grading_scale gs ON gs.grade_letter = g.grade_letter "
				"WHERE e.student_id = @student AND e.course_id = @course AND g.is_published = 1 AND gs.grade_point > 0",
				"@student", studentId, "@course", courseId)) > 0;
		}

		// The codes of a course's prerequisites this student hasn't passed yet, e.g. "CS101, MA101".
		// "" when there are none left.
		String^ MissingPrerequisites(int courseId)
		{
			DataTable^ dt = Database::Query(
				"SELECT pr.course_code FROM course_prerequisites cp "
				"JOIN courses pr ON pr.id = cp.prerequisite_course_id "
				"WHERE cp.course_id = @course AND NOT EXISTS ("
				"SELECT 1 FROM enrollments e JOIN grades g ON g.enrollment_id = e.id "
				"JOIN grading_scale gs ON gs.grade_letter = g.grade_letter "
				"WHERE e.student_id = @student AND e.course_id = cp.prerequisite_course_id "
				"AND g.is_published = 1 AND gs.grade_point > 0) "
				"ORDER BY pr.course_code", "@course", courseId, "@student", studentId);
			List<String^>^ codes = gcnew List<String^>();
			for each (DataRow^ row in dt->Rows) {
				codes->Add(Database::ToText(row["course_code"]));
			}
			return String::Join(", ", codes);
		}

		// Records the admin's clearance decision for one session (one row per student per session)
		void SetClearance(int sessionId, bool registration, bool results, String^ reason, int adminUserId)
		{
			Database::Execute(
				"INSERT INTO student_clearances (student_id, session_id, cleared_for_registration, cleared_for_results, override_reason, updated_by) "
				"VALUES (@student, @session, @registration, @results, @reason, @admin) "
				"ON DUPLICATE KEY UPDATE cleared_for_registration = VALUES(cleared_for_registration), "
				"cleared_for_results = VALUES(cleared_for_results), override_reason = VALUES(override_reason), "
				"updated_by = VALUES(updated_by)",
				"@student", studentId, "@session", sessionId,
				"@registration", registration ? 1 : 0, "@results", results ? 1 : 0,
				"@reason", Database::NullIfEmpty(reason), "@admin", Database::NullIfZero(adminUserId));
		}

		// Clears many students for registration at once, keeping their results setting
		static void ClearForRegistration(List<int>^ studentIds, int sessionId, int adminUserId)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(Database::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				for each (int sid in studentIds) {
					Database::ExecuteIn(conn, trans,
						"INSERT INTO student_clearances (student_id, session_id, cleared_for_registration, updated_by) "
						"VALUES (@student, @session, 1, @admin) "
						"ON DUPLICATE KEY UPDATE cleared_for_registration = 1, updated_by = VALUES(updated_by)",
						"@student", sid, "@session", sessionId, "@admin", Database::NullIfZero(adminUserId));
				}
				trans->Commit();
			}
			catch (Exception^) {
				Database::Rollback(trans);
				throw;
			}
			finally {
				conn->Close();
			}
		}

		// ---------- Loading ----------

		// By students.id (what the admin grids show). nullptr if not found.
		static Student^ Load(int id)
		{
			return LoadWhere("s.id = @id", id);
		}

		// By users.id (what sign in gives us). nullptr if not found.
		static Student^ LoadByUser(int userId)
		{
			return LoadWhere("s.user_id = @id", userId);
		}

		// Checks the email and password. Returns the signed in student, or nullptr.
		static Student^ SignIn(String^ signInEmail, String^ signInPassword)
		{
			int userId = CheckSignIn(signInEmail, signInPassword, "student");
			if (userId == 0) {
				return nullptr;
			}
			return LoadByUser(userId);
		}

		// The student forms are handed the signed in person as a Person^. This gives it back
		// as a Student, loading it if it isn't one already. nullptr if they aren't a student.
		static Student^ FromPerson(Person^ person)
		{
			if (person == nullptr) {
				return nullptr;
			}
			Student^ s = dynamic_cast<Student^>(person);
			if (s != nullptr) {
				return s;
			}
			return LoadByUser(person->id);
		}

	private:
		static Student^ LoadWhere(String^ condition, int value)
		{
			DataTable^ dt = Database::Query(
				"SELECT s.id, s.index_number, s.programme_id, p.programme_name, s.admission_session_id, s.current_level, "
				"s.expected_graduation_year, s.enrollment_status, " + AccountColumns + " "
				"FROM students s JOIN users u ON u.id = s.user_id JOIN programmes p ON p.id = s.programme_id "
				"WHERE " + condition, "@id", value);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			DataRow^ row = dt->Rows[0];
			Student^ s = gcnew Student();
			s->LoadAccount(row);
			s->studentId = Database::ToInt(row["id"]);
			s->indexNumber = Database::ToText(row["index_number"]);
			s->programmeId = Database::ToInt(row["programme_id"]);
			s->programmeName = Database::ToText(row["programme_name"]);
			s->admissionSessionId = Database::ToInt(row["admission_session_id"]);
			s->level = Database::ToInt(row["current_level"]);
			s->graduationYear = Database::ToInt(row["expected_graduation_year"]);
			s->status = Database::ToText(row["enrollment_status"]);
			return s;
		}
	};
}
