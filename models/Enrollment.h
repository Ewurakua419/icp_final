#pragma once
// Enrollment.h
// One course a student registered for in a session and semester, with its grade once
// there is one. Students register through Student::RegisterForCourse, and
// Transcript::For loads a student's enrollments.
#include "Course.h"
#include "Grade.h"

namespace ICPFinal {

	using namespace System;

	public ref class Enrollment
	{
	public:
		property int id;
		property int studentId;
		property Course^ course;          // id, code, title and credits
		property String^ courseType;      // Core, Elective or General in the student's programme, "" if not in it
		property int sessionId;
		property String^ sessionName;
		property int semester;            // 1 or 2
		property bool isRetake;           // the student took this course before
		property Grade^ grade;            // nullptr until graded (or until published, when only published grades are loaded)

		Enrollment()
		{
			id = 0;
			studentId = 0;
			course = gcnew Course();
			courseType = "";
			sessionId = 0;
			sessionName = "";
			semester = 1;
			isRetake = false;
			grade = nullptr;
		}

		bool IsGraded()
		{
			return grade != nullptr;
		}

		// grade point x credits, what the CGPA adds up
		double QualityPoints()
		{
			if (!IsGraded()) {
				return 0;
			}
			return grade->gradePoint * course->credits;
		}
	};
}
