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
	/// System Setup > Add Academic Sessions
	/// Add, update and delete sessions and switch registration and grade entry on or off.
	/// Only one session can be active at a time.
	/// </summary>
	public ref class frmAdminSession : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalSessionID = 0;// session picked from the grid or Find, 0 means none

	public:
		frmAdminSession(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminSession(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			ClearForm();
			LoadData("");
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminSession()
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
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::TextBox^ txtSession;
	private: System::Windows::Forms::ComboBox^ cmbSemester;
	private: System::Windows::Forms::DateTimePicker^ dtpStart;
	private: System::Windows::Forms::DateTimePicker^ dtpEnd;
	private: System::Windows::Forms::CheckBox^ chkActive;
	private: System::Windows::Forms::CheckBox^ chkRegistration;
	private: System::Windows::Forms::CheckBox^ chkGradeEntry;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminSession::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->txtSession = (gcnew System::Windows::Forms::TextBox());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->dtpStart = (gcnew System::Windows::Forms::DateTimePicker());
			this->dtpEnd = (gcnew System::Windows::Forms::DateTimePicker());
			this->chkActive = (gcnew System::Windows::Forms::CheckBox());
			this->chkRegistration = (gcnew System::Windows::Forms::CheckBox());
			this->chkGradeEntry = (gcnew System::Windows::Forms::CheckBox());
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
			this->label1->Location = System::Drawing::Point(470, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(352, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Academic Sessions";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(200, 94);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(150, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Session Name:";
			//
			// txtSession
			//
			this->txtSession->Location = System::Drawing::Point(480, 90);
			this->txtSession->Name = L"txtSession";
			this->txtSession->Size = System::Drawing::Size(240, 31);
			this->txtSession->TabIndex = 2;
			//
			// label7
			//
			this->label7->AutoSize = true;
			this->label7->ForeColor = System::Drawing::Color::DimGray;
			this->label7->Location = System::Drawing::Point(740, 94);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(165, 25);
			this->label7->TabIndex = 3;
			this->label7->Text = L"e.g. 2026/2027";
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(200, 154);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(185, 25);
			this->label3->TabIndex = 4;
			this->label3->Text = L"Current Semester:";
			//
			// cmbSemester
			//
			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->FormattingEnabled = true;
			this->cmbSemester->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"1", L"2" });
			this->cmbSemester->Location = System::Drawing::Point(480, 150);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(120, 33);
			this->cmbSemester->TabIndex = 5;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(200, 214);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(112, 25);
			this->label4->TabIndex = 6;
			this->label4->Text = L"Start Date:";
			//
			// dtpStart
			//
			this->dtpStart->CustomFormat = L"dd MMM yyyy";
			this->dtpStart->Format = System::Windows::Forms::DateTimePickerFormat::Custom;
			this->dtpStart->Location = System::Drawing::Point(480, 210);
			this->dtpStart->Name = L"dtpStart";
			this->dtpStart->Size = System::Drawing::Size(240, 31);
			this->dtpStart->TabIndex = 7;
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(760, 214);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(104, 25);
			this->label5->TabIndex = 8;
			this->label5->Text = L"End Date:";
			//
			// dtpEnd
			//
			this->dtpEnd->CustomFormat = L"dd MMM yyyy";
			this->dtpEnd->Format = System::Windows::Forms::DateTimePickerFormat::Custom;
			this->dtpEnd->Location = System::Drawing::Point(880, 210);
			this->dtpEnd->Name = L"dtpEnd";
			this->dtpEnd->Size = System::Drawing::Size(240, 31);
			this->dtpEnd->TabIndex = 9;
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(200, 274);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(80, 25);
			this->label6->TabIndex = 10;
			this->label6->Text = L"Status:";
			//
			// chkActive
			//
			this->chkActive->AutoSize = true;
			this->chkActive->Location = System::Drawing::Point(480, 272);
			this->chkActive->Name = L"chkActive";
			this->chkActive->Size = System::Drawing::Size(176, 29);
			this->chkActive->TabIndex = 11;
			this->chkActive->Text = L"Active session";
			this->chkActive->UseVisualStyleBackColor = true;
			//
			// chkRegistration
			//
			this->chkRegistration->AutoSize = true;
			this->chkRegistration->Location = System::Drawing::Point(690, 272);
			this->chkRegistration->Name = L"chkRegistration";
			this->chkRegistration->Size = System::Drawing::Size(210, 29);
			this->chkRegistration->TabIndex = 12;
			this->chkRegistration->Text = L"Registration open";
			this->chkRegistration->UseVisualStyleBackColor = true;
			//
			// chkGradeEntry
			//
			this->chkGradeEntry->AutoSize = true;
			this->chkGradeEntry->Location = System::Drawing::Point(930, 272);
			this->chkGradeEntry->Name = L"chkGradeEntry";
			this->chkGradeEntry->Size = System::Drawing::Size(210, 29);
			this->chkGradeEntry->TabIndex = 13;
			this->chkGradeEntry->Text = L"Grade entry open";
			this->chkGradeEntry->UseVisualStyleBackColor = true;
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(300, 340);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 14;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminSession::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(440, 340);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 15;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminSession::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->Location = System::Drawing::Point(580, 340);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(116, 40);
			this->btnDelete->TabIndex = 16;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmAdminSession::btnDelete_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(720, 340);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 17;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminSession::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(860, 340);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 18;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminSession::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 410);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1180, 360);
			this->panel1->TabIndex = 19;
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
			this->dataGridView1->Size = System::Drawing::Size(1140, 320);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminSession::dataGridView1_CellClick);
			//
			// label8
			//
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(300, 800);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(146, 25);
			this->label8->TabIndex = 22;
			this->label8->Text = L"Find Session:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(500, 796);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(320, 31);
			this->txtFind->TabIndex = 20;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(850, 792);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 21;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminSession::btnFind_Click);
			//
			// frmAdminSession
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1300, 870);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->chkGradeEntry);
			this->Controls->Add(this->chkRegistration);
			this->Controls->Add(this->chkActive);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->dtpEnd);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->dtpStart);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->txtSession);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminSession";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Academic Sessions";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Fills the grid. find matches part of the session name, "" shows everything
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT id AS 'ID', session_name AS 'Session', current_semester AS 'Semester', "
					"IF(is_active = 1, 'Yes', 'No') AS 'Active', "
					"IF(registration_open = 1, 'Open', 'Closed') AS 'Registration', "
					"IF(grade_entry_open = 1, 'Open', 'Closed') AS 'Grade Entry', "
					"IFNULL(DATE_FORMAT(start_date, '%d %b %Y'), '-') AS 'Start', "
					"IFNULL(DATE_FORMAT(end_date, '%d %b %Y'), '-') AS 'End' "
					"FROM academic_sessions "
					"WHERE session_name LIKE @like "
					"ORDER BY session_name DESC",
					"@like", "%" + find + "%");
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 30;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one session into the boxes so it can be updated or deleted
		void LoadRecord(int id)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT session_name, current_semester, is_active, registration_open, grade_entry_open, start_date, end_date "
					"FROM academic_sessions WHERE id = @id", "@id", id);
				if (dt->Rows->Count == 0) {
					MessageBox::Show("The Session ID does not exist", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DataRow^ row = dt->Rows[0];
				globalSessionID = id;
				txtSession->Text = row["session_name"]->ToString();
				cmbSemester->Text = row["current_semester"]->ToString();
				chkActive->Checked = Convert::ToInt32(row["is_active"]) == 1;
				chkRegistration->Checked = Convert::ToInt32(row["registration_open"]) == 1;
				chkGradeEntry->Checked = Convert::ToInt32(row["grade_entry_open"]) == 1;
				dtpStart->Value = row["start_date"] == DBNull::Value ? DateTime::Today : Convert::ToDateTime(row["start_date"]);
				dtpEnd->Value = row["end_date"] == DBNull::Value ? DateTime::Today : Convert::ToDateTime(row["end_date"]);
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void ClearForm()
		{
			globalSessionID = 0;
			txtSession->Text = "";
			cmbSemester->SelectedIndex = 0;
			dtpStart->Value = DateTime::Today;
			dtpEnd->Value = DateTime::Today.AddMonths(10);
			chkActive->Checked = false;
			chkRegistration->Checked = false;
			chkGradeEntry->Checked = false;
			txtFind->Text = "";
		}

		// Checks the boxes before Save or Update
		bool IsValid()
		{
			if (AdminDb::IsMissing(txtSession, "the Session name, e.g. 2026/2027")) {
				return false;
			}
			if (AdminDb::IsNotPicked(cmbSemester, "the Current Semester")) {
				return false;
			}
			if (dtpEnd->Value.Date <= dtpStart->Value.Date) {
				MessageBox::Show("The end date must be after the start date", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		// Saves a new session (id 0) or updates one. Runs in a transaction because making
		// a session active also switches every other session off.
		void SaveSession(int id)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				if (chkActive->Checked) {
					AdminDb::ExecuteIn(conn, trans, "UPDATE academic_sessions SET is_active = 0 WHERE id <> @id", "@id", id);
				}
				String^ sql;
				if (id == 0) {
					sql = "INSERT INTO academic_sessions (session_name, current_semester, is_active, registration_open, grade_entry_open, start_date, end_date) "
						"VALUES (@name, @semester, @active, @registration, @grades, @start, @end)";
				}
				else {
					sql = "UPDATE academic_sessions SET session_name = @name, current_semester = @semester, is_active = @active, "
						"registration_open = @registration, grade_entry_open = @grades, start_date = @start, end_date = @end "
						"WHERE id = @id";
				}
				AdminDb::ExecuteIn(conn, trans, sql,
					"@name", txtSession->Text->Trim(), "@semester", cmbSemester->Text,
					"@active", chkActive->Checked ? 1 : 0, "@registration", chkRegistration->Checked ? 1 : 0,
					"@grades", chkGradeEntry->Checked ? 1 : 0,
					"@start", dtpStart->Value.Date, "@end", dtpEnd->Value.Date, "@id", id);
				trans->Commit();
				MessageBox::Show(id == 0 ? "Session is saved successfully" : "Update is successful");
				ClearForm();
				LoadData("");
			}
			catch (Exception^ ex) {
				AdminDb::Rollback(trans);
				AdminDb::ShowError(ex, "A session with that name already exists", nullptr);
			}
			finally {
				conn->Close();
			}
		}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (IsValid()) {
			SaveSession(0);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalSessionID == 0) {
			MessageBox::Show("No Session selected. Click one in the list or use Find first.", "Select Session",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (IsValid()) {
			SaveSession(globalSessionID);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalSessionID == 0) {
			MessageBox::Show("No Session selected. Click one in the list or use Find first.", "Select Session",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (MessageBox::Show("Delete the session " + txtSession->Text->Trim() + "?", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			AdminDb::Execute("DELETE FROM academic_sessions WHERE id = @id", "@id", globalSessionID);
			MessageBox::Show("The session is deleted successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, nullptr,
				"This session already has registrations, course allocations, admitted students or clearances, so it can't be deleted.");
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
			MessageBox::Show("No session matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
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
