#pragma once
#include "user.h"
#include "frmCourses.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for frmDepartment
	/// </summary>
	public ref class frmDepartment : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";
		int departmentId = 0;
	public:
		User^ user = gcnew User();// the signed in lecturer
		frmDepartment(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		frmDepartment(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadDepartment();
			LoadDepartmentCourses();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmDepartment()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	protected:
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Button^ btnCourseView;
	private: System::Windows::Forms::PictureBox^ picHOD;

	private: System::Windows::Forms::Label^ lblHOD;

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
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->btnCourseView = (gcnew System::Windows::Forms::Button());
			this->picHOD = (gcnew System::Windows::Forms::PictureBox());
			this->lblHOD = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picHOD))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Location = System::Drawing::Point(59, 386);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(92, 25);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Courses";
			this->label1->Click += gcnew System::EventHandler(this, &frmDepartment::label1_Click);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(38, 47);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(91, 37);
			this->label2->TabIndex = 1;
			this->label2->Text = L"HOD";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(55, 483);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(0, 25);
			this->label3->TabIndex = 2;
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(60, 414);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->Size = System::Drawing::Size(897, 271);
			this->dataGridView1->TabIndex = 3;
			// 
			// btnCourseView
			// 
			this->btnCourseView->Location = System::Drawing::Point(782, 702);
			this->btnCourseView->Name = L"btnCourseView";
			this->btnCourseView->Size = System::Drawing::Size(175, 69);
			this->btnCourseView->TabIndex = 4;
			this->btnCourseView->Text = L"View Courses";
			this->btnCourseView->UseVisualStyleBackColor = true;
			// 
			// picHOD
			// 
			this->picHOD->Location = System::Drawing::Point(236, 12);
			this->picHOD->Name = L"picHOD";
			this->picHOD->Size = System::Drawing::Size(305, 276);
			this->picHOD->TabIndex = 5;
			this->picHOD->TabStop = false;
			this->picHOD->Click += gcnew System::EventHandler(this, &frmDepartment::picHOD_Click);
			// 
			// lblHOD
			// 
			this->lblHOD->AutoSize = true;
			this->lblHOD->Location = System::Drawing::Point(40, 122);
			this->lblHOD->Name = L"lblHOD";
			this->lblHOD->Size = System::Drawing::Size(70, 25);
			this->lblHOD->TabIndex = 6;
			this->lblHOD->Text = L"label4";
			this->lblHOD->Click += gcnew System::EventHandler(this, &frmDepartment::lblHOD_Click);
			// 
			// frmDepartment
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1123, 962);
			this->Controls->Add(this->lblHOD);
			this->Controls->Add(this->picHOD);
			this->Controls->Add(this->btnCourseView);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"frmDepartment";
			this->Text = L"frmDepartment";
			this->Load += gcnew System::EventHandler(this, &frmDepartment::frmDepartment_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picHOD))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void frmDepartment_Load(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void lblHOD_Click(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void picHOD_Click(System::Object^ sender, System::EventArgs^ e) {
}
	   void LoadDepartment() {//check later
		   try {
			   sqlConn->ConnectionString = ConnectionStr;
			   sqlConn->Open();
			   sqlCmd->Connection = sqlConn;
			   sqlCmd->Parameters->Clear();
			   sqlCmd->CommandText = "SELECT department.id, department.department_namedepartment.department_name, "
				   "CONCAT(IFNULL(hod.academic_title, ''), ' ', hod_user.first_name, ' ', hod_user.last_name) AS hod_name, "
				   "hod_user.profile_picture AS hod_picture FROM lecturers "
				   "JOIN department ON department.id = lecturers.department_id "
				   "LEFT JOIN lecturers AS hod ON hod.id = department.hod_lecturer_id "
				   "LEFT JOIN users AS hod_user ON hod_user.id = hod.user_id "
				   "WHERE lecturers.user_id = @id";
			   sqlCmd->Parameters->AddWithValue("@id", user->id);
			   sqlDR = sqlCmd->ExecuteReader();

			   if (sqlDR->Read()) {
				   departmentId = Convert::ToInt32(sqlDR["id"]);
				   this->Text = sqlDR["department_name"]->ToString();
				   String^ hodName = sqlDR["hod_name"]->ToString()->Trim();
				   if (hodName->Length == 0) {
					   lblHOD->Text = "Not set";
				   }
				   else {
					   lblHOD->Text = hodName;
					   picHOD->SizeMode = PictureBoxSizeMode::Zoom;// fit the whole picture in the box
					   picHOD->ImageLocation = User::PicturePath(sqlDR["hod_picture"]->ToString());
				   }

			   }
			   else {
				   MessageBox::Show("No department found for this lecturer");
			   }

			   // HOD is not in the sql yet, change when there is a head of department column
			   //lblHOD->Text = "Not set";

			   sqlDR->Close();
			   sqlConn->Close();
		   }
		   catch (Exception^ ex) {
			   MessageBox::Show("Loading Department Failed " + ex->Message);
			   sqlConn->Close();
		   }
	   }
	   // Loads the courses taught in this department's programmes into the grid
	   void LoadDepartmentCourses() {
		   try {
			   sqlConn->Open();
			   sqlCmd->Parameters->Clear();
			   // courses link to a department through programme_courses and programmes
			   sqlCmd->CommandText = "SELECT DISTINCT courses.course_code AS 'Course Code', "
				   "courses.course_title AS 'Course Title', courses.course_credit AS 'Credits' FROM courses "
				   "JOIN programme_courses ON programme_courses.course_id = courses.id "
				   "JOIN programmes ON programmes.id = programme_courses.programme_id "
				   "WHERE programmes.department_id = @dept ORDER BY courses.course_code";
			   sqlCmd->Parameters->AddWithValue("@dept", departmentId);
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
};
}
