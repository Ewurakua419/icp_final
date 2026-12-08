#pragma once
// Transcript.h
// A student's academic record: every course they registered for with its grade, and
// the figures worked out from it - CGPA, credits, class of degree and whether they
// meet their programme's graduation requirements.
#include "Student.h"
#include "Programme.h"
#include "Enrollment.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;

	public ref class Transcript
	{
	public:
		property Student^ student;
		property List<Enrollment^>^ enrollments;  // oldest session first
		property bool publishedOnly;              // true when grades the admin hasn't published are left out

		Transcript()
		{
			student = nullptr;
			enrollments = gcnew List<Enrollment^>();
			publishedOnly = true;
		}

		// Loads a student's registrations with their grades.
		// onlyPublished leaves out unpublished grades (what students are allowed to see).
		// currentOnly keeps just the active session.
		static Transcript^ For(Student^ s, bool onlyPublished, bool currentOnly)
		{
			Transcript^ t = gcnew Transcript();
			t->student = s;
			t->publishedOnly = onlyPublished;
			// the letter is the one the lecturer saved, or worked out from the score if it is missing
			DataTable^ dt = Database::Query(
				"SELECT e.id, e.session_id, ses.session_name, e.semester, e.is_retake, "
				"c.id AS course_id, c.course_code, c.course_title, c.course_credit, "
				"IFNULL((SELECT pc.course_type FROM programme_courses pc WHERE pc.course_id = c.id "
				"AND pc.programme_id = @programme LIMIT 1), '') AS course_type, "
				"g.id AS grade_id, g.score, g.is_published, gs.grade_letter, gs.grade_point "
				"FROM enrollments e "
				"JOIN courses c ON c.id = e.course_id "
				"JOIN academic_sessions ses ON ses.id = e.session_id "
				"LEFT JOIN grades g ON g.enrollment_id = e.id AND (@published = 0 OR g.is_published = 1) "
				"LEFT JOIN grading_scale gs ON gs.grade_letter = COALESCE(g.grade_letter, "
				"(SELECT b.grade_letter FROM grading_scale b WHERE b.min_score <= g.score ORDER BY b.min_score DESC LIMIT 1)) "
				"WHERE e.student_id = @student AND (@current = 0 OR ses.is_active = 1) "
				"ORDER BY ses.start_date, ses.session_name, e.semester, c.course_code",
				"@programme", s->programmeId, "@published", onlyPublished ? 1 : 0,
				"@student", s->studentId, "@current", currentOnly ? 1 : 0);
			for each (DataRow^ row in dt->Rows) {
				Enrollment^ e = gcnew Enrollment();
				e->id = Database::ToInt(row["id"]);
				e->studentId = s->studentId;
				e->course->id = Database::ToInt(row["course_id"]);
				e->course->code = Database::ToText(row["course_code"]);
				e->course->title = Database::ToText(row["course_title"]);
				e->course->credits = Database::ToInt(row["course_credit"]);
				e->courseType = Database::ToText(row["course_type"]);
				e->sessionId = Database::ToInt(row["session_id"]);
				e->sessionName = Database::ToText(row["session_name"]);
				e->semester = Database::ToInt(row["semester"]);
				e->isRetake = Database::ToBool(row["is_retake"]);
				if (row["grade_id"] != DBNull::Value) {
					Grade^ g = gcnew Grade();
					g->id = Database::ToInt(row["grade_id"]);
					g->enrollmentId = e->id;
					g->score = Database::ToDouble(row["score"]);
					g->letter = Database::ToText(row["grade_letter"]);
					g->gradePoint = Database::ToDouble(row["grade_point"]);
					g->isPublished = Database::ToBool(row["is_published"]);
					e->grade = g;
				}
				t->enrollments->Add(e);
			}
			return t;
		}

		// How many registrations have a grade (that the student can see, if publishedOnly)
		int GradedCount()
		{
			int count = 0;
			for each (Enrollment^ e in enrollments) {
				if (e->IsGraded()) {
					count++;
				}
			}
			return count;
		}

		// Credits of every course registered for, graded or not
		int CreditsTaken()
		{
			int credits = 0;
			for each (Enrollment^ e in enrollments) {
				credits += e->course->credits;
			}
			return credits;
		}

		// Credits of the courses passed
		int CreditsEarned()
		{
			return CreditsEarned(nullptr);
		}

		// Credits of the passed courses of one type in the student's programme (Core, Elective
		// or General). nullptr counts every type.
		int CreditsEarned(String^ type)
		{
			int credits = 0;
			for each (Enrollment^ e in CountedAttempts()) {
				if (e->grade->IsPass() && (type == nullptr || String::Equals(e->courseType, type))) {
					credits += e->course->credits;
				}
			}
			return credits;
		}

		// Cumulative GPA = total quality points / total credits of the graded courses,
		// to 2 decimal places. A retake replaces the earlier attempt. 0 if nothing is graded.
		double CGPA()
		{
			double points = 0;
			int credits = 0;
			for each (Enrollment^ e in CountedAttempts()) {
				points += e->QualityPoints();
				credits += e->course->credits;
			}
			if (credits == 0) {
				return 0;
			}
			return Math::Round(points / credits, 2);
		}

		// Class of degree from the CGPA, "" while nothing is graded
		String^ DegreeClass()
		{
			if (GradedCount() == 0) {
				return "";
			}
			double cgpa = CGPA();
			if (cgpa >= 3.60) {
				return "First Class";
			}
			if (cgpa >= 3.00) {
				return "Second Class (Upper Division)";
			}
			if (cgpa >= 2.00) {
				return "Second Class (Lower Division)";
			}
			if (cgpa >= 1.50) {
				return "Third Class";
			}
			if (cgpa >= 1.00) {
				return "Pass";
			}
			return "Fail";
		}

		// Has the student done enough to graduate from the programme? The programme's
		// graduation requirements must be set first; until then nobody qualifies.
		bool MeetsRequirements(Programme^ programme)
		{
			if (programme == nullptr || !programme->hasRequirements) {
				return false;
			}
			return CreditsEarned() >= programme->minTotalCredits
				&& CreditsEarned("Core") >= programme->minCoreCredits
				&& CreditsEarned("Elective") >= programme->minElectiveCredits
				&& CGPA() >= programme->minCGPA;
		}

		// The rows for a grid or a printout: Course Code, Course Title, Session, Semester, Score, Grade.
		// Courses without a (visible) grade show a dash.
		DataTable^ ToTable()
		{
			DataTable^ dt = gcnew DataTable();
			dt->Columns->Add("Course Code");
			dt->Columns->Add("Course Title");
			dt->Columns->Add("Session");
			dt->Columns->Add("Semester");
			dt->Columns->Add("Score");
			dt->Columns->Add("Grade");
			for each (Enrollment^ e in enrollments) {
				String^ score = "-";
				String^ letter = "-";
				if (e->IsGraded()) {
					score = e->grade->score.ToString("0.00");
					letter = e->grade->letter;
				}
				dt->Rows->Add(e->course->code, e->course->title, e->sessionName, e->semester.ToString(), score, letter);
			}
			return dt;
		}

	private:
		// The attempt that counts for each course: the latest graded one, so a passed
		// retake replaces a fail. Later sessions come later in the list.
		List<Enrollment^>^ CountedAttempts()
		{
			Dictionary<int, Enrollment^>^ latest = gcnew Dictionary<int, Enrollment^>();
			for each (Enrollment^ e in enrollments) {
				if (e->IsGraded()) {
					latest[e->course->id] = e;
				}
			}
			return gcnew List<Enrollment^>(latest->Values);
		}
	};
}
