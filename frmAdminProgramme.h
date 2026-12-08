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
	/// System Setup > Add Programs
	/// Add, update and delete academic programmes under a department.
	/// </summary>
	public ref class frmAdminProgramme : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalProgID = 0;// programme picked from the grid or Find, 0 means none

	public:
		frmAdminProgramme(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminProgramme(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			LoadDepartments();
			LoadData("");
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminProgramme()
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
	private: System::Windows::Forms::ComboBox^ cmbDepartment;
	private: System::Windows::Forms::TextBox^ txtProgramme;
	private: System::Windows::Forms::ComboBox^ cmbType;
	private: System::Windows::Forms::NumericUpDown^ numNormal;
	private: System::Windows::Forms::NumericUpDown^ numMax;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminProgramme::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->cmbDepartment = (gcnew System::Windows::Forms::ComboBox());
			this->txtProgramme = (gcnew System::Windows::Forms::TextBox());
			this->cmbType = (gcnew System::Windows::Forms::ComboBox());
			this->numNormal = (gcnew System::Windows::Forms::NumericUpDown());
			this->numMax = (gcnew System::Windows::Forms::NumericUpDown());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numNormal))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numMax))->BeginInit();
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(460, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(389, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Academic Programmes";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(200, 94);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(129, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Department:";
			//
			// cmbDepartment
			//
			this->cmbDepartment->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbDepartment->FormattingEnabled = true;
			this->cmbDepartment->Location = System::Drawing::Point(480, 90);
			this->cmbDepartment->Name = L"cmbDepartment";
			this->cmbDepartment->Size = System::Drawing::Size(600, 33);
			this->cmbDepartment->TabIndex = 2;
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(200, 154);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(195, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Programme Name:";
			//
			// txtProgramme
			//
			this->txtProgramme->Location = System::Drawing::Point(480, 150);
			this->txtProgramme->Name = L"txtProgramme";
			this->txtProgramme->Size = System::Drawing::Size(600, 31);
			this->txtProgramme->TabIndex = 4;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(200, 214);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(181, 25);
			this->label4->TabIndex = 5;
			this->label4->Text = L"Programme Type:";
			//
			// cmbType
			//
			this->cmbType->FormattingEnabled = true;
			this->cmbType->Items->AddRange(gcnew cli::array< System::Object^  >(7) {
				L"BA", L"BSc", L"MA", L"MSc", L"MPhil", L"PhD",
					L"Diploma"
			});
			this->cmbType->Location = System::Drawing::Point(480, 210);
			this->cmbType->Name = L"cmbType";
			this->cmbType->Size = System::Drawing::Size(240, 33);
			this->cmbType->TabIndex = 6;
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(200, 274);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(237, 25);
			this->label5->TabIndex = 7;
			this->label5->Text = L"Normal Duration (years):";
			//
			// numNormal
			//
			this->numNormal->Location = System::Drawing::Point(480, 270);
			this->numNormal->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
			this->numNormal->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numNormal->Name = L"numNormal";
			this->numNormal->Size = System::Drawing::Size(120, 31);
			this->numNormal->TabIndex = 8;
			this->numNormal->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 4, 0, 0, 0 });
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(640, 274);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(220, 25);
			this->label6->TabIndex = 9;
			this->label6->Text = L"Maximum Duration (years):";
			//
			// numMax
			//
			this->numMax->Location = System::Drawing::Point(940, 270);
			this->numMax->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 15, 0, 0, 0 });
			this->numMax->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
			this->numMax->Name = L"numMax";
			this->numMax->Size = System::Drawing::Size(120, 31);
			this->numMax->TabIndex = 10;
			this->numMax->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 6, 0, 0, 0 });
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(300, 340);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 11;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminProgramme::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(440, 340);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 12;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminProgramme::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->Location = System::Drawing::Point(580, 340);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(116, 40);
			this->btnDelete->TabIndex = 13;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmAdminProgramme::btnDelete_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(720, 340);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 14;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminProgramme::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(860, 340);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 15;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminProgramme::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 410);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1180, 400);
			this->panel1->TabIndex = 16;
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
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminProgramme::dataGridView1_CellClick);
			//
			// label7
			//
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(300, 840);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(179, 25);
			this->label7->TabIndex = 17;
			this->label7->Text = L"Find Programme:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(500, 836);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(320, 31);
			this->txtFind->TabIndex = 18;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(850, 832);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 19;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminProgramme::btnFind_Click);
			//
			// frmAdminProgramme
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1300, 910);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->numMax);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->numNormal);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->cmbType);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->txtProgramme);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->cmbDepartment);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminProgramme";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Programmes";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numNormal))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->numMax))->EndInit();
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Fills the grid. find matches part of the programme or department name, "" shows everything
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT p.id AS 'ID', p.programme_name AS 'Programme', p.programme_type AS 'Type', "
					"d.department_name AS 'Department', p.normal_duration_years AS 'Normal Years', "
					"p.max_duration_years AS 'Max Years', "
					"(SELECT COUNT(*) FROM students s WHERE s.programme_id = p.id) AS 'Students' "
					"FROM programmes p "
					"JOIN department d ON d.id = p.department_id "
					"WHERE p.programme_name LIKE @like OR d.department_name LIKE @like OR CAST(p.id AS CHAR) = @find "
					"ORDER BY p.id DESC",
					"@like", "%" + find + "%", "@find", find);
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 25;
				dataGridView1->Columns["Programme"]->FillWeight = 180;
				dataGridView1->Columns["Department"]->FillWeight = 160;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void LoadDepartments()
		{
			try {
				AdminDb::FillCombo(cmbDepartment, nullptr,
					"SELECT id, department_name FROM department ORDER BY department_name");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one programme into the boxes so it can be updated or deleted
		void LoadRecord(int id)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT department_id, programme_name, programme_type, normal_duration_years, max_duration_years "
					"FROM programmes WHERE id = @id", "@id", id);
				if (dt->Rows->Count == 0) {
					MessageBox::Show("The Programme ID does not exist", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DataRow^ row = dt->Rows[0];
				globalProgID = id;
				AdminDb::SelectId(cmbDepartment, Convert::ToInt32(row["department_id"]));
				txtProgramme->Text = row["programme_name"]->ToString();
				cmbType->Text = row["programme_type"]->ToString();
				numNormal->Value = Convert::ToDecimal(row["normal_duration_years"]);
				numMax->Value = Convert::ToDecimal(row["max_duration_years"]);
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void ClearForm()
		{
			globalProgID = 0;
			cmbDepartment->SelectedIndex = -1;
			txtProgramme->Text = "";
			cmbType->Text = "";
			numNormal->Value = 4;
			numMax->Value = 6;
			txtFind->Text = "";
		}

		// Checks the boxes before Save or Update
		bool IsValid()
		{
			if (AdminDb::IsNotPicked(cmbDepartment, "a Department")) {
				return false;
			}
			if (AdminDb::IsMissing(txtProgramme, "the Programme name")) {
				return false;
			}
			if (AdminDb::IsMissing(cmbType, "the Programme type, e.g. BSc")) {
				return false;
			}
			if (numMax->Value < numNormal->Value) {
				MessageBox::Show("The maximum duration can't be shorter than the normal duration", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		// True if another programme in the same department already has this name
		bool NameTaken(int deptID, String^ name, int exceptID)
		{
			return Convert::ToInt32(AdminDb::Scalar(
				"SELECT COUNT(*) FROM programmes WHERE department_id = @dept AND programme_name = @name AND id <> @id",
				"@dept", deptID, "@name", name, "@id", exceptID)) > 0;
		}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsValid()) {
			return;
		}
		int deptID = AdminDb::SelectedId(cmbDepartment);
		String^ name = txtProgramme->Text->Trim();
		try {
			if (NameTaken(deptID, name, 0)) {
				MessageBox::Show("That department already has a programme with this name", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			AdminDb::Execute(
				"INSERT INTO programmes (department_id, programme_name, programme_type, normal_duration_years, max_duration_years) "
				"VALUES (@dept, @name, @type, @normal, @max)",
				"@dept", deptID, "@name", name, "@type", cmbType->Text->Trim(),
				"@normal", Decimal::ToInt32(numNormal->Value), "@max", Decimal::ToInt32(numMax->Value));
			MessageBox::Show("Programme is saved successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, nullptr, nullptr);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalProgID == 0) {
			MessageBox::Show("No Programme selected. Click one in the list or use Find first.", "Select Programme",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (!IsValid()) {
			return;
		}
		int deptID = AdminDb::SelectedId(cmbDepartment);
		String^ name = txtProgramme->Text->Trim();
		try {
			if (NameTaken(deptID, name, globalProgID)) {
				MessageBox::Show("That department already has a programme with this name", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			AdminDb::Execute(
				"UPDATE programmes SET department_id = @dept, programme_name = @name, programme_type = @type, "
				"normal_duration_years = @normal, max_duration_years = @max WHERE id = @id",
				"@dept", deptID, "@name", name, "@type", cmbType->Text->Trim(),
				"@normal", Decimal::ToInt32(numNormal->Value), "@max", Decimal::ToInt32(numMax->Value), "@id", globalProgID);
			MessageBox::Show("Update is successful");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, nullptr, nullptr);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalProgID == 0) {
			MessageBox::Show("No Programme selected. Click one in the list or use Find first.", "Select Programme",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		// programme_courses rows are removed with the programme (ON DELETE CASCADE)
		if (MessageBox::Show("Delete the programme " + txtProgramme->Text->Trim() + "?\n\n"
			"Its course placements will be removed too.", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			AdminDb::Execute("DELETE FROM programmes WHERE id = @id", "@id", globalProgID);
			MessageBox::Show("The programme is deleted successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, nullptr, "Students are still registered on this programme, so it can't be deleted.");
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
			MessageBox::Show("No programme matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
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
