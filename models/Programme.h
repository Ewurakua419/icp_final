#pragma once
// Programme.h
// A degree programme, e.g. BSc Computer Science, run by one department.
// It also carries the programme's graduation requirements (minimum credits and CGPA),
// which the transcript checks before a student can graduate.
#include "../database.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;

	public ref class Programme
	{
	public:
		property int id;                  // 0 until saved
		property int departmentId;
		property String^ departmentName;  // for showing only, saved through departmentId
		property String^ name;
		property String^ type;            // BSc, BA, MSc, ...
		property int normalYears;         // normal length of the programme
		property int maxYears;            // after this a student is timed out

		// Graduation requirements (graduation_requirements table). hasRequirements stays
		// false until they have been set for this programme.
		property bool hasRequirements;
		property int minTotalCredits;
		property int minCoreCredits;
		property int minElectiveCredits;
		property double minCGPA;

		Programme()
		{
			id = 0;
			departmentId = 0;
			departmentName = "";
			name = "";
			type = "";
			normalYears = 4;
			maxYears = 6;
			hasRequirements = false;
			minTotalCredits = 0;
			minCoreCredits = 0;
			minElectiveCredits = 0;
			minCGPA = 1.0;
		}

		// Returns nullptr when the programme can be saved, otherwise the message to show
		String^ Validate()
		{
			if (departmentId == 0) {
				return "Please select a Department";
			}
			if (String::IsNullOrWhiteSpace(name)) {
				return "Please enter the Programme name";
			}
			if (String::IsNullOrWhiteSpace(type)) {
				return "Please enter the Programme type, e.g. BSc";
			}
			if (normalYears < 1) {
				return "The normal duration must be at least 1 year";
			}
			if (maxYears < normalYears) {
				return "The maximum duration can't be shorter than the normal duration";
			}
			if (Database::ToInt(Database::Scalar(
				"SELECT COUNT(*) FROM programmes WHERE department_id = @dept AND programme_name = @name AND id <> @id",
				"@dept", departmentId, "@name", name->Trim(), "@id", id)) > 0) {
				return "That department already has a programme with this name";
			}
			return nullptr;
		}

		// Inserts a new programme (id 0) or updates this one. The graduation requirements
		// are saved separately with SaveRequirements.
		void Save()
		{
			if (id == 0) {
				id = Database::Insert(
					"INSERT INTO programmes (department_id, programme_name, programme_type, normal_duration_years, max_duration_years) "
					"VALUES (@dept, @name, @type, @normal, @max)",
					"@dept", departmentId, "@name", name->Trim(), "@type", type->Trim(),
					"@normal", normalYears, "@max", maxYears);
			}
			else {
				Database::Execute(
					"UPDATE programmes SET department_id = @dept, programme_name = @name, programme_type = @type, "
					"normal_duration_years = @normal, max_duration_years = @max WHERE id = @id",
					"@dept", departmentId, "@name", name->Trim(), "@type", type->Trim(),
					"@normal", normalYears, "@max", maxYears, "@id", id);
			}
		}

		// Saves the graduation requirements (one row per programme, added or replaced)
		void SaveRequirements()
		{
			Database::Execute(
				"INSERT INTO graduation_requirements (programme_id, min_total_credits, min_core_credits, min_elective_credits, min_cgpa) "
				"VALUES (@prog, @total, @core, @elective, @cgpa) "
				"ON DUPLICATE KEY UPDATE min_total_credits = VALUES(min_total_credits), min_core_credits = VALUES(min_core_credits), "
				"min_elective_credits = VALUES(min_elective_credits), min_cgpa = VALUES(min_cgpa)",
				"@prog", id, "@total", minTotalCredits, "@core", minCoreCredits,
				"@elective", minElectiveCredits, "@cgpa", minCGPA);
			hasRequirements = true;
		}

		// Its course placements and graduation requirements go with it (ON DELETE CASCADE).
		// Fails with MySQL error 1451 while students are on the programme.
		void Delete()
		{
			Database::Execute("DELETE FROM programmes WHERE id = @id", "@id", id);
		}

		// nullptr if the id doesn't exist
		static Programme^ Load(int programmeId)
		{
			DataTable^ dt = Database::Query(
				"SELECT p.id, p.department_id, d.department_name, p.programme_name, p.programme_type, "
				"p.normal_duration_years, p.max_duration_years, gr.id AS requirements_id, "
				"gr.min_total_credits, gr.min_core_credits, gr.min_elective_credits, gr.min_cgpa "
				"FROM programmes p JOIN department d ON d.id = p.department_id "
				"LEFT JOIN graduation_requirements gr ON gr.programme_id = p.id "
				"WHERE p.id = @id", "@id", programmeId);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			DataRow^ row = dt->Rows[0];
			Programme^ p = gcnew Programme();
			p->id = Database::ToInt(row["id"]);
			p->departmentId = Database::ToInt(row["department_id"]);
			p->departmentName = Database::ToText(row["department_name"]);
			p->name = Database::ToText(row["programme_name"]);
			p->type = Database::ToText(row["programme_type"]);
			p->normalYears = Database::ToInt(row["normal_duration_years"]);
			p->maxYears = Database::ToInt(row["max_duration_years"]);
			p->hasRequirements = row["requirements_id"] != DBNull::Value;
			if (p->hasRequirements) {
				p->minTotalCredits = Database::ToInt(row["min_total_credits"]);
				p->minCoreCredits = Database::ToInt(row["min_core_credits"]);
				p->minElectiveCredits = Database::ToInt(row["min_elective_credits"]);
				p->minCGPA = Database::ToDouble(row["min_cgpa"]);
			}
			return p;
		}
	};
}
