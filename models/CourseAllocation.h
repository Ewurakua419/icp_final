#pragma once
// CourseAllocation.h
// Says which lecturer teaches which course in a session and semester.
// A lecturer can only enter grades for the courses allocated to them.
#include "../database.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;

	public ref class CourseAllocation
	{
	public:
		property int id;                  // 0 until saved
		property int lecturerId;          // lecturers.id
		property int courseId;
		property int sessionId;
		property int semester;            // 1 or 2

		CourseAllocation()
		{
			id = 0;
			lecturerId = 0;
			courseId = 0;
			sessionId = 0;
			semester = 1;
		}

		// Returns nullptr when the allocation can be saved, otherwise the message to show
		String^ Validate()
		{
			if (lecturerId == 0) {
				return "Please select a Lecturer";
			}
			if (courseId == 0) {
				return "Please select a Course";
			}
			if (sessionId == 0) {
				return "Please select a Session";
			}
			if (semester != 1 && semester != 2) {
				return "The semester must be 1 or 2";
			}
			if (Database::ToInt(Database::Scalar(
				"SELECT COUNT(*) FROM course_allocations WHERE lecturer_id = @lecturer AND course_id = @course "
				"AND session_id = @session AND semester = @semester AND id <> @id",
				"@lecturer", lecturerId, "@course", courseId, "@session", sessionId,
				"@semester", semester.ToString(), "@id", id)) > 0) {
				return "That lecturer is already allocated to this course for that session and semester";
			}
			return nullptr;
		}

		// Inserts a new allocation (id 0) or updates this one
		void Save()
		{
			if (id == 0) {
				id = Database::Insert(
					"INSERT INTO course_allocations (lecturer_id, course_id, session_id, semester) VALUES (@lecturer, @course, @session, @semester)",
					"@lecturer", lecturerId, "@course", courseId, "@session", sessionId, "@semester", semester.ToString());
			}
			else {
				Database::Execute(
					"UPDATE course_allocations SET lecturer_id = @lecturer, course_id = @course, session_id = @session, semester = @semester "
					"WHERE id = @id",
					"@lecturer", lecturerId, "@course", courseId, "@session", sessionId, "@semester", semester.ToString(), "@id", id);
			}
		}

		void Delete()
		{
			Database::Execute("DELETE FROM course_allocations WHERE id = @id", "@id", id);
		}

		// nullptr if the id doesn't exist
		static CourseAllocation^ Load(int allocationId)
		{
			DataTable^ dt = Database::Query(
				"SELECT id, lecturer_id, course_id, session_id, semester FROM course_allocations WHERE id = @id", "@id", allocationId);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			DataRow^ row = dt->Rows[0];
			CourseAllocation^ a = gcnew CourseAllocation();
			a->id = Database::ToInt(row["id"]);
			a->lecturerId = Database::ToInt(row["lecturer_id"]);
			a->courseId = Database::ToInt(row["course_id"]);
			a->sessionId = Database::ToInt(row["session_id"]);
			a->semester = Database::ToInt(row["semester"]);
			return a;
		}
	};
}
