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
	/// System Setup > Add Admin
	/// Creates admin accounts (a users row with role admin and an admins row) and lets you
	/// update, deactivate or reactivate them. You can't deactivate your own account.
	/// </summary>
	public ref class frmAdminAccount : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalAdminID = 0;// admins.id of the admin picked from the grid or Find, 0 means none
		int globalUserID = 0;// users.id of the same admin
		bool globalIsActive = true;
		String^ picturePath = AdminDb::DefaultPicture;// what goes in users.profile_picture
		String^ newPictureFile = nullptr;// a picture picked with Upload Photo, copied over on Save / Update

	public:
		frmAdminAccount(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminAccount(User^ u)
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
		~frmAdminAccount()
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
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::Label^ label11;
	private: System::Windows::Forms::Label^ lblPasswordHint;
	private: System::Windows::Forms::Label^ lblStatus;
	private: System::Windows::Forms::TextBox^ txtFirstName;
	private: System::Windows::Forms::TextBox^ txtLastName;
	private: System::Windows::Forms::TextBox^ txtOtherNames;
	private: System::Windows::Forms::TextBox^ txtEmail;
	private: System::Windows::Forms::TextBox^ txtPhone;
	private: System::Windows::Forms::TextBox^ txtStaffId;
	private: System::Windows::Forms::ComboBox^ cmbOffice;
	private: System::Windows::Forms::TextBox^ txtPassword;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDeactivate;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Button^ btnFind;
	private: System::Windows::Forms::Label^ lblPicture;
	private: System::Windows::Forms::PictureBox^ picProfile;
	private: System::Windows::Forms::Button^ btnBrowsePic;
	private: System::Windows::Forms::Button^ btnRemovePic;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminAccount::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->label11 = (gcnew System::Windows::Forms::Label());
			this->lblPasswordHint = (gcnew System::Windows::Forms::Label());
			this->lblStatus = (gcnew System::Windows::Forms::Label());
			this->txtFirstName = (gcnew System::Windows::Forms::TextBox());
			this->txtLastName = (gcnew System::Windows::Forms::TextBox());
			this->txtOtherNames = (gcnew System::Windows::Forms::TextBox());
			this->txtEmail = (gcnew System::Windows::Forms::TextBox());
			this->txtPhone = (gcnew System::Windows::Forms::TextBox());
			this->txtStaffId = (gcnew System::Windows::Forms::TextBox());
			this->cmbOffice = (gcnew System::Windows::Forms::ComboBox());
			this->txtPassword = (gcnew System::Windows::Forms::TextBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDeactivate = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->lblPicture = (gcnew System::Windows::Forms::Label());
			this->picProfile = (gcnew System::Windows::Forms::PictureBox());
			this->btnBrowsePic = (gcnew System::Windows::Forms::Button());
			this->btnRemovePic = (gcnew System::Windows::Forms::Button());
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picProfile))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(620, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(339, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Admin Accounts";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(60, 100);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(122, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"First Name:";
			//
			// txtFirstName
			//
			this->txtFirstName->Location = System::Drawing::Point(240, 96);
			this->txtFirstName->Name = L"txtFirstName";
			this->txtFirstName->Size = System::Drawing::Size(400, 31);
			this->txtFirstName->TabIndex = 2;
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(60, 160);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(121, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Last Name:";
			//
			// txtLastName
			//
			this->txtLastName->Location = System::Drawing::Point(240, 156);
			this->txtLastName->Name = L"txtLastName";
			this->txtLastName->Size = System::Drawing::Size(400, 31);
			this->txtLastName->TabIndex = 4;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(60, 220);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(139, 25);
			this->label4->TabIndex = 5;
			this->label4->Text = L"Other Names:";
			//
			// txtOtherNames
			//
			this->txtOtherNames->Location = System::Drawing::Point(240, 216);
			this->txtOtherNames->Name = L"txtOtherNames";
			this->txtOtherNames->Size = System::Drawing::Size(400, 31);
			this->txtOtherNames->TabIndex = 6;
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(60, 280);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(71, 25);
			this->label5->TabIndex = 7;
			this->label5->Text = L"Email:";
			//
			// txtEmail
			//
			this->txtEmail->Location = System::Drawing::Point(240, 276);
			this->txtEmail->Name = L"txtEmail";
			this->txtEmail->Size = System::Drawing::Size(400, 31);
			this->txtEmail->TabIndex = 8;
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(60, 340);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(80, 25);
			this->label6->TabIndex = 9;
			this->label6->Text = L"Phone:";
			//
			// txtPhone
			//
			this->txtPhone->Location = System::Drawing::Point(240, 336);
			this->txtPhone->Name = L"txtPhone";
			this->txtPhone->Size = System::Drawing::Size(400, 31);
			this->txtPhone->TabIndex = 10;
			//
			// label7
			//
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(700, 100);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(99, 25);
			this->label7->TabIndex = 11;
			this->label7->Text = L"Staff ID:";
			//
			// txtStaffId
			//
			this->txtStaffId->Location = System::Drawing::Point(880, 96);
			this->txtStaffId->Name = L"txtStaffId";
			this->txtStaffId->Size = System::Drawing::Size(400, 31);
			this->txtStaffId->TabIndex = 12;
			//
			// label8
			//
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(700, 160);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(129, 25);
			this->label8->TabIndex = 13;
			this->label8->Text = L"Office Title:";
			//
			// cmbOffice
			//
			this->cmbOffice->FormattingEnabled = true;
			this->cmbOffice->Items->AddRange(gcnew cli::array< System::Object^  >(4) {
				L"Academic Registrar", L"Exams Officer", L"Finance Officer",
					L"System Admin"
			});
			this->cmbOffice->Location = System::Drawing::Point(880, 156);
			this->cmbOffice->Name = L"cmbOffice";
			this->cmbOffice->Size = System::Drawing::Size(400, 33);
			this->cmbOffice->TabIndex = 14;
			//
			// label9
			//
			this->label9->AutoSize = true;
			this->label9->Location = System::Drawing::Point(700, 220);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(112, 25);
			this->label9->TabIndex = 15;
			this->label9->Text = L"Password:";
			//
			// txtPassword
			//
			this->txtPassword->Location = System::Drawing::Point(880, 216);
			this->txtPassword->Name = L"txtPassword";
			this->txtPassword->Size = System::Drawing::Size(400, 31);
			this->txtPassword->TabIndex = 16;
			this->txtPassword->UseSystemPasswordChar = true;
			//
			// lblPasswordHint
			//
			this->lblPasswordHint->AutoSize = true;
			this->lblPasswordHint->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 6.5F, System::Drawing::FontStyle::Italic, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblPasswordHint->ForeColor = System::Drawing::Color::DimGray;
			this->lblPasswordHint->Location = System::Drawing::Point(880, 250);
			this->lblPasswordHint->Name = L"lblPasswordHint";
			this->lblPasswordHint->Size = System::Drawing::Size(360, 20);
			this->lblPasswordHint->TabIndex = 17;
			this->lblPasswordHint->Text = L"Required for a new admin. On Update, leave blank to keep it.";
			//
			// label10
			//
			this->label10->AutoSize = true;
			this->label10->Location = System::Drawing::Point(700, 280);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(97, 25);
			this->label10->TabIndex = 18;
			this->label10->Text = L"Account:";
			//
			// lblStatus
			//
			this->lblStatus->AutoSize = true;
			this->lblStatus->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 7.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblStatus->Location = System::Drawing::Point(880, 280);
			this->lblStatus->Name = L"lblStatus";
			this->lblStatus->Size = System::Drawing::Size(20, 25);
			this->lblStatus->TabIndex = 19;
			this->lblStatus->Text = L"-";
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(380, 410);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 20;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(520, 410);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 21;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnUpdate_Click);
			//
			// btnDeactivate
			//
			this->btnDeactivate->Location = System::Drawing::Point(660, 410);
			this->btnDeactivate->Name = L"btnDeactivate";
			this->btnDeactivate->Size = System::Drawing::Size(160, 40);
			this->btnDeactivate->TabIndex = 22;
			this->btnDeactivate->Text = L"Deactivate";
			this->btnDeactivate->UseVisualStyleBackColor = true;
			this->btnDeactivate->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnDeactivate_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(844, 410);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 23;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(984, 410);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 24;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 480);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1460, 400);
			this->panel1->TabIndex = 25;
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
			this->dataGridView1->Size = System::Drawing::Size(1420, 360);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminAccount::dataGridView1_CellClick);
			//
			// label11
			//
			this->label11->AutoSize = true;
			this->label11->Location = System::Drawing::Point(420, 914);
			this->label11->Name = L"label11";
			this->label11->Size = System::Drawing::Size(130, 25);
			this->label11->TabIndex = 26;
			this->label11->Text = L"Find Admin:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(620, 910);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(320, 31);
			this->txtFind->TabIndex = 27;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(970, 906);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 28;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnFind_Click);
			//
			// lblPicture
			//
			this->lblPicture->AutoSize = true;
			this->lblPicture->Location = System::Drawing::Point(1320, 64);
			this->lblPicture->Name = L"lblPicture";
			this->lblPicture->Size = System::Drawing::Size(146, 25);
			this->lblPicture->TabIndex = 29;
			this->lblPicture->Text = L"Profile Picture";
			//
			// picProfile
			//
			this->picProfile->BackColor = System::Drawing::Color::White;
			this->picProfile->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->picProfile->Location = System::Drawing::Point(1320, 96);
			this->picProfile->Name = L"picProfile";
			this->picProfile->Size = System::Drawing::Size(200, 220);
			this->picProfile->SizeMode = System::Windows::Forms::PictureBoxSizeMode::Zoom;
			this->picProfile->TabIndex = 30;
			this->picProfile->TabStop = false;
			//
			// btnBrowsePic
			//
			this->btnBrowsePic->Location = System::Drawing::Point(1320, 330);
			this->btnBrowsePic->Name = L"btnBrowsePic";
			this->btnBrowsePic->Size = System::Drawing::Size(200, 40);
			this->btnBrowsePic->TabIndex = 31;
			this->btnBrowsePic->Text = L"Upload Photo...";
			this->btnBrowsePic->UseVisualStyleBackColor = true;
			this->btnBrowsePic->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnBrowsePic_Click);
			//
			// btnRemovePic
			//
			this->btnRemovePic->Location = System::Drawing::Point(1320, 380);
			this->btnRemovePic->Name = L"btnRemovePic";
			this->btnRemovePic->Size = System::Drawing::Size(200, 40);
			this->btnRemovePic->TabIndex = 32;
			this->btnRemovePic->Text = L"Remove Photo";
			this->btnRemovePic->UseVisualStyleBackColor = true;
			this->btnRemovePic->Click += gcnew System::EventHandler(this, &frmAdminAccount::btnRemovePic_Click);
			//
			// frmAdminAccount
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1580, 980);
			this->Controls->Add(this->btnRemovePic);
			this->Controls->Add(this->btnBrowsePic);
			this->Controls->Add(this->picProfile);
			this->Controls->Add(this->lblPicture);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label11);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDeactivate);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->lblStatus);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->lblPasswordHint);
			this->Controls->Add(this->txtPassword);
			this->Controls->Add(this->label9);
			this->Controls->Add(this->cmbOffice);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->txtStaffId);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->txtPhone);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->txtEmail);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->txtOtherNames);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->txtLastName);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->txtFirstName);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminAccount";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Admin Accounts";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->picProfile))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Fills the grid. find matches part of the name, email or staff ID, "" shows everything
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT a.id AS 'ID', a.staff_id AS 'Staff ID', CONCAT(u.first_name, ' ', u.last_name) AS 'Name', "
					"u.email AS 'Email', IFNULL(u.phone, '') AS 'Phone', a.office_title AS 'Office', "
					"IF(u.is_active = 1, 'Active', 'Inactive') AS 'Account' "
					"FROM admins a JOIN users u ON u.id = a.user_id "
					"WHERE CONCAT(u.first_name, ' ', u.last_name) LIKE @like OR u.email LIKE @like OR a.staff_id LIKE @like "
					"ORDER BY u.first_name, u.last_name",
					"@like", "%" + find + "%");
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 30;
				dataGridView1->Columns["Email"]->FillWeight = 150;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one admin into the boxes so they can be updated or deactivated
		void LoadRecord(int adminID)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT a.user_id, a.staff_id, a.office_title, u.first_name, u.last_name, "
					"IFNULL(u.other_names, '') AS other_names, u.email, IFNULL(u.phone, '') AS phone, u.is_active, "
					"IFNULL(u.profile_picture, '') AS profile_picture "
					"FROM admins a JOIN users u ON u.id = a.user_id WHERE a.id = @id", "@id", adminID);
				if (dt->Rows->Count == 0) {
					MessageBox::Show("That admin does not exist", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DataRow^ row = dt->Rows[0];
				globalAdminID = adminID;
				globalUserID = Convert::ToInt32(row["user_id"]);
				globalIsActive = Convert::ToInt32(row["is_active"]) == 1;
				txtFirstName->Text = row["first_name"]->ToString();
				txtLastName->Text = row["last_name"]->ToString();
				txtOtherNames->Text = row["other_names"]->ToString();
				txtEmail->Text = row["email"]->ToString();
				txtPhone->Text = row["phone"]->ToString();
				txtStaffId->Text = row["staff_id"]->ToString();
				cmbOffice->Text = row["office_title"]->ToString();
				txtPassword->Text = "";
				picturePath = row["profile_picture"]->ToString();
				if (picturePath->Length == 0) {
					picturePath = AdminDb::DefaultPicture;
				}
				newPictureFile = nullptr;
				AdminDb::ShowPicture(picProfile, picturePath);
				ShowStatus();
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Shows Active / Inactive and sets the button to the opposite action
		void ShowStatus()
		{
			if (globalAdminID == 0) {
				lblStatus->Text = "-";
				lblStatus->ForeColor = System::Drawing::SystemColors::ControlText;
				btnDeactivate->Text = "Deactivate";
				return;
			}
			lblStatus->Text = globalIsActive ? "Active" : "Inactive";
			lblStatus->ForeColor = globalIsActive ? System::Drawing::Color::DarkGreen : System::Drawing::Color::Firebrick;
			btnDeactivate->Text = globalIsActive ? "Deactivate" : "Reactivate";
		}

		void ClearForm()
		{
			globalAdminID = 0;
			globalUserID = 0;
			globalIsActive = true;
			txtFirstName->Text = "";
			txtLastName->Text = "";
			txtOtherNames->Text = "";
			txtEmail->Text = "";
			txtPhone->Text = "";
			txtStaffId->Text = "";
			cmbOffice->Text = "";
			txtPassword->Text = "";
			txtFind->Text = "";
			picturePath = AdminDb::DefaultPicture;
			newPictureFile = nullptr;
			AdminDb::ShowPicture(picProfile, picturePath);
			ShowStatus();
		}

		// Copies a newly picked photo into uploads/avatars and returns the path to save in users.profile_picture
		String^ PictureToSave()
		{
			if (newPictureFile != nullptr) {
				picturePath = AdminDb::SavePicture(newPictureFile);
				newPictureFile = nullptr;// copied, so a retry after an error doesn't copy it again
			}
			return picturePath;
		}

		// Checks the boxes before Save or Update. The password is only required for a new admin.
		bool IsValid(bool passwordRequired)
		{
			if (AdminDb::IsMissing(txtFirstName, "the First Name")) {
				return false;
			}
			if (AdminDb::IsMissing(txtLastName, "the Last Name")) {
				return false;
			}
			if (AdminDb::IsMissing(txtEmail, "the Email")) {
				return false;
			}
			if (!AdminDb::IsValidEmail(txtEmail->Text->Trim())) {
				MessageBox::Show("Please enter a valid email address", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtEmail->Focus();
				return false;
			}
			if (AdminDb::IsMissing(txtStaffId, "the Staff ID")) {
				return false;
			}
			if (AdminDb::IsMissing(cmbOffice, "the Office Title")) {
				return false;
			}
			if (passwordRequired && AdminDb::IsMissing(txtPassword, "a Password")) {
				return false;
			}
			if (txtPassword->Text->Length > 0 && txtPassword->Text->Length < 6) {
				MessageBox::Show("The password must be at least 6 characters", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtPassword->Focus();
				return false;
			}
			return true;
		}

	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (!IsValid(true)) {
			return;
		}
		// users row first, then the admins row that points at it
		MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
		MySqlTransaction^ trans = nullptr;
		try {
			String^ picture = PictureToSave();
			conn->Open();
			trans = conn->BeginTransaction();
			long long userID = AdminDb::ExecuteIn(conn, trans,
				"INSERT INTO users (first_name, last_name, other_names, email, phone, password_hash, role, is_active, profile_picture) "
				"VALUES (@first, @last, @other, @email, @phone, @password, 'admin', 1, @picture)",
				"@first", txtFirstName->Text->Trim(), "@last", txtLastName->Text->Trim(),
				"@other", AdminDb::NullIfEmpty(txtOtherNames->Text), "@email", txtEmail->Text->Trim(),
				"@phone", AdminDb::NullIfEmpty(txtPhone->Text),
				"@password", txtPassword->Text,// plain text, the same as the sign in forms check
				"@picture", picture);
			AdminDb::ExecuteIn(conn, trans,
				"INSERT INTO admins (user_id, staff_id, office_title) VALUES (@user, @staff, @office)",
				"@user", userID, "@staff", txtStaffId->Text->Trim(), "@office", cmbOffice->Text->Trim());
			trans->Commit();
			MessageBox::Show("Admin " + txtFirstName->Text->Trim() + " " + txtLastName->Text->Trim() + " is saved successfully.\n\n"
				"They can now sign in as an Admin with " + txtEmail->Text->Trim() + ".");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::Rollback(trans);
			AdminDb::ShowError(ex, "That email or staff ID is already in use", nullptr);
		}
		finally {
			conn->Close();
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalAdminID == 0) {
			MessageBox::Show("No admin selected. Click one in the list or use Find first.", "Select Admin",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (!IsValid(false)) {
			return;
		}
		MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
		MySqlTransaction^ trans = nullptr;
		try {
			String^ picture = PictureToSave();
			conn->Open();
			trans = conn->BeginTransaction();
			AdminDb::ExecuteIn(conn, trans,
				"UPDATE users SET first_name = @first, last_name = @last, other_names = @other, email = @email, phone = @phone, "
				"profile_picture = @picture WHERE id = @user",
				"@first", txtFirstName->Text->Trim(), "@last", txtLastName->Text->Trim(),
				"@other", AdminDb::NullIfEmpty(txtOtherNames->Text), "@email", txtEmail->Text->Trim(),
				"@phone", AdminDb::NullIfEmpty(txtPhone->Text), "@picture", picture, "@user", globalUserID);
			if (txtPassword->Text->Length > 0) {
				AdminDb::ExecuteIn(conn, trans, "UPDATE users SET password_hash = @password WHERE id = @user",
					"@password", txtPassword->Text, "@user", globalUserID);
			}
			AdminDb::ExecuteIn(conn, trans,
				"UPDATE admins SET staff_id = @staff, office_title = @office WHERE id = @id",
				"@staff", txtStaffId->Text->Trim(), "@office", cmbOffice->Text->Trim(), "@id", globalAdminID);
			trans->Commit();
			MessageBox::Show("Update is successful");
			ClearForm();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::Rollback(trans);
			AdminDb::ShowError(ex, "That email or staff ID is already in use", nullptr);
		}
		finally {
			conn->Close();
		}
	}
	private: System::Void btnDeactivate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalAdminID == 0) {
			MessageBox::Show("No admin selected. Click one in the list or use Find first.", "Select Admin",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (globalUserID == user->id && globalIsActive) {
			MessageBox::Show("You can't deactivate the account you are signed in with", "Not Allowed",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		bool activate = !globalIsActive;
		String^ name = txtFirstName->Text->Trim() + " " + txtLastName->Text->Trim();
		String^ question = activate
			? "Reactivate " + name + "? They will be able to sign in again."
			: "Deactivate " + name + "? They will no longer be able to sign in.";
		if (MessageBox::Show(question, "Confirm", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			AdminDb::Execute("UPDATE users SET is_active = @active WHERE id = @user", "@active", activate ? 1 : 0, "@user", globalUserID);
			MessageBox::Show(name + (activate ? " has been reactivated" : " has been deactivated"));
			LoadRecord(globalAdminID);
			LoadData(txtFind->Text->Trim());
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
			MessageBox::Show("No admin matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}
	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) {
			return;// header row
		}
		LoadRecord(Convert::ToInt32(dataGridView1->Rows[e->RowIndex]->Cells["ID"]->Value));
	}
	// Shows the chosen photo straight away. It is only copied into uploads/avatars on Save / Update.
	private: System::Void btnBrowsePic_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ file = AdminDb::BrowsePicture();
		if (file != nullptr) {
			newPictureFile = file;
			picProfile->ImageLocation = file;
		}
	}
	// Goes back to the default picture (saved on Save / Update)
	private: System::Void btnRemovePic_Click(System::Object^ sender, System::EventArgs^ e) {
		newPictureFile = nullptr;
		picturePath = AdminDb::DefaultPicture;
		AdminDb::ShowPicture(picProfile, picturePath);
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
