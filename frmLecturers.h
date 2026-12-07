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
	/// Summary for frmLecturers
	/// </summary>
	public ref class frmLecturers : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";
	public:
		User^ user = gcnew User();
		frmLecturers(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		// studentpage passes in the signed in student
		frmLecturers(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadLecturers();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmLecturers()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btnCancel;
	protected:
	private: System::Windows::Forms::DataGridView^ dataGridView1;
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
			this->label1 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(865, 577);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(175, 69);
			this->btnCancel->TabIndex = 1;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmLecturers::btnCancel_Click);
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
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(400, 60);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(318, 55);
			this->label1->TabIndex = 2;
			this->label1->Text = L"My Lecturers";
			// 
			// frmLecturers
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1080, 700);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label1);
			this->Name = L"frmLecturers";
			this->Text = L"Lecturers";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		// Loads the lecturers teaching the courses this student is taking in the active session
		void LoadLecturers() {
			try {
				sqlConn->ConnectionString = ConnectionStr;
				sqlConn->Open();
				sqlCmd->Connection = sqlConn;
				sqlCmd->Parameters->Clear();
				// enrollments gives the student's courses, course_allocations gives who teaches each one
				// the users table is joined for the lecturer's name and email
				sqlCmd->CommandText = "SELECT DISTINCT "
					"CONCAT(IFNULL(lecturers.academic_title, ''), ' ', users.first_name, ' ', users.last_name) AS 'Lecturer', "
					"users.email AS 'Email', department.department_name AS 'Department', "
					"courses.course_code AS 'Course' FROM enrollments "
					"JOIN students ON students.id = enrollments.student_id "
					"JOIN courses ON courses.id = enrollments.course_id "
					"JOIN academic_sessions ON academic_sessions.id = enrollments.session_id "
					"JOIN course_allocations ON course_allocations.course_id = enrollments.course_id "
					"AND course_allocations.session_id = enrollments.session_id "
					"AND course_allocations.semester = enrollments.semester "
					"JOIN lecturers ON lecturers.id = course_allocations.lecturer_id "
					"JOIN users ON users.id = lecturers.user_id "
					"JOIN department ON department.id = lecturers.department_id "
					"WHERE students.user_id = @id AND academic_sessions.is_active = 1 "
					"ORDER BY courses.course_code";
				sqlCmd->Parameters->AddWithValue("@id", user->id);
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT->Load(sqlDR);
				sqlDR->Close();
				dataGridView1->DataSource = sqlDT;
				dataGridView1->Columns[0]->Width = 230;// lecturer names
				dataGridView1->Columns[1]->Width = 380;// emails are long
				dataGridView1->Columns[2]->Width = 220;
				sqlConn->Close();

				if (sqlDT->Rows->Count == 0) {
					MessageBox::Show("No lecturers yet, register for a course first");
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Lecturers Failed " + ex->Message);
				sqlConn->Close();
			}
		}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
};
}
