#pragma once
#include "user.h"
#include "adminDb.h"
#include "AdminUser.h"
#include "Fee.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// System Setup > Set Fees
	/// Sets how much students on a programme pay at each level in a session, and what share of it
	/// they must pay before they are cleared to register and to see their results.
	/// </summary>
	public ref class frmAdminFees : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalFeeID = 0;// fee picked from the grid or Find, 0 means none

	public:
		frmAdminFees(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminFees(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			LoadProgrammes();
			LoadSessions();
			ClearForm();
			LoadData("");
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminFees()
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
	private: System::Windows::Forms::ComboBox^ cmbProgramme;
	private: System::Windows::Forms::ComboBox^ cmbSession;
	private: System::Windows::Forms::ComboBox^ cmbLevel;
	private: System::Windows::Forms::TextBox^ txtAmount;
	private: System::Windows::Forms::NumericUpDown^ numRegistration;
	private: System::Windows::Forms::NumericUpDown^ numResults;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminFees::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->cmbProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSession = (gcnew System::Windows::Forms::ComboBox());
			this->cmbLevel = (gcnew System::Windows::Forms::ComboBox());
			this->txtAmount = (gcnew System::Windows::Forms::TextBox());
			this->numRegistration = (gcnew System::Windows::Forms::NumericUpDown());
			this->numResults = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numRegistration))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numResults))->BeginInit();
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(500, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(277, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Programme Fees";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(100, 100);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(122, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Programme:";
			//
			// cmbProgramme
			//
			this->cmbProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbProgramme->FormattingEnabled = true;
			this->cmbProgramme->Location = System::Drawing::Point(300, 96);
			this->cmbProgramme->Name = L"cmbProgramme";
			this->cmbProgramme->Size = System::Drawing::Size(440, 33);
			this->cmbProgramme->TabIndex = 2;
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(100, 160);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(181, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Academic Session:";
			//
			// cmbSession
			//
			this->cmbSession->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSession->FormattingEnabled = true;
			this->cmbSession->Location = System::Drawing::Point(300, 156);
			this->cmbSession->Name = L"cmbSession";
			this->cmbSession->Size = System::Drawing::Size(440, 33);
			this->cmbSession->TabIndex = 4;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(100, 220);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(68, 25);
			this->label4->TabIndex = 5;
			this->label4->Text = L"Level:";
			//
			// cmbLevel
			//
			this->cmbLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbLevel->FormattingEnabled = true;
			this->cmbLevel->Items->AddRange(gcnew cli::array< System::Object^  >(6) { L"100", L"200", L"300", L"400", L"500", L"600" });
			this->cmbLevel->Location = System::Drawing::Point(300, 216);
			this->cmbLevel->Name = L"cmbLevel";
			this->cmbLevel->Size = System::Drawing::Size(160, 33);
			this->cmbLevel->TabIndex = 6;
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(800, 100);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(150, 25);
			this->label5->TabIndex = 7;
			this->label5->Text = L"Amount (GHS):";
			//
			// txtAmount
			//
			this->txtAmount->Location = System::Drawing::Point(1040, 96);
			this->txtAmount->Name = L"txtAmount";
			this->txtAmount->Size = System::Drawing::Size(180, 31);
			this->txtAmount->TabIndex = 8;
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(800, 160);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(188, 25);
			this->label6->TabIndex = 9;
			this->label6->Text = L"% paid to register:";
			//
			// numRegistration
			//
			this->numRegistration->Location = System::Drawing::Point(1040, 156);
			this->numRegistration->Name = L"numRegistration";
			this->numRegistration->Size = System::Drawing::Size(120, 31);
			this->numRegistration->TabIndex = 10;
			this->numRegistration->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 60, 0, 0, 0 });
			//
			// label7
			//
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(800, 220);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(198, 25);
			this->label7->TabIndex = 11;
			this->label7->Text = L"% paid to see results:";
			//
			// numResults
			//
			this->numResults->Location = System::Drawing::Point(1040, 216);
			this->numResults->Name = L"numResults";
			this->numResults->Size = System::Drawing::Size(120, 31);
			this->numResults->TabIndex = 12;
			this->numResults->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 100, 0, 0, 0 });
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(300, 290);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 13;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminFees::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(440, 290);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 14;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminFees::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->Location = System::Drawing::Point(580, 290);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(116, 40);
			this->btnDelete->TabIndex = 15;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmAdminFees::btnDelete_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(720, 290);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 16;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminFees::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(860, 290);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 17;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminFees::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 360);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1180, 400);
			this->panel1->TabIndex = 18;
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
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminFees::dataGridView1_CellClick);
			//
			// label8
			//
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(260, 794);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(103, 25);
			this->label8->TabIndex = 19;
			this->label8->Text = L"Find Fee:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(400, 790);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(420, 31);
			this->txtFind->TabIndex = 20;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(850, 786);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 21;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminFees::btnFind_Click);
			//
			// frmAdminFees
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1300, 860);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->numResults);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->numRegistration);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->txtAmount);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->cmbLevel);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->cmbSession);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->cmbProgramme);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Set Fees";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numRegistration))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numResults))->EndInit();
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// The signed in admin. frmMain passes an Admin; this covers a plain User just in case.
		Admin^ CurrentAdmin()
		{
			Admin^ admin = dynamic_cast<Admin^>(user);
			if (admin == nullptr) {
				admin = gcnew Admin();
				admin->id = user->id;
			}
			return admin;
		}

		// Fills the grid. find matches part of the programme or session name, or the exact id. "" shows everything.
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT f.id AS 'ID', CONCAT(p.programme_type, ' ', p.programme_name) AS 'Programme', "
					"s.session_name AS 'Session', f.level AS 'Level', FORMAT(f.total_amount, 2) AS 'Amount (GHS)', "
					"CONCAT(ROUND(f.min_registration_pct), '%') AS 'To Register', "
					"CONCAT(ROUND(f.min_results_pct), '%') AS 'To See Results', "
					"(SELECT COUNT(DISTINCT fp.student_id) FROM fee_payments fp WHERE fp.fee_structure_id = f.id) AS 'Students Paying' "
					"FROM fee_structures f "
					"JOIN programmes p ON p.id = f.programme_id "
					"JOIN academic_sessions s ON s.id = f.session_id "
					"WHERE p.programme_name LIKE @like OR s.session_name LIKE @like OR CAST(f.id AS CHAR) = @find "
					"ORDER BY s.id DESC, p.programme_name, f.level",
					"@like", "%" + find + "%", "@find", find);
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 35;
				dataGridView1->Columns["Programme"]->FillWeight = 200;
				dataGridView1->Columns["Session"]->FillWeight = 110;
				dataGridView1->Columns["Level"]->FillWeight = 70;
				dataGridView1->Columns["To Register"]->FillWeight = 85;
				dataGridView1->Columns["To See Results"]->FillWeight = 85;
				dataGridView1->Columns["Students Paying"]->FillWeight = 85;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void LoadProgrammes()
		{
			try {
				AdminDb::FillCombo(cmbProgramme, nullptr,
					"SELECT id, CONCAT(programme_type, ' ', programme_name) AS name FROM programmes ORDER BY programme_name");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Newest session first
		void LoadSessions()
		{
			try {
				AdminDb::FillCombo(cmbSession, nullptr, "SELECT id, session_name FROM academic_sessions ORDER BY id DESC");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one fee into the boxes so it can be updated or deleted
		void LoadRecord(int id)
		{
			try {
				Fee^ fee = Fee::load(id);
				if (fee == nullptr) {
					MessageBox::Show("The Fee ID does not exist", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				globalFeeID = id;
				AdminDb::SelectId(cmbProgramme, fee->programmeID);
				AdminDb::SelectId(cmbSession, fee->sessionID);
				cmbLevel->SelectedIndex = -1;
				cmbLevel->SelectedItem = fee->level.ToString();
				txtAmount->Text = fee->amount.ToString("0.00");
				numRegistration->Value = Convert::ToDecimal(fee->minRegistrationPct);
				numResults->Value = Convert::ToDecimal(fee->minResultsPct);
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Builds a Fee from the boxes. Returns nullptr (after showing why) if something is missing.
		Fee^ FillFee()
		{
			if (AdminDb::IsNotPicked(cmbProgramme, "the Programme") || AdminDb::IsNotPicked(cmbSession, "the Academic Session")
				|| AdminDb::IsNotPicked(cmbLevel, "the Level") || AdminDb::IsMissing(txtAmount, "the Amount")) {
				return nullptr;
			}
			double amount = 0;
			if (!Double::TryParse(txtAmount->Text->Trim()->Replace(",", ""), amount)) {
				MessageBox::Show("The amount must be a number, e.g. 4500.00", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtAmount->Focus();
				return nullptr;
			}
			Fee^ fee = gcnew Fee();
			fee->id = globalFeeID;
			fee->programmeID = AdminDb::SelectedId(cmbProgramme);
			fee->sessionID = AdminDb::SelectedId(cmbSession);
			fee->level = Convert::ToInt32(cmbLevel->SelectedItem);
			fee->amount = Math::Round(amount, 2);
			fee->minRegistrationPct = Convert::ToDouble(numRegistration->Value);
			fee->minResultsPct = Convert::ToDouble(numResults->Value);
			return fee;
		}

		// The session starts on the active one, since that is the one fees are usually set for
		void ClearForm()
		{
			globalFeeID = 0;
			cmbProgramme->SelectedIndex = -1;
			AdminDb::SelectId(cmbSession, AdminDb::ActiveSessionId());
			cmbLevel->SelectedIndex = -1;
			txtAmount->Text = "";
			numRegistration->Value = Decimal(60);
			numResults->Value = Decimal(100);
			txtFind->Text = "";
		}

		// A rule broken in Admin (e.g. the amount is 0) is shown as it is, anything else as a database error
		void ShowProblem(Exception^ ex)
		{
			if (dynamic_cast<ArgumentException^>(ex) != nullptr) {
				MessageBox::Show(ex->Message, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
			else {
				AdminDb::ShowError(ex, "A fee is already set for this programme, session and level. Click it in the list to change it.",
					"Payments have already been recorded against this fee, so it can't be deleted.");
			}
		}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		Fee^ fee = FillFee();
		if (fee == nullptr) {
			return;
		}
		fee->id = 0;// Save always adds a new fee
		try {
			CurrentAdmin()->addFee(fee);
			MessageBox::Show("The fee is saved successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			ShowProblem(ex);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalFeeID == 0) {
			MessageBox::Show("No Fee selected. Click one in the list or use Find first.", "Select Fee",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		Fee^ fee = FillFee();
		if (fee == nullptr) {
			return;
		}
		try {
			CurrentAdmin()->updateFee(fee);
			MessageBox::Show("Update is successful");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			ShowProblem(ex);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalFeeID == 0) {
			MessageBox::Show("No Fee selected. Click one in the list or use Find first.", "Select Fee",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (MessageBox::Show("Delete this fee?", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			CurrentAdmin()->delFee(globalFeeID);
			MessageBox::Show("The fee is deleted successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			ShowProblem(ex);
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
			MessageBox::Show("No fee matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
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
