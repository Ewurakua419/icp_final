#pragma once
// Course.h
// A course, e.g. CS313 Intermediate Computer Programming, with the programmes that
// offer it (placements) and the courses that must be passed before it (prerequisites).
// The course and both lists are always saved together in one transaction.
#include "../database.h"
#include "ProgrammeCourse.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;
	using namespace MySql::Data::MySqlClient;

	public ref class Course
	{
	public:
		property int id;                                // 0 until saved
		property String^ code;
		property String^ title;
		property int credits;
		property List<ProgrammeCourse^>^ placements;    // the programmes that offer it
		property List<Course^>^ prerequisites;          // courses to pass first (id, code and title filled in)

		Course()
		{
			id = 0;
			code = "";
			title = "";
			credits = 0;
			placements = gcnew List<ProgrammeCourse^>();
			prerequisites = gcnew List<Course^>();
		}

		// e.g. "CS313 - Intermediate Computer Programming"
		String^ DisplayName()
		{
			return code + " - " + title;
		}

		// Returns nullptr when the course can be saved, otherwise the message to show
		String^ Validate()
		{
			if (String::IsNullOrWhiteSpace(code)) {
				return "Please enter the Course Code";
			}
			if (String::IsNullOrWhiteSpace(title)) {
				return "Please enter the Course Title";
			}
			if (credits < 1) {
				return "Please select the Course Credit";
			}
			if (placements->Count == 0) {
				return "Add at least one programme that offers this course";
			}
			for (int i = 0; i < placements->Count; i++) {
				ProgrammeCourse^ place = placements[i];
				if (place->semester != 1 && place->semester != 2) {
					return "The semester must be 1 or 2";
				}
				for (int j = 0; j < i; j++) {
					if (placements[j]->SamePlaceAs(place)) {
						return "The course is in " + place->programmeName + " twice for the same level and semester";
					}
				}
			}
			for (int i = 0; i < prerequisites->Count; i++) {
				if (id != 0 && prerequisites[i]->id == id) {
					return "A course can't be a prerequisite of itself";
				}
				for (int j = 0; j < i; j++) {
					if (prerequisites[j]->id == prerequisites[i]->id) {
						return prerequisites[i]->code + " is in the prerequisites twice";
					}
				}
			}
			if (Database::ToInt(Database::Scalar("SELECT COUNT(*) FROM courses WHERE course_code = @code AND id <> @id",
				"@code", code->Trim(), "@id", id)) > 0) {
				return "A course with that code already exists";
			}
			return nullptr;
		}

		// Saves a new course (id 0) or updates this one, with its placements and prerequisites.
		// Both lists are saved again from scratch. A failure leaves nothing half saved.
		void Save()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(Database::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				int courseId = id;
				if (courseId == 0) {
					courseId = (int)Database::ExecuteIn(conn, trans,
						"INSERT INTO courses (course_code, course_title, course_credit) VALUES (@code, @title, @credit)",
						"@code", code->Trim(), "@title", title->Trim(), "@credit", credits);
				}
				else {
					Database::ExecuteIn(conn, trans,
						"UPDATE courses SET course_code = @code, course_title = @title, course_credit = @credit WHERE id = @id",
						"@code", code->Trim(), "@title", title->Trim(), "@credit", credits, "@id", courseId);
					Database::ExecuteIn(conn, trans, "DELETE FROM programme_courses WHERE course_id = @id", "@id", courseId);
					Database::ExecuteIn(conn, trans, "DELETE FROM course_prerequisites WHERE course_id = @id", "@id", courseId);
				}
				for each (ProgrammeCourse^ place in placements) {
					Database::ExecuteIn(conn, trans,
						"INSERT INTO programme_courses (programme_id, course_id, level, semester, course_type) "
						"VALUES (@prog, @course, @level, @semester, @type)",
						"@prog", place->programmeId, "@course", courseId, "@level", place->level,
						"@semester", place->semester.ToString(), "@type", place->courseType);
				}
				for each (Course^ prereq in prerequisites) {
					Database::ExecuteIn(conn, trans,
						"INSERT INTO course_prerequisites (course_id, prerequisite_course_id) VALUES (@course, @prereq)",
						"@course", courseId, "@prereq", prereq->id);
				}
				trans->Commit();
				id = courseId;// only once everything is saved
			}
			catch (Exception^) {
				Database::Rollback(trans);
				throw;// the form shows the message
			}
			finally {
				conn->Close();
			}
		}

		// Removes the course with its placements and its own prerequisite list.
		// Fails with MySQL error 1451 (and puts everything back) if students registered for it,
		// it is allocated to a lecturer, or another course needs it as a prerequisite.
		void Delete()
		{
			MySqlConnection^ conn = gcnew MySqlConnection(Database::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				Database::ExecuteIn(conn, trans, "DELETE FROM programme_courses WHERE course_id = @id", "@id", id);
				Database::ExecuteIn(conn, trans, "DELETE FROM course_prerequisites WHERE course_id = @id", "@id", id);
				Database::ExecuteIn(conn, trans, "DELETE FROM courses WHERE id = @id", "@id", id);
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

		// The course with its placements and prerequisites. nullptr if the id doesn't exist.
		static Course^ Load(int courseId)
		{
			DataTable^ dt = Database::Query("SELECT id, course_code, course_title, course_credit FROM courses WHERE id = @id", "@id", courseId);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			Course^ c = FromRow(dt->Rows[0]);

			DataTable^ places = Database::Query(
				"SELECT pc.programme_id, p.programme_name, pc.level, pc.semester, pc.course_type "
				"FROM programme_courses pc JOIN programmes p ON p.id = pc.programme_id "
				"WHERE pc.course_id = @id ORDER BY p.programme_name, pc.level, pc.semester", "@id", courseId);
			for each (DataRow^ row in places->Rows) {
				c->placements->Add(gcnew ProgrammeCourse(Database::ToInt(row["programme_id"]), Database::ToText(row["programme_name"]),
					Database::ToInt(row["level"]), Database::ToInt(row["semester"]), Database::ToText(row["course_type"])));
			}

			DataTable^ prereqs = Database::Query(
				"SELECT pr.id, pr.course_code, pr.course_title, pr.course_credit "
				"FROM course_prerequisites cp JOIN courses pr ON pr.id = cp.prerequisite_course_id "
				"WHERE cp.course_id = @id ORDER BY pr.course_code", "@id", courseId);
			for each (DataRow^ row in prereqs->Rows) {
				c->prerequisites->Add(FromRow(row));
			}
			return c;
		}

	private:
		// Just the courses row, without the two lists
		static Course^ FromRow(DataRow^ row)
		{
			Course^ c = gcnew Course();
			c->id = Database::ToInt(row["id"]);
			c->code = Database::ToText(row["course_code"]);
			c->title = Database::ToText(row["course_title"]);
			c->credits = Database::ToInt(row["course_credit"]);
			return c;
		}
	};
}
