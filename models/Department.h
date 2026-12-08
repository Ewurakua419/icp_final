#pragma once
// Department.h
// An academic department, e.g. Computer Science. It offers programmes, employs
// lecturers, and one of those lecturers can be its head (HOD).
#include "../database.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;

	public ref class Department
	{
	public:
		property int id;                  // 0 until saved
		property String^ name;
		property int hodLecturerId;       // lecturers.id of the head of department, 0 for none

		Department()
		{
			id = 0;
			name = "";
			hodLecturerId = 0;
		}

		// Returns nullptr when the department can be saved, otherwise the message to show
		String^ Validate()
		{
			if (String::IsNullOrWhiteSpace(name)) {
				return "Please enter the Department name";
			}
			if (Database::ToInt(Database::Scalar(
				"SELECT COUNT(*) FROM department WHERE department_name = @name AND id <> @id",
				"@name", name->Trim(), "@id", id)) > 0) {
				return id == 0 ? "Department already exists" : "Another department already has that name";
			}
			return nullptr;
		}

		// Inserts a new department (id 0) or updates this one
		void Save()
		{
			if (id == 0) {
				id = Database::Insert("INSERT INTO department (department_name, hod_lecturer_id) VALUES (@name, @hod)",
					"@name", name->Trim(), "@hod", Database::NullIfZero(hodLecturerId));
			}
			else {
				Database::Execute("UPDATE department SET department_name = @name, hod_lecturer_id = @hod WHERE id = @id",
					"@name", name->Trim(), "@hod", Database::NullIfZero(hodLecturerId), "@id", id);
			}
		}

		// Fails with MySQL error 1451 while programmes or lecturers still belong to the department
		void Delete()
		{
			Database::Execute("DELETE FROM department WHERE id = @id", "@id", id);
		}

		// nullptr if the id doesn't exist
		static Department^ Load(int departmentId)
		{
			DataTable^ dt = Database::Query(
				"SELECT id, department_name, hod_lecturer_id FROM department WHERE id = @id", "@id", departmentId);
			if (dt->Rows->Count == 0) {
				return nullptr;
			}
			DataRow^ row = dt->Rows[0];
			Department^ d = gcnew Department();
			d->id = Database::ToInt(row["id"]);
			d->name = Database::ToText(row["department_name"]);
			d->hodLecturerId = Database::ToInt(row["hod_lecturer_id"]);
			return d;
		}
	};
}
