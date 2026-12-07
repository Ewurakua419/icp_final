#pragma once
#include "user.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Summary for mainLogin
	/// </summary>
	public ref class mainLogin : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		DataTable^ sqlDt = gcnew DataTable();
		MySqlDataAdapter^ sqlDA = gcnew MySqlDataAdapter();
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";

		mainLogin(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~mainLogin()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label3;
	protected:

	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Button^ btnLogin;
	private: System::Windows::Forms::ComboBox^ txtRole;



	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>
		System::ComponentModel::Container ^components;

#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->btnLogin = (gcnew System::Windows::Forms::Button());
			this->txtRole = (gcnew System::Windows::Forms::ComboBox());
			this->SuspendLayout();
			// 
			// label3
			// 
			this->label3->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 16.125F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label3->Location = System::Drawing::Point(386, 106);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(551, 144);
			this->label3->TabIndex = 13;
			this->label3->Text = L"Welcome to Academic Management";
			this->label3->TextAlign = System::Drawing::ContentAlignment::MiddleCenter;
			this->label3->Click += gcnew System::EventHandler(this, &mainLogin::label3_Click);
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(268, 352);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(95, 42);
			this->label1->TabIndex = 11;
			this->label1->Text = L"Role";
			this->label1->Click += gcnew System::EventHandler(this, &mainLogin::label1_Click);
			// 
			// btnCancel
			// 
			this->btnCancel->Location = System::Drawing::Point(763, 521);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(189, 58);
			this->btnCancel->TabIndex = 10;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &mainLogin::btnCancel_Click);
			// 
			// btnLogin
			// 
			this->btnLogin->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 7.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->btnLogin->Location = System::Drawing::Point(521, 521);
			this->btnLogin->Name = L"btnLogin";
			this->btnLogin->Size = System::Drawing::Size(189, 58);
			this->btnLogin->TabIndex = 9;
			this->btnLogin->Text = L"Next";
			this->btnLogin->UseVisualStyleBackColor = true;
			this->btnLogin->Click += gcnew System::EventHandler(this, &mainLogin::btnLogin_Click);
			// 
			// txtRole
			// 
			this->txtRole->FormattingEnabled = true;
			this->txtRole->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"Student", L"Lecturer", L"Admin" });
			this->txtRole->Location = System::Drawing::Point(431, 352);
			this->txtRole->Name = L"txtRole";
			this->txtRole->Size = System::Drawing::Size(472, 33);
			this->txtRole->TabIndex = 14;
			// 
			// mainLogin
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1220, 684);
			this->Controls->Add(this->txtRole);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnLogin);
			this->Name = L"mainLogin";
			this->Text = L"mainLogin";
			this->Load += gcnew System::EventHandler(this, &mainLogin::mainLogin_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void mainLogin_Load(System::Object^ sender, System::EventArgs^ e) {
}
private: System::Void btnLogin_Click(System::Object^ sender, System::EventArgs^ e) {
	String^ role = txtRole->Text;
	if (role == "Student") {
		user->roleNum = 2;
	}
	else if (role == "Lecturer") {
		user->roleNum = 1;
	}
	else if (role == "Admin") {
		user->roleNum = 3;
	}
	
	if (user->roleNum == 0) {
		MessageBox::Show("Please select a role");
	}
	else {
		this->Close();
	}
}
private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
	this->Close();
}
private: System::Void label3_Click(System::Object^ sender, System::EventArgs^ e) {
}
};
}
