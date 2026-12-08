#pragma once
#include "user.h"
#include "adminDb.h"
#include "AdminUser.h" 

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// System Setup > Add Department
	/// Add, update and delete departments and pick the head of department.
	/// </summary>
	public ref class frmAdminDepartment : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalDeptID = 0;// department picked from the grid or Find, 0 means none

	public:
		frmAdminDepartment(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminDepartment(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			LoadLecturers();
			LoadData("");
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminDepartment()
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
	private: System::Windows::Forms::TextBox^ txtDepartment;
	private: System::Windows::Forms::ComboBox^ cmbHOD;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminDepartment::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->txtDepartment = (gcnew System::Windows::Forms::TextBox());
			this->cmbHOD = (gcnew System::Windows::Forms::ComboBox());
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
			this->label1->Location = System::Drawing::Point(520, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(229, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Departments";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(200, 100);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(190, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Department Name:";
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(200, 160);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(212, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Head of Department:";
			//
			// txtDepartment
			//
			this->txtDepartment->Location = System::Drawing::Point(480, 96);
			this->txtDepartment->Name = L"txtDepartment";
			this->txtDepartment->Size = System::Drawing::Size(600, 31);
			this->txtDepartment->TabIndex = 2;
			//
			// cmbHOD
			//
			this->cmbHOD->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbHOD->FormattingEnabled = true;
			this->cmbHOD->Location = System::Drawing::Point(480, 156);
			this->cmbHOD->Name = L"cmbHOD";
			this->cmbHOD->Size = System::Drawing::Size(600, 33);
			this->cmbHOD->TabIndex = 4;
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(300, 230);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 5;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminDepartment::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(440, 230);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 6;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminDepartment::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->Location = System::Drawing::Point(580, 230);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(116, 40);
			this->btnDelete->TabIndex = 7;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmAdminDepartment::btnDelete_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(720, 230);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 8;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminDepartment::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(860, 230);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 9;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminDepartment::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 300);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1180, 420);
			this->panel1->TabIndex = 10;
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
			this->dataGridView1->Size = System::Drawing::Size(1140, 380);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminDepartment::dataGridView1_CellClick);
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(300, 760);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(180, 25);
			this->label4->TabIndex = 11;
			this->label4->Text = L"Find Department:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(500, 756);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(320, 31);
			this->txtFind->TabIndex = 12;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(850, 752);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 13;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminDepartment::btnFind_Click);
			//
			// frmAdminDepartment
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1300, 830);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->cmbHOD);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->txtDepartment);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminDepartment";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Department";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Fills the grid. find matches part of the name or the exact id, "" shows everything
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT d.id AS 'ID', d.department_name AS 'Department', "
					"IFNULL(CONCAT(IFNULL(CONCAT(l.academic_title, ' '), ''), u.first_name, ' ', u.last_name), '-') AS 'Head of Department', "
					"DATE_FORMAT(d.created_at, '%d %b %Y') AS 'Created' "
					"FROM department d "
					"LEFT JOIN lecturers l ON l.id = d.hod_lecturer_id "
					"LEFT JOIN users u ON u.id = l.user_id "
					"WHERE d.department_name LIKE @like OR CAST(d.id AS CHAR) = @find "
					"ORDER BY d.id DESC",
					"@like", "%" + find + "%", "@find", find);
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 25;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Lecturers for the Head of Department dropdown
		void LoadLecturers()
		{
			try {
				AdminDb::FillCombo(cmbHOD, "(None)",
					"SELECT l.id, CONCAT(IFNULL(CONCAT(l.academic_title, ' '), ''), u.first_name, ' ', u.last_name, ' (', l.staff_id, ')') AS name "
					"FROM lecturers l JOIN users u ON u.id = l.user_id "
					"ORDER BY u.first_name, u.last_name");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one department into the boxes so it can be updated or deleted
		void LoadRecord(int id)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT department_name, IFNULL(hod_lecturer_id, 0) AS hod FROM department WHERE id = @id", "@id", id);
				if (dt->Rows->Count == 0) {
					MessageBox::Show("The Department ID does not exist", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				globalDeptID = id;
				txtDepartment->Text = dt->Rows[0]["department_name"]->ToString();
				AdminDb::SelectId(cmbHOD, Convert::ToInt32(dt->Rows[0]["hod"]));
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void ClearForm()
		{
			globalDeptID = 0;
			txtDepartment->Text = "";
			cmbHOD->SelectedIndex = -1;
			txtFind->Text = "";
		}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (AdminDb::IsMissing(txtDepartment, "the Department name")) {
			return;
		}
		String^ name = txtDepartment->Text->Trim();
		try {
			if (Convert::ToInt32(AdminDb::Scalar("SELECT COUNT(*) FROM department WHERE department_name = @name", "@name", name)) > 0) {
				MessageBox::Show("Department already exists", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			AdminDb::Execute("INSERT INTO department (department_name, hod_lecturer_id) VALUES (@name, @hod)",
				"@name", name, "@hod", AdminDb::NullIfZero(AdminDb::SelectedId(cmbHOD)));
			MessageBox::Show("Department is saved successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, "Department already exists", nullptr);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalDeptID == 0) {
			MessageBox::Show("No Department selected. Click one in the list or use Find first.", "Select Department",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (AdminDb::IsMissing(txtDepartment, "the Department name")) {
			return;
		}
		String^ name = txtDepartment->Text->Trim();
		try {
			if (Convert::ToInt32(AdminDb::Scalar("SELECT COUNT(*) FROM department WHERE department_name = @name AND id <> @id",
				"@name", name, "@id", globalDeptID)) > 0) {
				MessageBox::Show("Another department already has that name", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
			AdminDb::Execute("UPDATE department SET department_name = @name, hod_lecturer_id = @hod WHERE id = @id",
				"@name", name, "@hod", AdminDb::NullIfZero(AdminDb::SelectedId(cmbHOD)), "@id", globalDeptID);
			MessageBox::Show("Update is successful");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, "Another department already has that name", nullptr);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalDeptID == 0) {
			MessageBox::Show("No Department selected. Click one in the list or use Find first.", "Select Department",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (MessageBox::Show("Delete the department " + txtDepartment->Text->Trim() + "?", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			
			Admin^ a = safe_cast<Admin^>(user);
			a->delDept(globalDeptID);
			MessageBox::Show("The department is deleted successfully");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::ShowError(ex, nullptr, "This department still has programmes or lecturers. Move or delete them first.");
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
			MessageBox::Show("No department matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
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
