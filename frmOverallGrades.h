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
	/// Summary for frmOverallGrades
	/// </summary>
	public ref class frmOverallGrades : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";
	public:
		User^ user = gcnew User();
		frmOverallGrades(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		// studentpage passes in the signed in student
		frmOverallGrades(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadGrades();
			CalculateGPA();// uses the rows LoadGrades put in sqlDT
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmOverallGrades()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btnCancel;
	protected:
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ lblCredits;
	private: System::Windows::Forms::Label^ lblGraded;
	private: System::Windows::Forms::Label^ lblGPA;
	private: System::Windows::Forms::Label^ label1;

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
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->lblCredits = (gcnew System::Windows::Forms::Label());
			this->lblGraded = (gcnew System::Windows::Forms::Label());
			this->lblGPA = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(865, 630);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(175, 69);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmOverallGrades::btnCancel_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(40, 160);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->Size = System::Drawing::Size(1000, 330);
			this->dataGridView1->TabIndex = 0;
			// 
			// lblCredits
			// 
			this->lblCredits->AutoSize = true;
			this->lblCredits->Location = System::Drawing::Point(40, 520);
			this->lblCredits->Name = L"lblCredits";
			this->lblCredits->Size = System::Drawing::Size(170, 25);
			this->lblCredits->TabIndex = 2;
			this->lblCredits->Text = L"Credits taken: 0";
			// 
			// lblGraded
			// 
			this->lblGraded->AutoSize = true;
			this->lblGraded->Location = System::Drawing::Point(40, 565);
			this->lblGraded->Name = L"lblGraded";
			this->lblGraded->Size = System::Drawing::Size(250, 25);
			this->lblGraded->TabIndex = 3;
			this->lblGraded->Text = L"Graded courses: 0 of 0";
			// 
			// lblGPA
			// 
			this->lblGPA->AutoSize = true;
			this->lblGPA->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblGPA->Location = System::Drawing::Point(40, 615);
			this->lblGPA->Name = L"lblGPA";
			this->lblGPA->Size = System::Drawing::Size(160, 44);
			this->lblGPA->TabIndex = 4;
			this->lblGPA->Text = L"GPA: -";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(380, 60);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(350, 55);
			this->label1->TabIndex = 5;
			this->label1->Text = L"Overall Grades";
			// 
			// frmOverallGrades
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1080, 760);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->lblCredits);
			this->Controls->Add(this->lblGraded);
			this->Controls->Add(this->lblGPA);
			this->Controls->Add(this->label1);
			this->Name = L"frmOverallGrades";
			this->Text = L"Overall Grades";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		// Loads every course the student is enrolled in, with the grade if there is one
		void LoadGrades() {
			try {
				sqlConn->ConnectionString = ConnectionStr;
				sqlConn->Open();
				sqlCmd->Connection = sqlConn;
				sqlCmd->Parameters->Clear();
				// LEFT JOIN so courses with no grade yet still show, IFNULL turns the empty values into a dash
				// grading_scale gives the grade point for each letter
				sqlCmd->CommandText = "SELECT courses.course_code AS 'Course Code', courses.course_title AS 'Course Title', "
					"courses.course_credit AS 'Credits', IFNULL(grades.score, '-') AS 'Score', "
					"IFNULL(grades.grade_letter, '-') AS 'Grade', IFNULL(grading_scale.grade_point, '-') AS 'Points' "
					"FROM enrollments "
					"JOIN students ON students.id = enrollments.student_id "
					"JOIN courses ON courses.id = enrollments.course_id "
					"JOIN academic_sessions ON academic_sessions.id = enrollments.session_id "
					"LEFT JOIN grades ON grades.enrollment_id = enrollments.id AND grades.is_published = 1 "// only grades the admin has published
					"LEFT JOIN grading_scale ON grading_scale.grade_letter = grades.grade_letter "
					"WHERE students.user_id = @id "
					"ORDER BY academic_sessions.start_date, enrollments.semester, courses.course_code";
				sqlCmd->Parameters->AddWithValue("@id", user->id);
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT->Load(sqlDR);
				sqlDR->Close();
				dataGridView1->DataSource = sqlDT;
				dataGridView1->Columns[1]->Width = 360;// course titles are long
				sqlConn->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Grades Failed " + ex->Message);
				sqlConn->Close();
			}
		}

		// GPA = (points x credits for each graded course) / (credits of the graded courses)
		// Courses with a dash have no grade yet, so they are left out
		void CalculateGPA() {
			double totalCredits = 0;
			double gradedCredits = 0;
			double totalPoints = 0;
			int graded = 0;

			for each (DataRow ^ row in sqlDT->Rows) {
				double credits = Convert::ToDouble(row["Credits"]);
				totalCredits += credits;
				String^ points = row["Points"]->ToString();
				if (points != "-") {
					// InvariantCulture reads the dot in 3.50 as a decimal point on any computer
					totalPoints += Double::Parse(points, System::Globalization::CultureInfo::InvariantCulture) * credits;
					gradedCredits += credits;
					graded++;
				}
			}

			lblCredits->Text = "Credits taken: " + totalCredits;
			lblGraded->Text = "Graded courses: " + graded + " of " + sqlDT->Rows->Count;
			if (gradedCredits == 0) {
				lblGPA->Text = "GPA: -";// no grades yet
			}
			else {
				lblGPA->Text = "GPA: " + (totalPoints / gradedCredits).ToString("0.00");
			}
		}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
};
}
