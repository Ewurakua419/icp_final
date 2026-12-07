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
	/// Summary for frmstudentCourse
	/// </summary>
	public ref class frmstudentCourse : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";

	public:
		User^ user = gcnew User();

		frmstudentCourse(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		frmstudentCourse(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadProgrammes();
			LoadStudentDefaults();// picking the programme and level also loads the grid
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmstudentCourse()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	protected:
	private: System::Windows::Forms::Button^ btnFind;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::TextBox^ txtCourseTitle;
	private: System::Windows::Forms::TextBox^ txtCourseCode;
	private: System::Windows::Forms::ComboBox^ txtCourseCredit;
	private: System::Windows::Forms::ComboBox^ txtLevel;
	private: System::Windows::Forms::ComboBox^ txtSemester;
	private: System::Windows::Forms::ComboBox^ txtProgramme;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ Programme;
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
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->txtCourseTitle = (gcnew System::Windows::Forms::TextBox());
			this->txtCourseCode = (gcnew System::Windows::Forms::TextBox());
			this->txtCourseCredit = (gcnew System::Windows::Forms::ComboBox());
			this->txtLevel = (gcnew System::Windows::Forms::ComboBox());
			this->txtSemester = (gcnew System::Windows::Forms::ComboBox());
			this->txtProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->Programme = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(77, 607);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->Size = System::Drawing::Size(994, 308);
			this->dataGridView1->TabIndex = 41;
			this->dataGridView1->CellContentClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmstudentCourse::dataGridView1_CellContentClick);
			// 
			// btnFind
			// 
			this->btnFind->Location = System::Drawing::Point(1108, 943);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(120, 48);
			this->btnFind->TabIndex = 40;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmstudentCourse::btnFind_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(928, 520);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(120, 48);
			this->btnCancel->TabIndex = 39;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmstudentCourse::btnCancel_Click);
			// 
			// btnSave
			// 
			this->btnSave->Location = System::Drawing::Point(761, 520);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(120, 48);
			this->btnSave->TabIndex = 36;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmstudentCourse::btnSave_Click);
			// 
			// txtFind
			// 
			this->txtFind->Location = System::Drawing::Point(779, 952);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(301, 31);
			this->txtFind->TabIndex = 35;
			// 
			// txtCourseTitle
			// 
			this->txtCourseTitle->Location = System::Drawing::Point(192, 398);
			this->txtCourseTitle->Name = L"txtCourseTitle";
			this->txtCourseTitle->Size = System::Drawing::Size(599, 31);
			this->txtCourseTitle->TabIndex = 34;
			// 
			// txtCourseCode
			// 
			this->txtCourseCode->Location = System::Drawing::Point(190, 354);
			this->txtCourseCode->Name = L"txtCourseCode";
			this->txtCourseCode->Size = System::Drawing::Size(301, 31);
			this->txtCourseCode->TabIndex = 33;
			// 
			// txtCourseCredit
			// 
			this->txtCourseCredit->FormattingEnabled = true;
			this->txtCourseCredit->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"1", L"2", L"3", L"4" });
			this->txtCourseCredit->Location = System::Drawing::Point(190, 441);
			this->txtCourseCredit->Name = L"txtCourseCredit";
			this->txtCourseCredit->Size = System::Drawing::Size(302, 33);
			this->txtCourseCredit->TabIndex = 32;
			// 
			// txtLevel
			// 
			this->txtLevel->FormattingEnabled = true;
			this->txtLevel->Items->AddRange(gcnew cli::array< System::Object^  >(7) {
				L"100", L"200", L"300", L"400", L"500", L"600",
					L"700"
			});
			this->txtLevel->Location = System::Drawing::Point(190, 204);
			this->txtLevel->Name = L"txtLevel";
			this->txtLevel->Size = System::Drawing::Size(302, 33);
			this->txtLevel->TabIndex = 31;
			this->txtLevel->SelectedIndexChanged += gcnew System::EventHandler(this, &frmstudentCourse::filter_Changed);
			// 
			// txtSemester
			// 
			this->txtSemester->FormattingEnabled = true;
			this->txtSemester->Items->AddRange(gcnew cli::array< System::Object^  >(4) { L"1", L"2", L"Summer", L"IAP" });
			this->txtSemester->Location = System::Drawing::Point(190, 268);
			this->txtSemester->Name = L"txtSemester";
			this->txtSemester->Size = System::Drawing::Size(302, 33);
			this->txtSemester->TabIndex = 30;
			// 
			// txtProgramme
			// 
			this->txtProgramme->FormattingEnabled = true;
			this->txtProgramme->Location = System::Drawing::Point(190, 140);
			this->txtProgramme->Name = L"txtProgramme";
			this->txtProgramme->Size = System::Drawing::Size(524, 33);
			this->txtProgramme->TabIndex = 29;

			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(563, 952);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(182, 25);
			this->label8->TabIndex = 28;
			this->label8->Text = L"Find Programme: ";
			this->txtProgramme->SelectedIndexChanged += gcnew System::EventHandler(this, &frmstudentCourse::filter_Changed);
			
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(19, 441);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(150, 25);
			this->label7->TabIndex = 27;
			this->label7->Text = L"Course Credit:";
			// 
			// label6
			// 
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(19, 398);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(134, 25);
			this->label6->TabIndex = 26;
			this->label6->Text = L"Course Title:";
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(25, 354);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(144, 25);
			this->label5->TabIndex = 25;
			this->label5->Text = L"Course Code:";
			// 
			// label4
			// 
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(25, 268);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(109, 25);
			this->label4->TabIndex = 24;
			this->label4->Text = L"Semester:";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(34, 207);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(70, 25);
			this->label3->TabIndex = 23;
			this->label3->Text = L"Level:";
			// 
			// Programme
			// 
			this->Programme->AutoSize = true;
			this->Programme->Location = System::Drawing::Point(25, 148);
			this->Programme->Name = L"Programme";
			this->Programme->Size = System::Drawing::Size(128, 25);
			this->Programme->TabIndex = 22;
			this->Programme->Text = L"Programme:";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.125F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(324, 69);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(427, 51);
			this->label1->TabIndex = 21;
			this->label1->Text = L"Register For Course";
			// 
			// frmstudentCourse
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1263, 1254);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->txtCourseTitle);
			this->Controls->Add(this->txtCourseCode);
			this->Controls->Add(this->txtCourseCredit);
			this->Controls->Add(this->txtLevel);
			this->Controls->Add(this->txtSemester);
			this->Controls->Add(this->txtProgramme);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->Programme);
			this->Controls->Add(this->label1);
			this->Name = L"frmstudentCourse";
			this->Text = L"frmstudentCourse";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		void LoadProgrammes() {
			try {
				sqlConn->ConnectionString = ConnectionStr;
				sqlConn->Open();
				sqlCmd->Connection = sqlConn;
				sqlCmd->Parameters->Clear();
				sqlCmd->CommandText = "SELECT programme_name FROM programmes ORDER BY programme_name";
				sqlDR = sqlCmd->ExecuteReader();
				txtProgramme->Items->Clear();
				while (sqlDR->Read())
				{
					txtProgramme->Items->Add(sqlDR["programme_name"]->ToString());
				}
				sqlDR->Close();
				sqlConn->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Programmes Failed " + ex->Message);
				sqlConn->Close();
			}
		}
		void LoadStudentDefaults() {
			String^ programme = "";
			String^ level = "";
			try {
				sqlConn->Open();
				sqlCmd->Parameters->Clear();
				sqlCmd->CommandText = "SELECT programmes.programme_name, students.current_level FROM students "
					"JOIN programmes ON programmes.id = students.programme_id "
					"WHERE students.user_id = @id";
				sqlCmd->Parameters->AddWithValue("@id", user->id);
				sqlDR = sqlCmd->ExecuteReader();
				if (sqlDR->Read()) {
					programme = sqlDR["programme_name"]->ToString();
					level = sqlDR["current_level"]->ToString();
				}
				sqlDR->Close();
				sqlConn->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Student Failed " + ex->Message);
				sqlConn->Close();
			}
			// Setting the boxes after the connection is closed, because each change reloads the grid
			txtSemester->Text = "1";
			txtLevel->Text = level;
			txtProgramme->Text = programme;
		}
		// Loads the courses for the picked programme, level and semester into the grid
		void LoadProgrammeCourses() {
			if (txtProgramme->Text->Length == 0 || txtLevel->Text->Length == 0 || txtSemester->Text->Length == 0) {
				MessageBox::Show("Please enter the details on Programme, Level and Semester");
				return;// wait until all three are picked
			}
			try {
				sqlConn->Open();
				sqlCmd->Parameters->Clear();
				sqlCmd->CommandText = "SELECT courses.course_code AS 'Course Code', courses.course_title AS 'Course Title', "
					"courses.course_credit AS 'Credits', programme_courses.course_type AS 'Type' FROM programme_courses "
					"JOIN courses ON courses.id = programme_courses.course_id "
					"JOIN programmes ON programmes.id = programme_courses.programme_id "
					"WHERE programmes.programme_name = @programme AND programme_courses.level = @level "
					"AND programme_courses.semester = @semester ORDER BY courses.course_code";
				sqlCmd->Parameters->AddWithValue("@programme", txtProgramme->Text);
				sqlCmd->Parameters->AddWithValue("@level", txtLevel->Text);
				sqlCmd->Parameters->AddWithValue("@semester", txtSemester->Text);
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT = gcnew DataTable();// new table so old rows are cleared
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


	private: System::Void dataGridView1_CellContentClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex >= 0) {
			txtCourseCode->Text = dataGridView1->Rows[e->RowIndex]->Cells[0]->Value->ToString();
			txtCourseTitle->Text = dataGridView1->Rows[e->RowIndex]->Cells[1]->Value->ToString();
			txtCourseCredit->Text = dataGridView1->Rows[e->RowIndex]->Cells[2]->Value->ToString();
		}
	}

     private: System::Void filter_Changed(System::Object^ sender, System::EventArgs^ e) {
			   if (txtProgramme->Text->Length > 0 && txtLevel->Text->Length > 0 && txtSemester->Text->Length > 0) {
				   LoadProgrammeCourses();
			   }
		   }
	
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ code = txtCourseCode->Text->Trim();
	String^ semester = txtSemester->Text;

	// Check the inputs
	bool isValid = true;
	if (code->Length == 0) {
		MessageBox::Show("Please pick a course from the list");
		isValid = false;
	}
	if (semester != "1" && semester != "2") {
		MessageBox::Show("Please pick semester 1 or 2");// the sql only has semesters 1 and 2
		isValid = false;
	}

	if (isValid) {
		// Data is valid, now insert the registration
		try {
			sqlConn->Open();
			sqlCmd->Parameters->Clear();
			// The admin has to clear the student for this session first (Administration > Student Clearance)
			// -1 = registration is not open, 0 = not cleared, 1 = cleared
			sqlCmd->CommandText = "SELECT IFNULL(MAX(IFNULL(student_clearances.cleared_for_registration, 0)), -1) "
				"FROM academic_sessions "
				"JOIN students ON students.user_id = @id "
				"LEFT JOIN student_clearances ON student_clearances.session_id = academic_sessions.id "
				"AND student_clearances.student_id = students.id "
				"WHERE academic_sessions.is_active = 1 AND academic_sessions.registration_open = 1";
			sqlCmd->Parameters->AddWithValue("@id", user->id);
			int cleared = Convert::ToInt32(sqlCmd->ExecuteScalar());
			if (cleared != 1) {
				sqlConn->Close();
				if (cleared == -1) {
					MessageBox::Show("Registration is not open right now");
				}
				else {
					MessageBox::Show("You have not been cleared for registration this session. Please contact the Registry.");
				}
				return;
			}
			sqlCmd->Parameters->Clear();
			// student, course and the active session are looked up in one go
			sqlCmd->CommandText = "INSERT INTO enrollments (student_id, course_id, session_id, semester) "
				"SELECT students.id, courses.id, academic_sessions.id, @semester "
				"FROM students, courses, academic_sessions "
				"WHERE students.user_id = @id AND courses.course_code = @code "
				"AND academic_sessions.is_active = 1 AND academic_sessions.registration_open = 1 LIMIT 1";
			sqlCmd->Parameters->AddWithValue("@semester", semester);
			sqlCmd->Parameters->AddWithValue("@id", user->id);
			sqlCmd->Parameters->AddWithValue("@code", code);
			int rows = sqlCmd->ExecuteNonQuery();
			sqlConn->Close();

			if (rows == 0) {
				MessageBox::Show("Registration is not open right now");// no active session with registration_open = 1
			}
			else {
				MessageBox::Show("Registered for " + code);
			}
		}
		catch (MySqlException^ ex) {
			if (ex->Number == 1062) {//error code
				MessageBox::Show("You are already registered for " + code);//duplicate entry error
			}
			else {
				MessageBox::Show("Registering Failed " + ex->Message);
			}
			sqlConn->Close();
		}
	}
}
private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ find = txtFind->Text->Trim()->ToLower();
	for (int i = 0; i < txtProgramme->Items->Count; i++) {
		if (txtProgramme->Items[i]->ToString()->ToLower()->Contains(find)) {
			txtProgramme->SelectedIndex = i;// this reloads the grid
			return;
		}
	}
	MessageBox::Show("No programme matches " + txtFind->Text);
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}

};
}
