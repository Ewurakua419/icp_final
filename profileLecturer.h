#pragma once

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for profileLecturer
	/// </summary>
	public ref class profileLecturer : public System::Windows::Forms::Form
	{
	public:
		profileLecturer(void)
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
		~profileLecturer()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::PictureBox^ pboxProfile;
	protected:
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ lblname;
	private: System::Windows::Forms::Label^ lblYearofgrad;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Panel^ panel1;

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
			this->pboxProfile = (gcnew System::Windows::Forms::PictureBox());
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->lblname = (gcnew System::Windows::Forms::Label());
			this->lblYearofgrad = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pboxProfile))->BeginInit();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// pboxProfile
			// 
			this->pboxProfile->Location = System::Drawing::Point(169, 368);
			this->pboxProfile->Name = L"pboxProfile";
			this->pboxProfile->Size = System::Drawing::Size(839, 546);
			this->pboxProfile->TabIndex = 11;
			this->pboxProfile->TabStop = false;
			// 
			// label1
			// 
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 19.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(517, -52);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(182, 61);
			this->label1->TabIndex = 10;
			this->label1->Text = L"Profile";
			// 
			// lblname
			// 
			this->lblname->AutoSize = true;
			this->lblname->Location = System::Drawing::Point(11, 27);
			this->lblname->Name = L"lblname";
			this->lblname->Size = System::Drawing::Size(70, 25);
			this->lblname->TabIndex = 4;
			this->lblname->Text = L"label4";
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
			// label8
			// 
			this->label8->AutoSize = true;
			this->label8->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label8->Location = System::Drawing::Point(297, 197);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(194, 37);
			this->label8->TabIndex = 15;
			this->label8->Text = L"Department";
			// 
			// label7
			// 
			this->label7->AutoSize = true;
			this->label7->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label7->Location = System::Drawing::Point(302, 262);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(0, 37);
			this->label7->TabIndex = 14;
			// 
			// label5
			// 
			this->label5->AutoSize = true;
			this->label5->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label5->Location = System::Drawing::Point(297, 129);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(107, 37);
			this->label5->TabIndex = 13;
			this->label5->Text = L"Name";
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->lblname);
			this->panel1->Controls->Add(this->lblYearofgrad);
			this->panel1->Location = System::Drawing::Point(639, 111);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(236, 10);
			this->panel1->TabIndex = 12;
			// 
			// profileLecturer
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(1168, 1023);
			this->Controls->Add(this->pboxProfile);
			this->Controls->Add(this->label1);
			this->Controls->Add(this->label8);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->panel1);
			this->Name = L"profileLecturer";
			this->Text = L"profileLecturer";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pboxProfile))->EndInit();
			this->panel1->ResumeLayout(false);
			this->panel1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	};
}
