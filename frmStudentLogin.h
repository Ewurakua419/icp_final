#pragma once
#include "models/Student.h"
#include "studentpage.h"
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
	/// Summary for frmStudentLogin
	/// </summary>
	public ref class frmStudentLogin : public System::Windows::Forms::Form
	{
	public:
		frmStudentLogin(void)
		{
			InitializeComponent();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmStudentLogin()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::ColorDialog^ colorDialog1;
	protected:
	private: System::Windows::Forms::ColorDialog^ colorDialog2;
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::TextBox^ txtUsername;
	private: System::Windows::Forms::TextBox^ txtpassword;


	private: System::Windows::Forms::ContextMenuStrip^ contextMenuStrip1;
	private: System::Windows::Forms::Button^ btnsubmit;
	private: System::Windows::Forms::Button^ btnback;
	private: System::Windows::Forms::PictureBox^ pictureBox1;
	private: System::Windows::Forms::Label^ label3;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmStudentLogin::typeid));
			this->colorDialog1 = (gcnew System::Windows::Forms::ColorDialog());
			this->colorDialog2 = (gcnew System::Windows::Forms::ColorDialog());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->txtUsername = (gcnew System::Windows::Forms::TextBox());
			this->txtpassword = (gcnew System::Windows::Forms::TextBox());
			this->contextMenuStrip1 = (gcnew System::Windows::Forms::ContextMenuStrip(this->components));
			this->btnsubmit = (gcnew System::Windows::Forms::Button());
			this->btnback = (gcnew System::Windows::Forms::Button());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->label3 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 12, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(248, 318);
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
			this->label2->Location = System::Drawing::Point(248, 492);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(158, 56);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Password";
			// 
			// txtUsername
			// 
			this->txtUsername->Location = System::Drawing::Point(332, 365);
			this->txtUsername->Name = L"txtUsername";
			this->txtUsername->Size = System::Drawing::Size(463, 31);
			this->txtUsername->TabIndex = 2;
			// 
			// txtpassword
			// 
			this->txtpassword->Location = System::Drawing::Point(350, 540);
			this->txtpassword->Name = L"txtpassword";
			this->txtpassword->PasswordChar = '*';
			this->txtpassword->Size = System::Drawing::Size(445, 31);
			this->txtpassword->TabIndex = 3;
			this->txtpassword->UseSystemPasswordChar = true;
			// 
			// contextMenuStrip1
			// 
			this->contextMenuStrip1->ImageScalingSize = System::Drawing::Size(32, 32);
			this->contextMenuStrip1->Name = L"contextMenuStrip1";
			this->contextMenuStrip1->Size = System::Drawing::Size(61, 4);
			// 
			// btnsubmit
			// 
			this->btnsubmit->BackColor = System::Drawing::Color::Firebrick;
			this->btnsubmit->ForeColor = System::Drawing::SystemColors::ButtonHighlight;
			this->btnsubmit->Location = System::Drawing::Point(472, 625);
			this->btnsubmit->Name = L"btnsubmit";
			this->btnsubmit->Size = System::Drawing::Size(175, 55);
			this->btnsubmit->TabIndex = 5;
			this->btnsubmit->Text = L"Submit";
			this->btnsubmit->UseVisualStyleBackColor = false;
			this->btnsubmit->Click += gcnew System::EventHandler(this, &frmStudentLogin::btnsubmit_Click);
			// 
			// btnback
			// 
			this->btnback->DialogResult = System::Windows::Forms::DialogResult::Cancel;
			this->btnback->Location = System::Drawing::Point(994, 640);
			this->btnback->Name = L"btnback";
			this->btnback->Size = System::Drawing::Size(82, 41);
			this->btnback->TabIndex = 6;
			this->btnback->Text = L"Back";
			this->btnback->UseVisualStyleBackColor = true;
			this->btnback->Click += gcnew System::EventHandler(this, &frmStudentLogin::btnback_Click);
			// 
			// pictureBox1
			// 
			this->pictureBox1->Image = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.Image")));
			this->pictureBox1->InitialImage = (cli::safe_cast<System::Drawing::Image^>(resources->GetObject(L"pictureBox1.InitialImage")));
			this->pictureBox1->Location = System::Drawing::Point(-7, 1);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(1110, 202);
			this->pictureBox1->SizeMode = System::Windows::Forms::PictureBoxSizeMode::CenterImage;
			this->pictureBox1->TabIndex = 7;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->Click += gcnew System::EventHandler(this, &frmStudentLogin::pictureBox1_Click);
			// 
			// label3
			// 
			this->label3->AutoSize = true;
			this->label3->BackColor = System::Drawing::Color::Transparent;
			this->label3->Font = (gcnew System::Drawing::Font(L"Myanmar Text", 19.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->ForeColor = System::Drawing::Color::Black;
			this->label3->Location = System::Drawing::Point(456, 206);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(214, 94);
			this->label3->TabIndex = 8;
			this->label3->Text = L"Sign In";
			// 
			// frmStudentLogin
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::White;
			this->CancelButton = this->btnback;
			this->ClientSize = System::Drawing::Size(1102, 718);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->pictureBox1);
			this->Controls->Add(this->btnback);
			this->Controls->Add(this->btnsubmit);
			this->Controls->Add(this->txtpassword);
			this->Controls->Add(this->txtUsername);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Fixed3D;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmStudentLogin";
			this->Text = L"Student View";
			this->Load += gcnew System::EventHandler(this, &frmStudentLogin::student_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void student_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void pictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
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
		// Data is valid, Student::SignIn checks the email and password against the users table
		Student^ signedIn = nullptr;
		try {
			signedIn = Student::SignIn(email, password);
		}
		catch (Exception^ ex) {
			MessageBox::Show("Login Failed " + ex->Message);
			return;
		}

		if (signedIn != nullptr) {
			// Hide the sign in form and open the student page
			this->Hide();
			ICPFinal::studentpage studentPage(signedIn);// pass the student so the student forms know who signed in
			studentPage.ShowDialog();
			this->Close();
		}
		else {
			MessageBox::Show("Email or password is incorrect");// no matching active student
		}
	}
}
};
}
