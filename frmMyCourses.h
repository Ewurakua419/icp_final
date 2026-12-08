#pragma once
#include "StudentUser.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Windows::Forms;
	using namespace System::Drawing;

	/// <summary>
	/// Shows only the signed-in student's registered courses
	/// </summary>
	public ref class frmMyCourses : public System::Windows::Forms::Form
	{
	public:
		frmMyCourses(void)
		{
			InitializeComponent();
		}
		frmMyCourses(Student^ s)
		{
			InitializeComponent();
			student = s;
		}

	protected:
		~frmMyCourses()
		{
			if (components)
			{
				delete components;
			}
		}

	private: System::Windows::Forms::Label^ lblTitle;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Button^ btnClose;
	private: Student^ student;
	private: System::ComponentModel::Container^ components;

#pragma region Windows Form Designer generated code
		   void InitializeComponent(void)
		   {
			   this->lblTitle = (gcnew System::Windows::Forms::Label());
			   this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			   this->btnClose = (gcnew System::Windows::Forms::Button());
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			   this->SuspendLayout();
			   // 
			   // lblTitle
			   // 
			   this->lblTitle->AutoSize = true;
			   this->lblTitle->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14));
			   this->lblTitle->Location = System::Drawing::Point(20, 20);
			   this->lblTitle->Name = L"lblTitle";
			   this->lblTitle->Text = L"My Courses";
			   // 
			   // dataGridView1
			   // 
			   this->dataGridView1->AllowUserToAddRows = false;
			   this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			   this->dataGridView1->Location = System::Drawing::Point(20, 70);
			   this->dataGridView1->Name = L"dataGridView1";
			   this->dataGridView1->ReadOnly = true;
			   this->dataGridView1->Size = System::Drawing::Size(860, 320);
			   // 
			   // btnClose
			   // 
			   this->btnClose->Location = System::Drawing::Point(760, 405);
			   this->btnClose->Name = L"btnClose";
			   this->btnClose->Size = System::Drawing::Size(120, 40);
			   this->btnClose->Text = L"Close";
			   this->btnClose->UseVisualStyleBackColor = true;
			   this->btnClose->Click += gcnew System::EventHandler(this, &frmMyCourses::btnClose_Click);
			   // 
			   // frmMyCourses
			   // 
			   this->ClientSize = System::Drawing::Size(900, 460);
			   this->Controls->Add(this->lblTitle);
			   this->Controls->Add(this->dataGridView1);
			   this->Controls->Add(this->btnClose);
			   this->Name = L"frmMyCourses";
			   this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			   this->Text = L"My Courses";
			   this->Load += gcnew System::EventHandler(this, &frmMyCourses::frmMyCourses_Load);
			   (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			   this->ResumeLayout(false);
			   this->PerformLayout();
		   }
#pragma endregion

	private: System::Void frmMyCourses_Load(System::Object^ sender, System::EventArgs^ e) {
		if (student == nullptr) {
			return;
		}
		try {
			dataGridView1->DataSource = student->getCourses();
			if (dataGridView1->Rows->Count == 0) {
				MessageBox::Show("You have not registered for any courses yet");
			}
		}
		catch (Exception^ ex) {
			MessageBox::Show("Loading Courses Failed " + ex->Message);
		}
	}
	private: System::Void btnClose_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
