#pragma once
#include "user.h"
#include "AdminUser.h" 
#include "frmMain.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for admin, the admin sign in form
	/// </summary>
	public ref class admin : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		//String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";
		String^ ConnectionStr = "datasource = localhost; port=3306;"
		"username=root; password=; database=academicmanagement";

		admin(void)
		{
			InitializeComponent();
		}
		admin(User^ u)
		{
			InitializeComponent();
			
			user = gcnew Admin();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~admin()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::TextBox^ txtpassword;
	private: System::Windows::Forms::Button^ btnsubmit;
	private: System::Windows::Forms::Button^ btnback;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(admin::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->txtpassword = (gcnew System::Windows::Forms::TextBox());
			this->btnsubmit = (gcnew System::Windows::Forms::Button());
			this->btnback = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(150, 200);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(100, 56);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Email";
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(150, 300);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(158, 56);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Password";
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 19.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(300, 60);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(395, 94);
			this->label3->TabIndex = 2;
			this->label3->Text = L"Admin Sign In";
			// 
			// txtUsername
			// 
			this->txtUsername->Location = System::Drawing::Point(330, 212);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(463, 31);
			this->txtUsername->TabIndex = 3;
			// 
			// txtpassword
			// 
			this->txtpassword->Location = System::Drawing::Point(330, 312);
			this->txtpassword->Name = L"txtpassword";
			this->txtpassword->PasswordChar = '*';
			this->txtpassword->Size = System::Drawing::Size(463, 31);
			this->txtpassword->TabIndex = 4;
			this->txtpassword->UseSystemPasswordChar = true;
			// 
			// btnsubmit
			// 
			this->btnsubmit->BackColor = System::Drawing::Color::Firebrick;
			this->btnsubmit->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnsubmit->Location = System::Drawing::Point(400, 420);
			this->btnsubmit->Name = L"btnsubmit";
			this->btnsubmit->Size = System::Drawing::Size(175, 55);
			this->btnsubmit->TabIndex = 5;
			this->btnsubmit->Text = L"Submit";
			this->btnsubmit->UseVisualStyleBackColor = false;
			this->btnsubmit->Click += gcnew System::EventHandler(this, &admin::btnsubmit_Click);
			// 
			// btnback
			// 
			this->btnback->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnback->Location = System::Drawing::Point(850, 520);
			this->btnback->Name = L"btnback";
			this->btnback->Size = System::Drawing::Size(82, 41);
			this->btnback->TabIndex = 6;
			this->btnback->Text = L"Back";
			this->btnback->UseVisualStyleBackColor = true;
			this->btnback->Click += gcnew System::EventHandler(this, &admin::btnback_Click);
			// 
			// admin
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::White;
			this->BackgroundImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"$this.BackgroundImage")));
			this->BackgroundImageLayout = System::Windows::Forms::ImageLayout::Stretch;
			this->CancelButton = this->btnback;
			this->ClientSize = System::Drawing::Size(1146, 709);
			this->Controls->Add(this->btnback);
			this->Controls->Add(this->btnsubmit);
			this->Controls->Add(this->txtpassword);
			this->Controls->Add(this->txtUsername);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Fixed3D;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"admin";
			this->Text = L"Admin View";
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void btnback_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	private: System::Void btnsubmit_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ email = txtUsername->Text->Trim();
		String^ password = txtpassword->Text->Trim();

		// Check nothing was left empty
		bool isValid = true;
		if (email->Length == 0) {
			MessageBox::Show("Please enter your email");
			isValid = false;
		}
		if (password->Length == 0) {
			MessageBox::Show("Please enter your password");
			isValid = false;
		}

		if (isValid) {
			// Data is valid, now check the email and password against the users table
			try {
				sqlConn->ConnectionString = ConnectionStr;
				sqlConn->Open();
				sqlCmd->Connection = sqlConn;
				sqlCmd->Parameters->Clear();
				// admins makes sure the user really has an admin record, not just the admin role
				sqlCmd->CommandText = "SELECT users.* FROM users "
					"JOIN admins ON admins.user_id = users.id "
					"WHERE users.email = @email AND users.password_hash = @password "
					"AND users.role = 'admin' AND users.is_active = 1";
				sqlCmd->Parameters->AddWithValue("@email", email);
				sqlCmd->Parameters->AddWithValue("@password", password);// change if passwords get hashed in the sql
				sqlDR = sqlCmd->ExecuteReader();

				if (sqlDR->Read()) {
					// Admin found, fill in the user so the other forms know who signed in
					user->id = Convert::ToInt32(sqlDR["id"]);
					user->fName = sqlDR["first_name"]->ToString();
					user->lName = sqlDR["last_name"]->ToString();
					user->email = sqlDR["email"]->ToString();
					user->roleNum = 3;
					sqlDR->Close();
					sqlConn->Close();

					// Hide the sign in form and open the admin window
					this->Hide();
					ICPFinal::frmMain mainWindow(user);
					mainWindow.ShowDialog();
					this->Close();
				}
				else {
					sqlDR->Close();
					sqlConn->Close();
					MessageBox::Show("Email or password is incorrect");// no matching row
				}
			}
			catch (Exception^ ex) {
				MessageBox::Show("Login Failed " + ex->Message);
				sqlConn->Close();
			}
		}
	}
	};
}