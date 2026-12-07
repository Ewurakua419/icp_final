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
	/// Summary for frmProfile
	/// </summary>
	public ref class frmstudentProfile : public System::Windows::Forms::Form
	{
		MySqlConnection^ sqlConn = gcnew MySqlConnection();
		MySqlCommand^ sqlCmd = gcnew MySqlCommand();
		MySqlDataReader^ sqlDR;
		String^ ConnectionStr = "datasource = localhost; port=3306;uid=root; pwd=""; database=academicmanagement; CharSet=utf8mb4;";
	public:
		User^ user = gcnew User();// the signed in student

		frmstudentProfile(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

		// studentpage.h passes in the signed in student
		frmstudentProfile(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadProfile();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmstudentProfile()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::PictureBox^ pboxProfile;
	protected:

	private: System::Windows::Forms::Label^ lblMajor;
	private: System::Windows::Forms::Label^ lblYearofgrad;


	private: System::Windows::Forms::Label^ lblname;

	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::Label^ label5;

	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label8;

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
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->pboxProfile = (gcnew System::Windows::Forms::PictureBox());
			this->lblMajor = (gcnew System::Windows::Forms::Label());
			this->lblYearofgrad = (gcnew System::Windows::Forms::Label());
			this->lblname = (gcnew System::Windows::Forms::Label());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pboxProfile))->BeginInit();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 19.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(540, 34);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(182, 61);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Profile";
			// 
			// pboxProfile
			// 
			this->pboxProfile->Location = System::Drawing::Point(263, 492);
			this->pboxProfile->Name = L"pboxProfile";
			this->pboxProfile->Size = System::Drawing::Size(839, 546);
			this->pboxProfile->TabIndex = 1;
			this->pboxProfile->TabStop = false;
			// 
			// lblMajor
			// 
			this->lblMajor->AutoSize = true;
			this->lblMajor->Location = System::Drawing::Point(11, 160);
			this->lblMajor->Name = L"lblMajor";
			this->lblMajor->Size = System::Drawing::Size(70, 25);
			this->lblMajor->TabIndex = 2;
			this->lblMajor->Text = L"label2";
			// 
			// lblYearofgrad
			// 
			this->lblYearofgrad->AutoSize = true;
			this->lblYearofgrad->Location = System::Drawing::Point(11, 86);
			this->lblYearofgrad->Name = L"lblYearofgrad";
			this->lblYearofgrad->Size = System::Drawing::Size(70, 25);
			this->lblYearofgrad->TabIndex = 3;
			this->lblYearofgrad->Text = L"label3";
			// 
			// lblname
			// 
			this->lblname->AutoSize = true;
			this->lblname->Location = System::Drawing::Point(11, 27);
			this->lblname->Name = L"lblname";
			this->lblname->Size = System::Drawing::Size(70, 25);
			this->lblname->TabIndex = 4;
			this->lblname->Text = L"label4";
			this->lblname->Click += gcnew System::EventHandler(this, &frmstudentProfile::label4_Click);
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->lblname);
			this->panel1->Controls->Add(this->lblYearofgrad);
			this->panel1->Controls->Add(this->lblMajor);
			this->panel1->Location = System::Drawing::Point(662, 197);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(500, 209);
			this->panel1->TabIndex = 5;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label5->Location = System::Drawing::Point(320, 215);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(107, 37);
			this->label5->TabIndex = 6;
			this->label5->Text = L"Name";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label7->Location = System::Drawing::Point(325, 348);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(102, 37);
			this->label7->TabIndex = 8;
			this->label7->Text = L"Major";
			// 
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label8->Location = System::Drawing::Point(320, 283);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(308, 37);
			this->label8->TabIndex = 9;
			this->label8->Text = L"Year of Graduation";
			this->label8->Click += gcnew System::EventHandler(this, &frmstudentProfile::label8_Click);
			// 
			// frmProfile
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1493, 1182);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->pboxProfile);
			this->Controls->Add(this->label1);
			this->Name = L"frmProfile";
			this->Text = L"frmProfile";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pboxProfile))->EndInit();
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void label4_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void label6_Click(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void label8_Click(System::Object^ sender, System::EventArgs^ e) {
	}
		   // Loads the student's name, year of graduation, programme and picture into the labels
		   void LoadProfile() {
			   try {
				   sqlConn->ConnectionString = ConnectionStr;
				   sqlConn->Open();
				   sqlCmd->Connection = sqlConn;
				   sqlCmd->Parameters->Clear();
				   // users has the name, students links the user to a programme
				   sqlCmd->CommandText = "SELECT users.first_name, users.last_name, users.profile_picture, "
					   "students.expected_graduation_year, programmes.programme_type, programmes.programme_name "
					   "FROM users "
					   "JOIN students ON students.user_id = users.id "
					   "JOIN programmes ON programmes.id = students.programme_id "
					   "WHERE users.id = @id";
				   sqlCmd->Parameters->AddWithValue("@id", user->id);
				   sqlDR = sqlCmd->ExecuteReader();

				   if (sqlDR->Read()) {
					   // Fill in the labels
					   lblname->Text = sqlDR["first_name"]->ToString() + " " + sqlDR["last_name"]->ToString();
					   lblYearofgrad->Text = sqlDR["expected_graduation_year"]->ToString();
					   lblMajor->Text = sqlDR["programme_type"]->ToString() + " " + sqlDR["programme_name"]->ToString();// e.g. BSc Computer Science
					   pboxProfile->SizeMode = PictureBoxSizeMode::Zoom;// fit the whole picture in the box
					   pboxProfile->ImageLocation = User::PicturePath(sqlDR["profile_picture"]->ToString());// full path to the picture file
				   }
				   else {
					   MessageBox::Show("No student profile found for this user");
				   }

				   sqlDR->Close();
				   sqlConn->Close();
			   }
			   catch (Exception^ ex) {
				   MessageBox::Show("Loading Profile Failed " + ex->Message);
				   sqlConn->Close();
			   }
		   }
	};
}
