#pragma once
#include "user.h"
#include "adminDb.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Administration > Allocate Courses
	/// Assigns a lecturer to teach a course in a session and semester (course_allocations).
	/// The lecturer's Courses page and the student's Lecturers page read these rows.
	/// </summary>
	public ref class frmAdminAllocate : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalAllocationID = 0;// allocation picked from the grid or Find, 0 means none

	public:
		frmAdminAllocate(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminAllocate(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			LoadLists();
			ClearForm();
			LoadData("");
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminAllocate()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::ComboBox^ cmbLecturer;
	private: System::Windows::Forms::ComboBox^ cmbCourse;
	private: System::Windows::Forms::ComboBox^ cmbSession;
	private: System::Windows::Forms::ComboBox^ cmbSemester;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Button^ btnFind;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminAllocate::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->cmbLecturer = (gcnew System::Windows::Forms::ComboBox());
			this->cmbCourse = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSession = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(480, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(334, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Allocate Courses";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(200, 94);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(97, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Lecturer:";
			//
			// cmbLecturer
			//
			this->cmbLecturer->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbLecturer->FormattingEnabled = true;
			this->cmbLecturer->Location = System::Drawing::Point(400, 90);
			this->cmbLecturer->Name = L"cmbLecturer";
			this->cmbLecturer->Size = System::Drawing::Size(680, 33);
			this->cmbLecturer->TabIndex = 2;
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(200, 154);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(84, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Course:";
			//
			// cmbCourse
			//
			this->cmbCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCourse->FormattingEnabled = true;
			this->cmbCourse->Location = System::Drawing::Point(400, 150);
			this->cmbCourse->Name = L"cmbCourse";
			this->cmbCourse->Size = System::Drawing::Size(680, 33);
			this->cmbCourse->TabIndex = 4;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(200, 214);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(88, 25);
			this->label4->TabIndex = 5;
			this->label4->Text = L"Session:";
			//
			// cmbSession
			//
			this->cmbSession->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSession->FormattingEnabled = true;
			this->cmbSession->Location = System::Drawing::Point(400, 210);
			this->cmbSession->Name = L"cmbSession";
			this->cmbSession->Size = System::Drawing::Size(240, 33);
			this->cmbSession->TabIndex = 6;
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(700, 214);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(104, 25);
			this->label5->TabIndex = 7;
			this->label5->Text = L"Semester:";
			//
			// cmbSemester
			//
			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->FormattingEnabled = true;
			this->cmbSemester->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"1", L"2" });
			this->cmbSemester->Location = System::Drawing::Point(830, 210);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(120, 33);
			this->cmbSemester->TabIndex = 8;
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(300, 280);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 9;
			this->btnSave->Text = L"Allocate";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminAllocate::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(440, 280);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 10;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminAllocate::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->Location = System::Drawing::Point(580, 280);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(116, 40);
			this->btnDelete->TabIndex = 11;
			this->btnDelete->Text = L"Remove";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmAdminAllocate::btnDelete_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(720, 280);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 12;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminAllocate::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(860, 280);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 13;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminAllocate::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 350);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1180, 400);
			this->panel1->TabIndex = 14;
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dataGridView1->Location = System::Drawing::Point(20, 20);
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->RowHeadersWidth = 50;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(1140, 360);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminAllocate::dataGridView1_CellClick);
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(260, 784);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(212, 25);
			this->label6->TabIndex = 15;
			this->label6->Text = L"Find Course/Lecturer:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(500, 780);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(320, 31);
			this->txtFind->TabIndex = 16;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(850, 776);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 17;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminAllocate::btnFind_Click);
			//
			// frmAdminAllocate
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1300, 850);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->cmbSession);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->cmbCourse);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->cmbLecturer);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminAllocate";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Allocate Courses";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Fills the grid. find matches part of the course code, title or lecturer name, "" shows everything
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT ca.id AS 'ID', s.session_name AS 'Session', ca.semester AS 'Semester', "
					"c.course_code AS 'Code', c.course_title AS 'Course', "
					"CONCAT(IFNULL(CONCAT(l.academic_title, ' '), ''), u.first_name, ' ', u.last_name) AS 'Lecturer' "
					"FROM course_allocations ca "
					"JOIN courses c ON c.id = ca.course_id "
					"JOIN lecturers l ON l.id = ca.lecturer_id "
					"JOIN users u ON u.id = l.user_id "
					"JOIN academic_sessions s ON s.id = ca.session_id "
					"WHERE c.course_code LIKE @like OR c.course_title LIKE @like "
					"OR CONCAT(u.first_name, ' ', u.last_name) LIKE @like "
					"ORDER BY s.session_name DESC, ca.semester, c.course_code",
					"@like", "%" + find + "%");
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 30;
				dataGridView1->Columns["Semester"]->FillWeight = 50;
				dataGridView1->Columns["Code"]->FillWeight = 60;
				dataGridView1->Columns["Course"]->FillWeight = 180;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Lecturer, course and session dropdowns
		void LoadLists()
		{
			try {
				AdminDb::FillCombo(cmbLecturer, nullptr,
					"SELECT l.id, CONCAT(IFNULL(CONCAT(l.academic_title, ' '), ''), u.first_name, ' ', u.last_name, "
					"' (', d.department_name, ')', IF(u.is_active = 1, '', ' - inactive')) AS name "
					"FROM lecturers l JOIN users u ON u.id = l.user_id JOIN department d ON d.id = l.department_id "
					"ORDER BY u.is_active DESC, u.first_name, u.last_name");
				AdminDb::FillCombo(cmbCourse, nullptr,
					"SELECT id, CONCAT(course_code, ' - ', course_title) AS course FROM courses ORDER BY course_code");
				AdminDb::FillCombo(cmbSession, nullptr,
					"SELECT id, session_name FROM academic_sessions ORDER BY session_name DESC");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one allocation into the dropdowns so it can be changed or removed
		void LoadRecord(int id)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT lecturer_id, course_id, session_id, semester FROM course_allocations WHERE id = @id", "@id", id);
				if (dt->Rows->Count == 0) {
					MessageBox::Show("That allocation does not exist", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DataRow^ row = dt->Rows[0];
				globalAllocationID = id;
				AdminDb::SelectId(cmbLecturer, Convert::ToInt32(row["lecturer_id"]));
				AdminDb::SelectId(cmbCourse, Convert::ToInt32(row["course_id"]));
				AdminDb::SelectId(cmbSession, Convert::ToInt32(row["session_id"]));
				cmbSemester->Text = row["semester"]->ToString();
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Empties the form and starts on the active session and its current semester
		void ClearForm()
		{
			globalAllocationID = 0;
			cmbLecturer->SelectedIndex = -1;
			cmbCourse->SelectedIndex = -1;
			cmbSemester->SelectedIndex = -1;
			txtFind->Text = "";
			try {
				DataTable^ dt = AdminDb::Query("SELECT id, current_semester FROM academic_sessions WHERE is_active = 1 ORDER BY id DESC LIMIT 1");
				if (dt->Rows->Count > 0) {
					AdminDb::SelectId(cmbSession, Convert::ToInt32(dt->Rows[0]["id"]));
					cmbSemester->Text = dt->Rows[0]["current_semester"]->ToString();
				}
				else {
					cmbSession->SelectedIndex = -1;
				}
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		bool IsValid()
		{
			if (AdminDb::IsNotPicked(cmbLecturer, "a Lecturer")) {
				return false;
			}
			if (AdminDb::IsNotPicked(cmbCourse, "a Course")) {
				return false;
			}
			if (AdminDb::IsNotPicked(cmbSession, "a Session")) {
				return false;
			}
			if (AdminDb::IsNotPicked(cmbSemester, "the Semester")) {
				return false;
			}
			return true;
		}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsValid()) {
			return;
		}
		try {
			AdminDb::Execute(
				"INSERT INTO course_allocations (lecturer_id, course_id, session_id, semester) VALUES (@lecturer, @course, @session, @semester)",
				"@lecturer", AdminDb::SelectedId(cmbLecturer), "@course", AdminDb::SelectedId(cmbCourse),
				"@session", AdminDb::SelectedId(cmbSession), "@semester", cmbSemester->Text);
			MessageBox::Show("The course is allocated successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, "That lecturer is already allocated to this course for that session and semester", nullptr);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalAllocationID == 0) {
			MessageBox::Show("No allocation selected. Click one in the list or use Find first.", "Select Allocation",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (!IsValid()) {
			return;
		}
		try {
			AdminDb::Execute(
				"UPDATE course_allocations SET lecturer_id = @lecturer, course_id = @course, session_id = @session, semester = @semester "
				"WHERE id = @id",
				"@lecturer", AdminDb::SelectedId(cmbLecturer), "@course", AdminDb::SelectedId(cmbCourse),
				"@session", AdminDb::SelectedId(cmbSession), "@semester", cmbSemester->Text, "@id", globalAllocationID);
			MessageBox::Show("Update is successful");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, "That lecturer is already allocated to this course for that session and semester", nullptr);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalAllocationID == 0) {
			MessageBox::Show("No allocation selected. Click one in the list or use Find first.", "Select Allocation",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (MessageBox::Show("Remove " + cmbLecturer->Text + " from " + cmbCourse->Text + "?", "Confirm Remove",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			AdminDb::Execute("DELETE FROM course_allocations WHERE id = @id", "@id", globalAllocationID);
			MessageBox::Show("The allocation is removed");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, nullptr, nullptr);
		}
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearForm();
		LoadData("");
	}
	private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ find = txtFind->Text->Trim();
		LoadData(find);
		if (dataGridView1->Rows->Count == 1) {
			LoadRecord(Convert::ToInt32(dataGridView1->Rows[0]->Cells["ID"]->Value));// one match, load it straight away
		}
		else if (dataGridView1->Rows->Count == 0) {
			MessageBox::Show("No allocation matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}
	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) {
			return;// header row
		}
		LoadRecord(Convert::ToInt32(dataGridView1->Rows[e->RowIndex]->Cells["ID"]->Value));
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
