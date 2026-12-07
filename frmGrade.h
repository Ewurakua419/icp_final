#pragma once
#include "user.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for frmGrade
	/// </summary>
	public ref class frmGrade : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";
	private: System::Windows::Forms::ComboBox^ txtStudent;
	private: System::Windows::Forms::Button^ btnload;

	public:
		User^ user = gcnew User();
		frmGrade(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		frmGrade(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadCourses();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmGrade()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btnFind;
	protected:
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::ComboBox^ txtCourse;

	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::DataGridView^ dataGridView1;


	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::TextBox^ txtScore;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->txtCourse = (gcnew System::Windows::Forms::ComboBox());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->txtScore = (gcnew System::Windows::Forms::TextBox());
			this->txtStudent = (gcnew System::Windows::Forms::ComboBox());
			this->btnload = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// btnFind
			// 
			this->btnFind->Location = System::Drawing::Point(792, 726);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(148, 34);
			this->btnFind->TabIndex = 32;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmGrade::btnFind_Click);
			// 
			// txtFind
			// 
			this->txtFind->Location = System::Drawing::Point(487, 726);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(284, 31);
			this->txtFind->TabIndex = 31;
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(261, 732);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(140, 25);
			this->label6->TabIndex = 30;
			this->label6->Text = L"Find Student:";
			// 
			// txtCourse
			// 
			this->txtCourse->FormattingEnabled = true;
			this->txtCourse->Location = System::Drawing::Point(238, 112);
			this->txtCourse->Name = L"txtCourse";
			this->txtCourse->Size = System::Drawing::Size(674, 33);
			this->txtCourse->TabIndex = 28;
			this->txtCourse->SelectedIndexChanged += gcnew System::EventHandler(this, &frmGrade::txtDepartment_SelectedIndexChanged);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(764, 319);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(148, 51);
			this->btnCancel->TabIndex = 27;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmGrade::btnCancel_Click);
			// 
			// btnUpdate
			// 
			this->btnUpdate->Location = System::Drawing::Point(402, 319);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(148, 51);
			this->btnUpdate->TabIndex = 26;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmGrade::btnUpdate_Click);
			// 
			// btnDelete
			// 
			this->btnDelete->Location = System::Drawing::Point(584, 319);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(148, 51);
			this->btnDelete->TabIndex = 25;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmGrade::btnDelete_Click);
			// 
			// btnSave
			// 
			this->btnSave->Location = System::Drawing::Point(182, 319);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(148, 51);
			this->btnSave->TabIndex = 24;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmGrade::btnSave_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(172, 389);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->Size = System::Drawing::Size(866, 323);
			this->dataGridView1->TabIndex = 23;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(200, 285);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(0, 25);
			this->label5->TabIndex = 21;
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(25, 260);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(71, 25);
			this->label4->TabIndex = 20;
			this->label4->Text = L"Grade";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(25, 197);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(86, 25);
			this->label3->TabIndex = 19;
			this->label3->Text = L"Student";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(25, 120);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(81, 25);
			this->label2->TabIndex = 18;
			this->label2->Text = L"Course";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.125F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(287, 9);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(163, 51);
			this->label1->TabIndex = 17;
			this->label1->Text = L"Grades";
			// 
			// txtScore
			// 
			this->txtScore->Location = System::Drawing::Point(238, 254);
			this->txtScore->Name = L"txtScore";
			this->txtScore->Size = System::Drawing::Size(171, 31);
			this->txtScore->TabIndex = 33;
			// 
			// txtStudent
			// 
			this->txtStudent->FormattingEnabled = true;
			this->txtStudent->Location = System::Drawing::Point(238, 189);
			this->txtStudent->Name = L"txtStudent";
			this->txtStudent->Size = System::Drawing::Size(674, 33);
			this->txtStudent->TabIndex = 34;
			// 
			// btnload
			// 
			this->btnload->Location = System::Drawing::Point(918, 107);
			this->btnload->Name = L"btnload";
			this->btnload->Size = System::Drawing::Size(148, 51);
			this->btnload->TabIndex = 35;
			this->btnload->Text = L"Load";
			this->btnload->UseVisualStyleBackColor = true;
			this->btnload->Click += gcnew System::EventHandler(this, &frmGrade::btnload_Click);
			// 
			// frmGrade
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1063, 768);
			this->Controls->Add(this->btnload);
			this->Controls->Add(this->txtStudent);
			this->Controls->Add(this->txtScore);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->txtCourse);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"frmGrade";
			this->Text = L"frmGrade";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	// Fills the Course box with the courses this lecturer teaches
	void LoadCourses() {
		try {
			sqlConn->ConnectionString = ConnectionStr;
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->Parameters->Clear();
			// course_lecturers is the new table in sql/new_tables.sql, change if the sql changes
			sqlCmd->CommandText = "SELECT DISTINCT courses.course_code FROM courses "
				"JOIN course_lecturers ON course_lecturers.course_id = courses.id "
				"JOIN lecturers ON lecturers.id = course_lecturers.lecturer_id "
				"WHERE lecturers.user_id = @id ORDER BY courses.course_code";
			sqlCmd->Parameters->AddWithValue("@id", user->id);
			sqlDR = sqlCmd->ExecuteReader();
			txtCourse->Items->Clear();
			while (sqlDR->Read())
			{
				txtCourse->Items->Add(sqlDR["course_code"]->ToString());
			}
			sqlDR->Close();
			sqlConn->Close();
		}
		catch (Exception^ ex) {
			MessageBox::Show("Loading Courses Failed " + ex->Message);
			sqlConn->Close();
		}
	}

	// Loads the students registered for the picked course
	void LoadGrades(String^ find) {
		try {
			sqlConn->Open();
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT students.index_number AS 'Index Number', "
				"CONCAT(users.first_name, ' ', users.last_name) AS 'Name', "
				"course_registrations.score AS 'Score', course_registrations.grade_letter AS 'Grade' "
				"FROM course_registrations "
				"JOIN students ON students.id = course_registrations.student_id "
				"JOIN users ON users.id = students.user_id "
				"JOIN courses ON courses.id = course_registrations.course_id "
				"WHERE courses.course_code = @code AND (students.index_number LIKE @find "
				"OR users.first_name LIKE @find OR users.last_name LIKE @find) "
				"ORDER BY students.index_number";
			sqlCmd->Parameters->AddWithValue("@code", txtCourse->Text);
			sqlCmd->Parameters->AddWithValue("@find", "%" + find + "%");// % matches anything around it
			sqlDR = sqlCmd->ExecuteReader();
			sqlDT = gcnew DataTable();// new table so old rows are cleared
			sqlDT->Load(sqlDR);
			sqlDR->Close();
			dataGridView1->DataSource = sqlDT;
			sqlConn->Close();
		}
		catch (Exception^ ex) {
			MessageBox::Show("Loading Grades Failed " + ex->Message);
			sqlConn->Close();
		}
	}
	void LoadStudents(String^ find) {
		try {
			sqlConn->Open();
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "SELECT students.index_number AS 'Index Number', "
				"CONCAT(users.first_name, ' ', users.last_name) AS 'Name', "
				"course_registrations.score AS 'Score', course_registrations.grade_letter AS 'Grade' "
				"FROM course_registrations "
				"JOIN students ON students.id = course_registrations.student_id "
				"JOIN users ON users.id = students.user_id "
				"JOIN courses ON courses.id = course_registrations.course_id "
				"WHERE courses.course_code = @code AND (students.index_number LIKE @find "
				"OR users.first_name LIKE @find OR users.last_name LIKE @find) "
				"ORDER BY students.index_number";
			sqlCmd->Parameters->AddWithValue("@code", txtCourse->Text);
			sqlCmd->Parameters->AddWithValue("@find", "%" + find + "%");// % matches anything around it
			sqlDR = sqlCmd->ExecuteReader();
			sqlDT->Load(sqlDR);
			sqlDR->Close();
			txtStudent->DataSource = sqlDT;
			sqlConn->Close();
		}
		catch (Exception^ ex) {
			MessageBox::Show("Loading Grades Failed " + ex->Message);
			sqlConn->Close();
		}
	}
	void SaveGrade() {
		String^ course = txtCourse->Text;
		String^ index = txtStudent->Text->Trim();
		double score = 0;

		// Check the inputs
		bool isValid = true;
		if (course->Length == 0) {
			MessageBox::Show("Please select a course");
			isValid = false;
		}
		if (index->Length == 0) {
			MessageBox::Show("Please enter the student's index number");
			isValid = false;
		}
		if (!Double::TryParse(txtScore->Text->Trim(), score) || score < 0 || score > 100) {
			MessageBox::Show("Please enter a score between 0 and 100");
			isValid = false;
		}

		if (isValid) {
			// Data is valid, now update the student's registration for this course
			try {
				sqlConn->Open();
				sqlCmd->Parameters->Clear();
				sqlCmd->CommandText = "UPDATE course_registrations "
					"JOIN students ON students.id = course_registrations.student_id "
					"JOIN courses ON courses.id = course_registrations.course_id "
					"SET course_registrations.score = @score, course_registrations.grade_letter = "
					"(SELECT grade_letter FROM grading_scale WHERE @score BETWEEN min_score AND max_score LIMIT 1) "
					"WHERE students.index_number = @index AND courses.course_code = @code";
				sqlCmd->Parameters->AddWithValue("@score", score);
				sqlCmd->Parameters->AddWithValue("@index", index);
				sqlCmd->Parameters->AddWithValue("@code", course);
				int rows = sqlCmd->ExecuteNonQuery();
				sqlConn->Close();

				if (rows == 0) {
					MessageBox::Show("This student is not registered for " + course);// no registration row to update
				}
				else {
					MessageBox::Show("Grade saved");
					LoadGrades("");
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Saving Grade Failed " + ex->Message);
				sqlConn->Close();
			}
		}
	}

	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ course = txtCourse->Text;
		String^ index = txtStudent->Text->Trim();
		double score = 0;

		// Check the inputs
		bool isValid = true;
		if (course->Length == 0) {
			MessageBox::Show("Please select a course");
			isValid = false;
		}
		if (index->Length == 0) {
			MessageBox::Show("Please enter the student's index number");
			isValid = false;
		}
		if (!Double::TryParse(txtScore->Text->Trim(), score) || score < 0 || score > 100) {
			MessageBox::Show("Please enter a score between 0 and 100");
			isValid = false;
		}

		if (isValid) {
			// Data is valid, now update the student's registration for this course
			try {
				sqlConn->Open();
				sqlCmd->Parameters->Clear();
				sqlCmd->CommandText = "UPDATE course_registrations "
					"JOIN students ON students.id = course_registrations.student_id "
					"JOIN courses ON courses.id = course_registrations.course_id "
					"SET course_registrations.score = @score, course_registrations.grade_letter = "
					"(SELECT grade_letter FROM grading_scale WHERE @score BETWEEN min_score AND max_score LIMIT 1) "
					"WHERE students.index_number = @index AND courses.course_code = @code";
				sqlCmd->Parameters->AddWithValue("@score", score);
				sqlCmd->Parameters->AddWithValue("@index", index);
				sqlCmd->Parameters->AddWithValue("@code", course);
				int rows = sqlCmd->ExecuteNonQuery();
				sqlConn->Close();

				if (rows == 0) {
					MessageBox::Show("This student is not registered for " + course);// no registration row to update
				}
				else {
					MessageBox::Show("Grade saved");
					LoadGrades("");
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Saving Grade Failed " + ex->Message);
				sqlConn->Close();
			}
	}
};
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ course = txtCourse->Text;
	String^ index = txtStudent->Text->Trim();
	double^ score = 0.0;
	try {

		score = Double::Parse(txtScore->Text->Trim());
	}
	catch (FormatException^) {
		MessageBox::Show("Please enter a valid score");
		return;
	}
	try {
		sqlConn->Open();
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText = "Insert into course_registrations "
			"JOIN students ON students.id = course_registrations.student_id "
			"JOIN courses ON courses.id = course_registrations.course_id "
			"SET course_registrations.score = @score, course_registrations.grade_letter = "
			"(SELECT grade_letter FROM grading_scale WHERE @score BETWEEN min_score AND max_score LIMIT 1) "
			"WHERE students.index_number = @index AND courses.course_code = @code";
		sqlCmd->Parameters->AddWithValue("@score", score);
		sqlCmd->Parameters->AddWithValue("@index", index);
		sqlCmd->Parameters->AddWithValue("@code", course);
		int rows = sqlCmd->ExecuteNonQuery();
		sqlConn->Close();

		if (rows == 0) {
			MessageBox::Show("This student is not registered for " + course);// no registration row to update
		}
		else {
			MessageBox::Show("Grade saved");
			LoadGrades("");
		}
	}
	catch (Exception^ ex) {
		MessageBox::Show("Saving Grade Failed " + ex->Message);
		sqlConn->Close();
	}
}

private: System::Void txtDepartment_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void btnload_Click(System::Object^ sender, System::EventArgs^ e) {
	
	try {
		sqlConn->Open();
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText = "SELECT CONCAT(users.first_name, ' ', users.last_name) as full_name "
			"FROM course_registrations "
			"JOIN students ON students.id = course_registrations.student_id "
			"JOIN users ON users.id = students.user_id "
			"JOIN courses ON courses.id = course_registrations.course_id "
			"WHERE courses.course_code = @code "
			"ORDER BY students.index_number";
		sqlCmd->Parameters->AddWithValue("@code", txtCourse->Text);
		sqlDR = sqlCmd->ExecuteReader();
		sqlDT->Load(sqlDR);
		txtStudent->Items->Clear();
		while (sqlDR->Read())
		{
			txtStudent->Items->Add(sqlDR["full_name"]->ToString());
		}
		sqlDR->Close();
		sqlConn->Close();
	}
	catch (Exception^ ex) {
		MessageBox::Show("Loading Students Failed " + ex->Message);
		sqlConn->Close();
	}
}
private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ index = txtStudent->Text->Trim();
	if (index->Length == 0 || txtCourse->Text->Length == 0) {
		MessageBox::Show("Please select a course and a student");
		return;
	}
	if (MessageBox::Show("Clear the grade for " + index + "?", "Delete Grade",
		MessageBoxButtons::YesNo) == System::Windows::Forms::DialogResult::Yes) {
		try {
			sqlConn->Open();
			sqlCmd->Parameters->Clear();
			sqlCmd->CommandText = "UPDATE course_registrations "
				"JOIN students ON students.id = course_registrations.student_id "
				"JOIN courses ON courses.id = course_registrations.course_id "
				"SET course_registrations.score = NULL, course_registrations.grade_letter = NULL "
				"WHERE students.index_number = @index AND courses.course_code = @code";
			sqlCmd->Parameters->AddWithValue("@index", index);
			sqlCmd->Parameters->AddWithValue("@code", txtCourse->Text);
			sqlCmd->ExecuteNonQuery();
			sqlConn->Close();
			txtStudent->Text = "";
			txtScore->Text = "";
			LoadGrades("");
		}
		catch (Exception^ ex) {
			MessageBox::Show("Deleting Grade Failed " + ex->Message);
			sqlConn->Close();
		}
	}
}
private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
	if (txtCourse->Text->Length == 0) {
		MessageBox::Show("Please select a course first");
	}
	else {
		LoadGrades(txtFind->Text->Trim());
	}
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
};
