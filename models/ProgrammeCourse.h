#pragma once
// ProgrammeCourse.h
// Where a course sits in one programme's curriculum: the level and semester it is
// taken in, and whether it is a Core, Elective or General course there.
// The same course can be placed in several programmes. Course saves these for itself.

namespace ICPFinal {

	using namespace System;

	public ref class ProgrammeCourse
	{
	public:
		property int programmeId;
		property String^ programmeName;   // for showing only
		property int level;               // 100 to 600
		property int semester;            // 1 or 2
		property String^ courseType;      // Core, Elective or General

		ProgrammeCourse()
		{
			programmeId = 0;
			programmeName = "";
			level = 100;
			semester = 1;
			courseType = "Core";
		}

		ProgrammeCourse(int programme, String^ programmeText, int levelNumber, int semesterNumber, String^ type)
		{
			programmeId = programme;
			programmeName = programmeText;
			level = levelNumber;
			semester = semesterNumber;
			courseType = type;
		}

		// Same programme, level and semester means the same placement
		bool SamePlaceAs(ProgrammeCourse^ other)
		{
			return programmeId == other->programmeId && level == other->level && semester == other->semester;
		}
	};
}
