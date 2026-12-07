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
	/// Summary for frmCourses
	/// </summary>
	public ref class frmCourses : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;"
			"username=root; password=""; database=AcademicManagement";
	public:
		User^ user = gcnew User();
		frmCourses(void)//remove this later
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			//LoadCourses();
		}
		frmCourses(User^ u)
		{
			InitializeComponent();
			user = u;
			label1->Text = "My Courses";
			LoadLecturerCourses();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmCourses()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Button^ btnCancel;
	protected:

	protected:
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Label^ label3;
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
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(802, 577);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(175, 69);
			this->btnCancel->TabIndex = 8;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmCourses::btnCourseView_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(80, 208);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->Size = System::Drawing::Size(942, 352);
			this->dataGridView1->TabIndex = 7;
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(75, 277);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(0, 25);
			this->label3->TabIndex = 6;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(392, 93);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(211, 55);
			this->label1->TabIndex = 5;
			this->label1->Text = L"Courses";
			// 
			// frmCourses
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1080, 849);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label1);
			this->Name = L"frmCourses";
			this->Text = L"frmCourses";
			this->Load += gcnew System::EventHandler(this, &frmCourses::frmCourses_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		// Loads every course from the courses table into the grid
		void LoadCourses() {
			try {
				sqlConn->ConnectionString = ConnectionStr;
				sqlConn->Open();
				sqlCmd->Connection = sqlConn;
				// AS gives the grid columns readable headings
				sqlCmd->CommandText = "SELECT course_code AS 'Course Code', course_title AS 'Course Title', "
					"course_credit AS 'Credits' FROM courses ORDER BY course_code";
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT->Load(sqlDR);
				sqlDR->Close();
				dataGridView1->DataSource = sqlDT;
				dataGridView1->Columns[1]->Width = 400;// course titles are long
				sqlConn->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Courses Failed " + ex->Message);
				sqlConn->Close();
			}
		}

		// Loads only the courses this lecturer teaches into the grid
		void LoadLecturerCourses() {
			try {
				sqlConn->ConnectionString = ConnectionStr;
				sqlConn->Open();
				sqlCmd->Connection = sqlConn;
				sqlCmd->Parameters->Clear();
				// course_lecturers is the new table in sql/new_tables.sql, change if the sql changes
				sqlCmd->CommandText = "SELECT DISTINCT courses.course_code AS 'Course Code', "
					"courses.course_title AS 'Course Title', courses.course_credit AS 'Credits' FROM courses "
					"JOIN course_lecturers ON course_lecturers.course_id = courses.id "
					"JOIN lecturers ON lecturers.id = course_lecturers.lecturer_id "
					"WHERE lecturers.user_id = @id ORDER BY courses.course_code";
				sqlCmd->Parameters->AddWithValue("@id", user->id);
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT->Load(sqlDR);
				sqlDR->Close();
				dataGridView1->DataSource = sqlDT;
				dataGridView1->Columns[1]->Width = 400;// course titles are long
				sqlConn->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Courses Failed " + ex->Message);
				sqlConn->Close();
			}
		}
#pragma endregion
	private: System::Void btnCourseView_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();

	}
	private: System::Void frmCourses_Load(System::Object^ sender, System::EventArgs^ e) {
	}
};
}
