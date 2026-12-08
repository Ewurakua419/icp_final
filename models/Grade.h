#pragma once
// Grade.h
// The score a lecturer gave for one registration (enrollment), with its letter and
// grade point from the grading scale. Students only see a grade once the admin publishes it.
#include "../database.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace System::Collections::Generic;

	public ref class Grade
	{
	public:
		property int id;
		property int enrollmentId;
		property double score;            // 0 to 100
		property String^ letter;          // A, B+, B, ... E
		property double gradePoint;       // 4.00 for A down to 0.00 for E
		property bool isPublished;

		Grade()
		{
			id = 0;
			enrollmentId = 0;
			score = 0;
			letter = "";
			gradePoint = 0;
			isPublished = false;
		}

		// E (grade point 0) is the only failing grade
		bool IsPass()
		{
			return gradePoint > 0;
		}

		// The letter for a score from the grading_scale table, e.g. 82 gives "A".
		// Takes the highest band the score reaches, so 79.995 still gets B+.
		static String^ LetterFor(double score)
		{
			return Database::ToText(Database::Scalar(
				"SELECT grade_letter FROM grading_scale WHERE min_score <= @score ORDER BY min_score DESC LIMIT 1",
				"@score", score));
		}

		// Publishes (or unpublishes) many grades at once and returns how many changed.
		// graded_at = graded_at stops MySQL changing the time the grade was entered.
		static int SetPublished(List<int>^ gradeIds, bool publish)
		{
			if (gradeIds == nullptr || gradeIds->Count == 0) {
				return 0;
			}
			// the ids are whole numbers, so they are safe to put straight into the IN list
			System::Text::StringBuilder^ idList = gcnew System::Text::StringBuilder();
			for (int i = 0; i < gradeIds->Count; i++) {
				if (i > 0) {
					idList->Append(",");
				}
				idList->Append(gradeIds[i]);
			}
			return Database::Execute(
				"UPDATE grades SET is_published = @publish, graded_at = graded_at WHERE id IN (" + idList->ToString() + ")",
				"@publish", publish ? 1 : 0);
		}
	};
}
