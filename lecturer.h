#pragma once
#include "user.h"
#include "FacultyUser.h" // CHANGED: added to use the new child class
#include "lecturerpage.h"
#include "mainLogin.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;



	/// <summary>
	/// Summary for lecturer
	/// </summary>
	public ref class lecturer : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDt = gcnew DataTable();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4; CharSet=utf8mb4;";

		lecturer(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		lecturer(User^ u)
		{
			InitializeComponent();
			// CHANGED: was 'user = u;'. Sign-in now fills a Faculty object, which is passed on to the next pages
			user = gcnew Faculty();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~lecturer()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ColorDialog^ colorDialog1;
	protected:
	private: System::Windows::Forms::ColorDialog^ colorDialog2;
	private: System::Windows::Forms::TextBox^ txtpassword;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::ContextMenuStrip^ contextMenuStrip1;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Button^ btnback;
	private: System::Windows::Forms::Button^ btnsubmit;
	private: System::Windows::Forms::PictureBox^ pictureBox2;
	private: System::ComponentModel::IContainer^ components;

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->components = (gcnew System::ComponentModel::Container());
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(lecturer::typeid));
			this->colorDialog1 = (gcnew System::Windows::Forms::ColorDialog());
			this->colorDialog2 = (gcnew System::Windows::Forms::ColorDialog());
			this->txtpassword = (gcnew System::Windows::Forms::TextBox());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->contextMenuStrip1 = (gcnew System::Windows::Forms::ContextMenuStrip(this->components));
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->btnback = (gcnew System::Windows::Forms::Button());
			this->btnsubmit = (gcnew System::Windows::Forms::Button());
			this->pictureBox2 = (gcnew System::Windows::Forms::PictureBox());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->BeginInit();
			this->SuspendLayout();
			// 
			// txtpassword
			// 
			this->txtpassword->Location = System::Drawing::Point(391, 642);
			this->txtpassword->Name = L"txtpassword";
			this->txtpassword->PasswordChar = '*';
			this->txtpassword->Size = System::Drawing::Size(445, 31);
			this->txtpassword->TabIndex = 12;
			this->txtpassword->UseSystemPasswordChar = true;
			this->txtpassword->TextChanged += gcnew System::EventHandler(this, &lecturer::txtpassword_TextChanged);
			// 
			// txtUsername
			// 
			this->txtUsername->Location = System::Drawing::Point(373, 467);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(463, 31);
			this->txtUsername->TabIndex = 11;
			this->txtUsername->TextChanged += gcnew System::EventHandler(this, &lecturer::txtUsername_TextChanged);
			// 
			// label2
			// 
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(289, 594);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(158, 56);
			this->label2->TabIndex = 10;
			this->label2->Text = L"Password";
			this->label2->Click += gcnew System::EventHandler(this, &lecturer::label2_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(289, 420);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(100, 56);
			this->label1->TabIndex = 9;
			this->label1->Text = L"Email";
			this->label1->Click += gcnew System::EventHandler(this, &lecturer::label1_Click);
			// 
			// contextMenuStrip1
			// 
			this->contextMenuStrip1->ImageScalingSize = System::Drawing::Size(32, 32);
			this->contextMenuStrip1->Name = L"contextMenuStrip1";
			this->contextMenuStrip1->Size = System::Drawing::Size(61, 4);
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->BackColor = System::Drawing::Color::Transparent;
			this->label3->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 19.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->ForeColor = System::Drawing::Color::Black;
			this->label3->Location = System::Drawing::Point(468, 284);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(214, 94);
			this->label3->TabIndex = 16;
			this->label3->Text = L"Sign In";
			this->label3->Click += gcnew System::EventHandler(this, &lecturer::label3_Click);
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->InitialImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.InitialImage")));
			this->pictureBox1->Location = System::Drawing::Point(-418, -226);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(1110, 202);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pictureBox1->TabIndex = 15;
			this->pictureBox1->TabStop = false;
			// 
			// btnback
			// 
			this->btnback->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnback->Location = System::Drawing::Point(979, 753);
			this->btnback->Name = L"btnback";
			this->btnback->Size = System::Drawing::Size(82, 41);
			this->btnback->TabIndex = 14;
			this->btnback->Text = L"Back";
			this->btnback->UseVisualStyleBackColor = true;
			this->btnback->Click += gcnew System::EventHandler(this, &lecturer::btnback_Click);
			// 
			// btnsubmit
			// 
			this->btnsubmit->BackColor = System::Drawing::Color::Firebrick;
			this->btnsubmit->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnsubmit->Location = System::Drawing::Point(513, 727);
			this->btnsubmit->Name = L"btnsubmit";
			this->btnsubmit->Size = System::Drawing::Size(175, 55);
			this->btnsubmit->TabIndex = 13;
			this->btnsubmit->Text = L"Submit";
			this->btnsubmit->UseVisualStyleBackColor = false;
			this->btnsubmit->Click += gcnew System::EventHandler(this, &lecturer::btnsubmit_Click);
			// 
			// pictureBox2
			// 
			this->pictureBox2->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox2.Image")));
			this->pictureBox2->Location = System::Drawing::Point(0, -37);
			this->pictureBox2->Name = L"pictureBox2";
			this->pictureBox2->Size = System::Drawing::Size(1160, 333);
			this->pictureBox2->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pictureBox2->TabIndex = 17;
			this->pictureBox2->TabStop = false;
			this->pictureBox2->Click += gcnew System::EventHandler(this, &lecturer::pictureBox2_Click);
			// 
			// lecturer
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1157, 854);
			this->Controls->Add(this->pictureBox2);
			this->Controls->Add(this->txtpassword);
			this->Controls->Add(this->txtUsername);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->btnback);
			this->Controls->Add(this->btnsubmit);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"lecturer";
			this->Text = L"lecturer";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox2))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void txtpassword_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void label2_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void txtUsername_TextChanged(System::Object^ sender, System::EventArgs^ e) {
	}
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
			sqlCmd->CommandText = "SELECT * FROM users WHERE email = @email "
				"AND password_hash = @password AND role = 'lecturer' AND is_active = 1";
			sqlCmd->Parameters->AddWithValue("@email", email);
			sqlCmd->Parameters->AddWithValue("@password", password);// change if passwords get hashed in the sql
			sqlDR = sqlCmd->ExecuteReader();

			if (sqlDR->Read()) {
				// Lecturer found, fill in the user so the other forms know who signed in
				user->id = Convert::ToInt32(sqlDR["id"]);
				user->fName = sqlDR["first_name"]->ToString();
				user->lName = sqlDR["last_name"]->ToString();
				user->email = sqlDR["email"]->ToString();
				user->roleNum = 1;
				sqlDR->Close();
				sqlConn->Close();

				// Hide the sign in form and open the lecturer page
				this->Hide();
				ICPFinal::lecturerpage lecturerPage(user);
				lecturerPage.ShowDialog();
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
private: System::Void pictureBox2_Click(System::Object^ sender, System::EventArgs^ e) {

}
};
}
