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
	/// Administration > Student Clearance
	/// Marks students as cleared for registration and/or results for a session (student_clearances).
	/// A student must be cleared for registration in the active session before Register Course lets them in.
	/// </summary>
	public ref class frmAdminClearance : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		bool loading = false;// stops the session dropdown event firing while it is being filled
		int globalStudentID = 0;// student picked from the grid, 0 means none

	public:
		frmAdminClearance(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminClearance(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			LoadSessions();
			ClearSelection();
			LoadData("");
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminClearance()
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
	private: System::Windows::Forms::ComboBox^ cmbSession;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Button^ btnFind;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::GroupBox^ grpStudent;
	private: System::Windows::Forms::Label^ lblStudent;
	private: System::Windows::Forms::CheckBox^ chkRegistration;
	private: System::Windows::Forms::CheckBox^ chkResults;
	private: System::Windows::Forms::TextBox^ txtReason;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnClearAll;
	private: System::Windows::Forms::Button^ btnCancel;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminClearance::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->cmbSession = (gcnew System::Windows::Forms::ComboBox());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->grpStudent = (gcnew System::Windows::Forms::GroupBox());
			this->lblStudent = (gcnew System::Windows::Forms::Label());
			this->chkRegistration = (gcnew System::Windows::Forms::CheckBox());
			this->chkResults = (gcnew System::Windows::Forms::CheckBox());
			this->txtReason = (gcnew System::Windows::Forms::TextBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnClearAll = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->grpStudent->SuspendLayout();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(500, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(326, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Student Clearance";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(60, 94);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(88, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Session:";
			//
			// cmbSession
			//
			this->cmbSession->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSession->FormattingEnabled = true;
			this->cmbSession->Location = System::Drawing::Point(170, 90);
			this->cmbSession->Name = L"cmbSession";
			this->cmbSession->Size = System::Drawing::Size(240, 33);
			this->cmbSession->TabIndex = 2;
			this->cmbSession->SelectedIndexChanged += gcnew System::EventHandler(this, &frmAdminClearance::cmbSession_SelectedIndexChanged);
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(480, 94);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(147, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Find Student:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(640, 90);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(320, 31);
			this->txtFind->TabIndex = 4;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(990, 86);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 5;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminClearance::btnFind_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 146);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1220, 460);
			this->panel1->TabIndex = 6;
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
			this->dataGridView1->Size = System::Drawing::Size(1180, 420);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminClearance::dataGridView1_CellClick);
			//
			// grpStudent
			//
			this->grpStudent->Controls->Add(this->btnSave);
			this->grpStudent->Controls->Add(this->txtReason);
			this->grpStudent->Controls->Add(this->label4);
			this->grpStudent->Controls->Add(this->chkResults);
			this->grpStudent->Controls->Add(this->chkRegistration);
			this->grpStudent->Controls->Add(this->lblStudent);
			this->grpStudent->Location = System::Drawing::Point(60, 620);
			this->grpStudent->Name = L"grpStudent";
			this->grpStudent->Size = System::Drawing::Size(1220, 200);
			this->grpStudent->TabIndex = 7;
			this->grpStudent->TabStop = false;
			this->grpStudent->Text = L"Selected student";
			//
			// lblStudent
			//
			this->lblStudent->AutoSize = true;
			this->lblStudent->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 7.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStudent->Location = System::Drawing::Point(20, 40);
			this->lblStudent->Name = L"lblStudent";
			this->lblStudent->Size = System::Drawing::Size(500, 25);
			this->lblStudent->TabIndex = 0;
			this->lblStudent->Text = L"Click a student in the list";
			//
			// chkRegistration
			//
			this->chkRegistration->AutoSize = true;
			this->chkRegistration->Location = System::Drawing::Point(20, 85);
			this->chkRegistration->Name = L"chkRegistration";
			this->chkRegistration->Size = System::Drawing::Size(290, 29);
			this->chkRegistration->TabIndex = 1;
			this->chkRegistration->Text = L"Cleared for registration";
			this->chkRegistration->UseVisualStyleBackColor = true;
			//
			// chkResults
			//
			this->chkResults->AutoSize = true;
			this->chkResults->Location = System::Drawing::Point(380, 85);
			this->chkResults->Name = L"chkResults";
			this->chkResults->Size = System::Drawing::Size(240, 29);
			this->chkResults->TabIndex = 2;
			this->chkResults->Text = L"Cleared for results";
			this->chkResults->UseVisualStyleBackColor = true;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(20, 140);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(155, 25);
			this->label4->TabIndex = 3;
			this->label4->Text = L"Reason / note:";
			//
			// txtReason
			//
			this->txtReason->Location = System::Drawing::Point(190, 136);
			this->txtReason->MaxLength = 255;
			this->txtReason->Name = L"txtReason";
			this->txtReason->Size = System::Drawing::Size(820, 31);
			this->txtReason->TabIndex = 4;
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(1040, 131);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(160, 40);
			this->btnSave->TabIndex = 5;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminClearance::btnSave_Click);
			//
			// btnClearAll
			//
			this->btnClearAll->Location = System::Drawing::Point(400, 846);
			this->btnClearAll->Name = L"btnClearAll";
			this->btnClearAll->Size = System::Drawing::Size(400, 40);
			this->btnClearAll->TabIndex = 8;
			this->btnClearAll->Text = L"Clear Everyone Listed for Registration";
			this->btnClearAll->UseVisualStyleBackColor = true;
			this->btnClearAll->Click += gcnew System::EventHandler(this, &frmAdminClearance::btnClearAll_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(824, 846);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 9;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminClearance::btnCancel_Click);
			//
			// frmAdminClearance
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1340, 910);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClearAll);
			this->Controls->Add(this->grpStudent);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->cmbSession);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminClearance";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Student Clearance";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->grpStudent->ResumeLayout(false);
			this->grpStudent->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Session dropdown, starting on the active session
		void LoadSessions()
		{
			loading = true;
			try {
				AdminDb::FillCombo(cmbSession, nullptr, "SELECT id, session_name FROM academic_sessions ORDER BY session_name DESC");
				AdminDb::SelectId(cmbSession, AdminDb::ActiveSessionId());
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
			loading = false;
		}

		// Every student with their clearance for the picked session. No clearance row means not cleared.
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT st.id AS 'ID', st.index_number AS 'Index Number', CONCAT(u.first_name, ' ', u.last_name) AS 'Student', "
					"p.programme_name AS 'Programme', st.current_level AS 'Level', st.enrollment_status AS 'Status', "
					"IF(IFNULL(sc.cleared_for_registration, 0) = 1, 'Yes', 'No') AS 'Registration', "
					"IF(IFNULL(sc.cleared_for_results, 0) = 1, 'Yes', 'No') AS 'Results', "
					"IFNULL(sc.override_reason, '') AS 'Reason' "
					"FROM students st "
					"JOIN users u ON u.id = st.user_id "
					"JOIN programmes p ON p.id = st.programme_id "
					"LEFT JOIN student_clearances sc ON sc.student_id = st.id AND sc.session_id = @session "
					"WHERE CONCAT(u.first_name, ' ', u.last_name) LIKE @like OR st.index_number LIKE @like "
					"ORDER BY st.index_number",
					"@session", AdminDb::SelectedId(cmbSession), "@like", "%" + find + "%");
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 30;
				dataGridView1->Columns["Level"]->FillWeight = 45;
				dataGridView1->Columns["Programme"]->FillWeight = 150;
				dataGridView1->Columns["Reason"]->FillWeight = 140;
				dataGridView1->ClearSelection();
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void ClearSelection()
		{
			globalStudentID = 0;
			lblStudent->Text = "Click a student in the list";
			chkRegistration->Checked = false;
			chkResults->Checked = false;
			txtReason->Text = "";
		}

	private: System::Void cmbSession_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) {
			return;
		}
		ClearSelection();
		LoadData(txtFind->Text->Trim());
	}
	private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearSelection();
		LoadData(txtFind->Text->Trim());
		if (dataGridView1->Rows->Count == 0) {
			MessageBox::Show("No student matches " + txtFind->Text->Trim(), "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}
	// Clicking a row puts that student's clearance into the boxes below the grid
	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) {
			return;// header row
		}
		DataGridViewRow^ row = dataGridView1->Rows[e->RowIndex];
		globalStudentID = Convert::ToInt32(row->Cells["ID"]->Value);
		lblStudent->Text = row->Cells["Student"]->Value->ToString() + "  (" + row->Cells["Index Number"]->Value->ToString() + ")";
		chkRegistration->Checked = String::Equals(row->Cells["Registration"]->Value->ToString(), "Yes");
		chkResults->Checked = String::Equals(row->Cells["Results"]->Value->ToString(), "Yes");
		txtReason->Text = row->Cells["Reason"]->Value->ToString();
	}
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (AdminDb::IsNotPicked(cmbSession, "a Session")) {
			return;
		}
		if (globalStudentID == 0) {
			MessageBox::Show("Click a student in the list first", "Select Student", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			// one row per student per session, so insert it the first time and update it after that
			AdminDb::Execute(
				"INSERT INTO student_clearances (student_id, session_id, cleared_for_registration, cleared_for_results, override_reason, updated_by) "
				"VALUES (@student, @session, @registration, @results, @reason, @admin) "
				"ON DUPLICATE KEY UPDATE cleared_for_registration = VALUES(cleared_for_registration), "
				"cleared_for_results = VALUES(cleared_for_results), override_reason = VALUES(override_reason), "
				"updated_by = VALUES(updated_by)",
				"@student", globalStudentID, "@session", AdminDb::SelectedId(cmbSession),
				"@registration", chkRegistration->Checked ? 1 : 0, "@results", chkResults->Checked ? 1 : 0,
				"@reason", AdminDb::NullIfEmpty(txtReason->Text), "@admin", AdminDb::NullIfZero(user->id));
			MessageBox::Show("Clearance saved for " + lblStudent->Text);
			ClearSelection();
			LoadData(txtFind->Text->Trim());
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, nullptr, nullptr);
		}
	}
	// Clears every student in the grid for registration in one go, keeping their results setting
	private: System::Void btnClearAll_Click(System::Object^ sender, System::EventArgs^ e) {
		if (AdminDb::IsNotPicked(cmbSession, "a Session")) {
			return;
		}
		if (dataGridView1->Rows->Count == 0) {
			MessageBox::Show("There are no students in the list", "Student Clearance", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		if (MessageBox::Show(String::Format("Clear all {0} students in the list for registration in {1}?",
			dataGridView1->Rows->Count, cmbSession->Text), "Confirm",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
		MySqlTransaction^ trans = nullptr;
		try {
			conn->Open();
			trans = conn->BeginTransaction();
			for each (DataGridViewRow ^ row in dataGridView1->Rows) {
				AdminDb::ExecuteIn(conn, trans,
					"INSERT INTO student_clearances (student_id, session_id, cleared_for_registration, updated_by) "
					"VALUES (@student, @session, 1, @admin) "
					"ON DUPLICATE KEY UPDATE cleared_for_registration = 1, updated_by = VALUES(updated_by)",
					"@student", Convert::ToInt32(row->Cells["ID"]->Value), "@session", AdminDb::SelectedId(cmbSession),
					"@admin", AdminDb::NullIfZero(user->id));
			}
			trans->Commit();
			MessageBox::Show("The students are cleared for registration");
			ClearSelection();
			LoadData(txtFind->Text->Trim());
		}
		catch (Exception^ ex) {
			AdminDb::Rollback(trans);
			AdminDb::ShowError(ex, nullptr, nullptr);
		}
		finally {
			conn->Close();
		}
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
