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
	/// Summary for frmTranscript
	/// </summary>
	public ref class frmTranscript : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDT = gcnew DataTable();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";
	public:
		User^ user = gcnew User();
		frmTranscript(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		frmTranscript(User^ u)
		{
			InitializeComponent();
			user = u;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmTranscript()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ComboBox^ txtCourse;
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
			this->txtCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;// pick only, no typing
			this->txtCourse->FormattingEnabled = true;
			this->txtCourse->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"Current", L"Full" });
			this->txtCourse->Location = System::Drawing::Point(301, 216);
			this->txtCourse->Name = L"txtCourse";
			this->txtCourse->Size = System::Drawing::Size(674, 33);
			this->txtCourse->TabIndex = 53;

			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(61, 753);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(148, 51);
			this->btnCancel->TabIndex = 52;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmTranscript::btnCancel_Click);
			// 
			// btnPreview
			// 
			this->btnPreview->Location = System::Drawing::Point(827, 268);
			this->btnPreview->Name = L"btnPreview";
			this->btnPreview->Size = System::Drawing::Size(148, 51);
			this->btnPreview->TabIndex = 51;
			this->btnPreview->Text = L"Preview";
			this->btnPreview->UseVisualStyleBackColor = true;
			this->btnPreview->Click += gcnew System::EventHandler(this, &frmTranscript::btnPreview_Click);
			// 
			// btnSave
			// 
			this->btnSave->Location = System::Drawing::Point(934, 753);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(148, 51);
			this->btnSave->TabIndex = 50;
			this->btnSave->Text = L"Generate";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmTranscript::btnSave_Click);
			// 
			// dataGridView1
			// 
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(186, 377);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->Size = System::Drawing::Size(866, 323);
			this->dataGridView1->TabIndex = 49;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(263, 389);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(0, 25);
			this->label5->TabIndex = 48;
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(88, 224);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(103, 25);
			this->label2->TabIndex = 47;
			this->label2->Text = L"Semester";
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.125F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(350, 113);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(341, 51);
			this->label1->TabIndex = 46;
			this->label1->Text = L"Generate Transcript";
			// 
			// frmTranscript
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1139, 912);
			this->Controls->Add(this->txtCourse);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnPreview);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Name = L"frmTranscript";
			this->Text = L"frmTranscript";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		void pd_PrintPage(Object^ sender, PrintPageEventArgs^ e) {
			System::Drawing::Font^ titleFont = gcnew System::Drawing::Font("Arial", 18, FontStyle::Bold);
			System::Drawing::Font^ headerFont = gcnew System::Drawing::Font("Arial", 12, FontStyle::Bold);
			System::Drawing::Font^ bodyFont = gcnew System::Drawing::Font("Arial", 12);

			float left = (float)e->MarginBounds.Left;
			float y = (float)e->MarginBounds.Top;
			float bottom = (float)e->MarginBounds.Bottom;

			// Title
			e->Graphics->DrawString("Transcript", titleFont, Brushes::Black, left, y);
			y += 40;
			e->Graphics->DrawString("Printed: " + DateTime::Now.ToString("dd MMM yyyy HH:mm"),
				bodyFont, Brushes::Gray, left, y);
			y += 40;
			e->Graphics->DrawString("Name: " + user->fName + " " + user->lName,
				bodyFont, Brushes::Gray, left, y);
			y += 40;

			// Column headers
			e->Graphics->DrawString("Code", headerFont, Brushes::Black, left, y);
			e->Graphics->DrawString("Course", headerFont, Brushes::Black, left + 130, y);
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
				e->Graphics->DrawString(row["Course Code"]->ToString(), bodyFont, Brushes::Black, left, y);
				e->Graphics->DrawString(row["Course Title"]->ToString(), bodyFont, Brushes::Black, left + 130, y);
				e->Graphics->DrawString(row["Score"]->ToString(), bodyFont, Brushes::Black, left + 460, y);
				e->Graphics->DrawString(row["Grade"]->ToString(), bodyFont, Brushes::Black, left + 560, y);
				y += 25;
				reportRow++;
			}
			e->HasMorePages = false;
		}

		void LoadTranscript() {
			try {
				sqlConn->ConnectionString = ConnectionStr;
				sqlConn->Open();
				sqlCmd->Connection = sqlConn;
				sqlCmd->Parameters->Clear();
				sqlCmd->CommandText = "SELECT courses.course_code AS 'Course Code', courses.course_title AS 'Course Title', "
					"academic_sessions.session_name AS 'Session', enrollments.semester AS 'Semester', "
					"IFNULL(grades.score, '-') AS 'Score', IFNULL(grades.grade_letter, '-') AS 'Grade' "
					"FROM enrollments "
					"JOIN students ON students.id = enrollments.student_id "
					"JOIN courses ON courses.id = enrollments.course_id "
					"JOIN academic_sessions ON academic_sessions.id = enrollments.session_id "
					"LEFT JOIN grades ON grades.enrollment_id = enrollments.id "
					"WHERE students.user_id = @id AND (@full = 1 OR academic_sessions.is_active = 1) "
					"ORDER BY academic_sessions.start_date, enrollments.semester, courses.course_code";
				sqlCmd->Parameters->AddWithValue("@id", user->id);// user->id is users.id, so match students.user_id
				sqlCmd->Parameters->AddWithValue("@full", txtCourse->Text == "Full" ? 1 : 0);//1 means full transcript, 0 means current semester only
				sqlDR = sqlCmd->ExecuteReader();
				sqlDT = gcnew DataTable();//old rows are cleared
				sqlDT->Load(sqlDR);
				sqlDR->Close();
				dataGridView1->DataSource = sqlDT;
				dataGridView1->Columns[1]->Width = 300;
				sqlConn->Close();
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Transcript Failed " + ex->Message);
				sqlConn->Close();
			}
		}
	private: System::Void btnPreview_Click(System::Object^ sender, System::EventArgs^ e) {
		if (txtCourse->Text->Length == 0) {
			MessageBox::Show("Please select Current or Full");
		}
		else {
			LoadTranscript();
		}
	}
private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
	if (txtCourse->Text->Length == 0) {
		MessageBox::Show("Please select a duration");
		return;
	}
	LoadTranscript();// make sure the report is for the course picked
	if (sqlDT->Rows->Count == 0) {
		MessageBox::Show("No courses available for " + txtCourse->Text);
		return;
	}
	reportRow = 0;
	PrintDocument^ pd = gcnew PrintDocument();
	pd->PrintPage += gcnew PrintPageEventHandler(this, &frmTranscript::pd_PrintPage);

	PrintPreviewDialog^ preview = gcnew PrintPreviewDialog();
	preview->Document = pd;
	preview->WindowState = FormWindowState::Maximized;
	preview->ShowDialog();
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
};
}
