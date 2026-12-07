#pragma once
#include "user.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Drawing::Printing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for frmReport
	/// </summary>
	public ref class frmReport : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;"
			"username=root; password=""; database=academicmanagement";
	public:
		User^ user = gcnew User();
		frmReport(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
			LoadCourses();
			sqlConn->ConnectionString = ConnectionStr;
			sqlConn->Open();
			sqlCmd->Connection = sqlConn;
			sqlCmd->CommandText = "SELECT * FROM programmes ORDER By id DESC";//
			sqlDR = sqlCmd->ExecuteReader();
			sqlDT->Load(sqlDR);
			sqlDR->Close();
			dataGridView1->DataSource = sqlDT;
			dataGridView1->Columns[0]->Width = 50;
			dataGridView1->Columns[1]->Width = 50;
			sqlCmd->Cancel();
			sqlConn->Close();
		}
		frmReport(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadCourses();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmReport()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ComboBox^ txtCourse;
	protected:

	protected:




	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnPreview;


	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::DataGridView^ dataGridView1;

	private: System::Windows::Forms::Label^ label5;


	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::SaveFileDialog^ saveFileDialog1;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;
		int reportRow = 0;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->txtCourse = (gcnew System::Windows::Forms::ComboBox());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnPreview = (gcnew System::Windows::Forms::Button());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->saveFileDialog1 = (gcnew System::Windows::Forms::SaveFileDialog());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			// 
			// txtCourse
			// 
			this->txtCourse->FormattingEnabled = true;
			this->txtCourse->Location = System::Drawing::Point(271, 117);
			this->txtCourse->Name = L"txtCourse";
			this->txtCourse->Size = System::Drawing::Size(674, 33);
			this->txtCourse->TabIndex = 45;
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(31, 654);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(148, 51);
			this->btnCancel->TabIndex = 44;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmReport::btnCancel_Click);
			// 
			// btnPreview
			// 
			this->btnPreview->Location = System::Drawing::Point(797, 169);
			this->btnPreview->Name = L"btnPreview";
			this->btnPreview->Size = System::Drawing::Size(148, 51);
			this->btnPreview->TabIndex = 43;
			this->btnPreview->Text = L"Preview";
			this->btnPreview->UseVisualStyleBackColor = true;
			this->btnPreview->Click += gcnew System::EventHandler(this, &frmReport::btnPreview_Click);
			// 
			// btnSave
			// 
			this->btnSave->Location = System::Drawing::Point(904, 654);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(148, 51);
			this->btnSave->TabIndex = 41;
			this->btnSave->Text = L"Generate";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmReport::btnSave_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(156, 278);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->Size = System::Drawing::Size(866, 323);
			this->dataGridView1->TabIndex = 40;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(233, 290);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(0, 25);
			this->label5->TabIndex = 38;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(58, 125);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(81, 25);
			this->label2->TabIndex = 35;
			this->label2->Text = L"Course";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.125F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(320, 14);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(341, 51);
			this->label1->TabIndex = 34;
			this->label1->Text = L"Generate Report";
			// 
			// saveFileDialog1
			// 
			this->saveFileDialog1->FileOk += gcnew System::ComponentModel::CancelEventHandler(this, &frmReport::saveFileDialog1_FileOk);
			// 
			// frmReport
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1187, 832);
			this->Controls->Add(this->txtCourse);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnPreview);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"frmReport";
			this->Text = L"frmReport";
			this->Load += gcnew System::EventHandler(this, &frmReport::frmReport_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void frmReport_Load(System::Object^ sender, System::EventArgs^ e) {
	}
void LoadCourses() {
	if (sqlConn->State == ConnectionState::Open) {
		sqlConn->Close();
	}
	sqlConn->ConnectionString = ConnectionStr;
	sqlConn->Open();
	sqlCmd->Connection = sqlConn;
	sqlCmd->Parameters->Clear();

	// course_lecturers is the new table in sql/new_tables.sql, change if the sql changes
	sqlCmd->CommandText = "SELECT DISTINCT courses.course_code FROM courses "
		"JOIN course_allocations ON course_allocations.course_id = courses.id "
		"JOIN lecturers ON lecturers.id = course_allocations.lecturer_id "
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
private: System::Void saveFileDialog1_FileOk(System::Object^ sender, System::ComponentModel::CancelEventArgs^ e) {
}
void pd_PrintPage(Object^ sender, PrintPageEventArgs^ e) {
	System::Drawing::Font^ titleFont = gcnew System::Drawing::Font("Arial", 18, FontStyle::Bold);
	System::Drawing::Font^ headerFont = gcnew System::Drawing::Font("Arial", 12, FontStyle::Bold);
	System::Drawing::Font^ bodyFont = gcnew System::Drawing::Font("Arial", 12);

	float left = (float)e->MarginBounds.Left;
	float y = (float)e->MarginBounds.Top;
	float bottom = (float)e->MarginBounds.Bottom;

	// Title
	e->Graphics->DrawString("Course Grades Report", titleFont, Brushes::Black, left, y);
	y += 40;
	e->Graphics->DrawString("Printed: " + DateTime::Now.ToString("dd MMM yyyy HH:mm"),
		bodyFont, Brushes::Gray, left, y);
	y += 40;
	e->Graphics->DrawString("Course: " + txtCourse->Text,
		bodyFont, Brushes::Gray, left, y);
	y += 40;

	// Column headers
	e->Graphics->DrawString("Index Number", headerFont, Brushes::Black, left, y);
	e->Graphics->DrawString("Name", headerFont, Brushes::Black, left + 160, y);
	e->Graphics->DrawString("Score", headerFont, Brushes::Black, left + 460, y);
	e->Graphics->DrawString("Grade", headerFont, Brushes::Black, left + 560, y);
	y += 25;
	e->Graphics->DrawLine(Pens::Black, left, y, (float)e->MarginBounds.Right, y);
	y += 10;

	// Rows (stops at the bottom of the page and continues on the next)
	while (reportRow < sqlDT->Rows->Count) {
		if (y + 25 > bottom) {
			e->HasMorePages = true;   // another page needed
			return;
		}

		DataRow^ row = sqlDT->Rows[reportRow];
		e->Graphics->DrawString(row["Index Number"]->ToString(), bodyFont, Brushes::Black, left, y);
		e->Graphics->DrawString(row["Name"]->ToString(), bodyFont, Brushes::Black, left + 160, y);
		e->Graphics->DrawString(row["Score"]->ToString(), bodyFont, Brushes::Black, left + 460, y);
		e->Graphics->DrawString(row["Grade"]->ToString(), bodyFont, Brushes::Black, left + 560, y);
		y += 25;
		reportRow++;
	}
	e->HasMorePages = false;
}
void LoadReport() {
	try {
		sqlConn->Open();
		sqlCmd->Parameters->Clear();
		sqlCmd->CommandText = "SELECT students.index_number AS 'Index Number', "
			"CONCAT(users.first_name, ' ', users.last_name) AS 'Name', "
			"grades.score AS 'Score', grades.grade_letter AS 'Grade' "
			"FROM enrollments "
			"JOIN students ON students.id = enrollments.student_id "
			"JOIN users ON users.id = students.user_id "
			"JOIN courses ON courses.id = enrollments.course_id "
			"LEFT JOIN grades ON grades.enrollment_id = enrollments.id "// students with no grade yet still print
			"WHERE courses.course_code = @code ORDER BY students.index_number";
		sqlCmd->Parameters->AddWithValue("@code", txtCourse->Text);
		sqlDR = sqlCmd->ExecuteReader();
		sqlDT = gcnew DataTable();//old rows are cleared
		sqlDT->Load(sqlDR);
		sqlDR->Close();
		dataGridView1->DataSource = sqlDT;
		dataGridView1->Columns[1]->Width = 300;
		sqlConn->Close();
	}
	catch (Exception^ ex) {
		MessageBox::Show("Loading Report Failed " + ex->Message);
		sqlConn->Close();
	}
}
	
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	if (txtCourse->Text->Length == 0) {
		MessageBox::Show("Please select a course");
		return;
	}
	LoadReport();// make sure the report is for the course picked
	if (sqlDT->Rows->Count == 0) {
		MessageBox::Show("No students are registered for " + txtCourse->Text);
		return;
	}
	reportRow = 0;
	PrintDocument^ pd = gcnew PrintDocument();
	pd->PrintPage += gcnew PrintPageEventHandler(this, &frmReport::pd_PrintPage);

	PrintPreviewDialog^ preview = gcnew PrintPreviewDialog();
	preview->Document = pd;
	preview->WindowState = FormWindowState::Maximized;
	preview->ShowDialog();
}


private: System::Void btnPreview_Click(System::Object^ sender, System::EventArgs^ e) {
	if (txtCourse->Text->Length == 0) {
		MessageBox::Show("Please select a course");
	}
	else {
		LoadReport();
	}
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
};
}
