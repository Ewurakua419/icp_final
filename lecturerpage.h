#pragma once
#include "user.h"
#include "frmCourses.h"
#include "profileLecturer.h"
#include "frmDepartment.h"
#include "frmGrade.h"
#include "frmReport.h"


namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for lecturerpage
	/// </summary>
	public ref class lecturerpage : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();
		lecturerpage(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		lecturerpage(User^ u)
		{
			InitializeComponent();
			user = u;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~lecturerpage()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	protected:
	private: System::Windows::Forms::ToolStripMenuItem^ coursesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ studentsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addGradeToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ generateReportToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ departmentToolStripMenuItem;
	private: System::Windows::Forms::ContextMenuStrip^ contextMenuStrip1;
	private: System::Windows::Forms::ToolStripMenuItem^ profileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ viewProfileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ viewCoursesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ viewDepartmentToolStripMenuItem;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(lecturerpage::typeid));
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->coursesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewCoursesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->studentsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addGradeToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->generateReportToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->departmentToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewDepartmentToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->profileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewProfileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->contextMenuStrip1 = (gcnew System::Windows::Forms::ContextMenuStrip(this->components));
			this->menuStrip1->SuspendLayout();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->GripMargin = System::Windows::Forms::Padding(2, 2, 0, 2);
			this->menuStrip1->ImageScalingSize = System::Drawing::Size(32, 32);
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(4) {
				this->coursesToolStripMenuItem,
					this->studentsToolStripMenuItem, this->departmentToolStripMenuItem, this->profileToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1476, 42);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// coursesToolStripMenuItem
			// 
			this->coursesToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->viewCoursesToolStripMenuItem });
			this->coursesToolStripMenuItem->Name = L"coursesToolStripMenuItem";
			this->coursesToolStripMenuItem->Size = System::Drawing::Size(118, 38);
			this->coursesToolStripMenuItem->Text = L"Courses";
			this->coursesToolStripMenuItem->Click += gcnew System::EventHandler(this, &lecturerpage::coursesToolStripMenuItem_Click);
			// 
			// viewCoursesToolStripMenuItem
			// 
			this->viewCoursesToolStripMenuItem->Name = L"viewCoursesToolStripMenuItem";
			this->viewCoursesToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->viewCoursesToolStripMenuItem->Text = L"View  Courses";
			this->viewCoursesToolStripMenuItem->Click += gcnew System::EventHandler(this, &lecturerpage::viewCoursesToolStripMenuItem_Click);
			// 
			// studentsToolStripMenuItem
			// 
			this->studentsToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->addGradeToolStripMenuItem,
					this->generateReportToolStripMenuItem
			});
			this->studentsToolStripMenuItem->Name = L"studentsToolStripMenuItem";
			this->studentsToolStripMenuItem->Size = System::Drawing::Size(107, 38);
			this->studentsToolStripMenuItem->Text = L"Grades";
			// 
			// addGradeToolStripMenuItem
			// 
			this->addGradeToolStripMenuItem->Name = L"addGradeToolStripMenuItem";
			this->addGradeToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->addGradeToolStripMenuItem->Text = L"Add Grade";
			this->addGradeToolStripMenuItem->Click += gcnew System::EventHandler(this, &lecturerpage::addGradeToolStripMenuItem_Click);
			// 
			// generateReportToolStripMenuItem
			// 
			this->generateReportToolStripMenuItem->Name = L"generateReportToolStripMenuItem";
			this->generateReportToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->generateReportToolStripMenuItem->Text = L"Generate Report";
			this->generateReportToolStripMenuItem->Click += gcnew System::EventHandler(this, &lecturerpage::generateReportToolStripMenuItem_Click);
			// 
			// departmentToolStripMenuItem
			// 
			this->departmentToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->viewDepartmentToolStripMenuItem });
			this->departmentToolStripMenuItem->Name = L"departmentToolStripMenuItem";
			this->departmentToolStripMenuItem->Size = System::Drawing::Size(169, 38);
			this->departmentToolStripMenuItem->Text = L"Department ";
			// 
			// viewDepartmentToolStripMenuItem
			// 
			this->viewDepartmentToolStripMenuItem->Name = L"viewDepartmentToolStripMenuItem";
			this->viewDepartmentToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->viewDepartmentToolStripMenuItem->Text = L"View Department";
			this->viewDepartmentToolStripMenuItem->Click += gcnew System::EventHandler(this, &lecturerpage::viewDepartmentToolStripMenuItem_Click);
			// 
			// profileToolStripMenuItem
			// 
			this->profileToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->viewProfileToolStripMenuItem });
			this->profileToolStripMenuItem->Name = L"profileToolStripMenuItem";
			this->profileToolStripMenuItem->Size = System::Drawing::Size(102, 38);
			this->profileToolStripMenuItem->Text = L"Profile";
			// 
			// viewProfileToolStripMenuItem
			// 
			this->viewProfileToolStripMenuItem->Name = L"viewProfileToolStripMenuItem";
			this->viewProfileToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->viewProfileToolStripMenuItem->Text = L"View Profile";
			this->viewProfileToolStripMenuItem->Click += gcnew System::EventHandler(this, &lecturerpage::viewProfileToolStripMenuItem_Click);
			// 
			// contextMenuStrip1
			// 
			this->contextMenuStrip1->ImageScalingSize = System::Drawing::Size(32, 32);
			this->contextMenuStrip1->Name = L"contextMenuStrip1";
			this->contextMenuStrip1->Size = System::Drawing::Size(61, 4);
			// 
			// lecturerpage
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::Maroon;
			this->ClientSize = System::Drawing::Size(1476, 1263);
			this->Controls->Add(this->menuStrip1);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"lecturerpage";
			this->Text = L"Lecturer";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void coursesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	}
private: System::Void viewCoursesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmCourses frmCourses(user);
	frmCourses.ShowDialog();
}
private: System::Void viewProfileToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::profileLecturer profileLecturer(user);
	profileLecturer.ShowDialog();
}
private: System::Void viewDepartmentToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmDepartment frmDepartment(user);
	frmDepartment.ShowDialog();
}
private: System::Void addGradeToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmGrade frmGrads(user);
	frmGrads.ShowDialog();
}
private: System::Void generateReportToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmReport frmReport(user);
	frmReport.ShowDialog();
}
};
}
