#pragma once
#include "user.h"
#include "StudentUser.h"
#include "frmstudentProfile.h"
#include "frmstudentCourse1.h"
#include "frmCourses.h"
#include "frmLecturers.h"
#include "frmOverallGrades.h"
#include "frmTranscript.h"
#include "frmMyCourses.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Summary for studentpage
	/// </summary>
	public ref class studentpage : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();
		studentpage(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}
		studentpage(User^ u)
		{
			InitializeComponent();
			user = u;
		}


	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~studentpage()
		{
			if (components)
			{
				delete components;
			}
		}

	protected:







	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	private: System::Windows::Forms::ToolStripMenuItem^ profileToolStripMenuItem2;
	private: System::Windows::Forms::ToolStripMenuItem^ coursesToolStripMenuItem1;
	private: System::Windows::Forms::ToolStripMenuItem^ lecturersToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ gradesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ registerCourseToolStripMenuItem;

	private: System::Windows::Forms::ToolStripMenuItem^ overallGradesToolStripMenuItem;

	private: System::Windows::Forms::ToolStripMenuItem^ viewProfileToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ viewCourseToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ viewLecturersToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ generateTranscriptToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ feesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ viewFeesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ viewPersonalCoursesToolStripMenuItem;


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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(studentpage::typeid));
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->profileToolStripMenuItem2 = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewProfileToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->coursesToolStripMenuItem1 = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->registerCourseToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewCourseToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->lecturersToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewLecturersToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->gradesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->overallGradesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->generateTranscriptToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->feesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewFeesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->viewPersonalCoursesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->menuStrip1->SuspendLayout();
			this->SuspendLayout();
			// 
			// menuStrip1
			// 
			this->menuStrip1->GripMargin = System::Windows::Forms::Padding(2, 2, 0, 2);
			this->menuStrip1->ImageScalingSize = System::Drawing::Size(32, 32);
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(5) {
				this->profileToolStripMenuItem2,
					this->coursesToolStripMenuItem1, this->lecturersToolStripMenuItem, this->gradesToolStripMenuItem, this->feesToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1421, 42);
			this->menuStrip1->TabIndex = 4;
			this->menuStrip1->Text = L"menuStrip1";
			// 
			// profileToolStripMenuItem2
			// 
			this->profileToolStripMenuItem2->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->viewProfileToolStripMenuItem });
			this->profileToolStripMenuItem2->Name = L"profileToolStripMenuItem2";
			this->profileToolStripMenuItem2->Size = System::Drawing::Size(102, 38);
			this->profileToolStripMenuItem2->Text = L"Profile";
			// 
			// viewProfileToolStripMenuItem
			// 
			this->viewProfileToolStripMenuItem->Name = L"viewProfileToolStripMenuItem";
			this->viewProfileToolStripMenuItem->Size = System::Drawing::Size(273, 44);
			this->viewProfileToolStripMenuItem->Text = L"View Profile";
			this->viewProfileToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::viewProfileToolStripMenuItem_Click_1);
			// 
			// coursesToolStripMenuItem1
			// 
			this->coursesToolStripMenuItem1->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(3) {
				this->registerCourseToolStripMenuItem,
					this->viewCourseToolStripMenuItem, this->viewPersonalCoursesToolStripMenuItem
			});
			this->coursesToolStripMenuItem1->Name = L"coursesToolStripMenuItem1";
			this->coursesToolStripMenuItem1->Size = System::Drawing::Size(118, 38);
			this->coursesToolStripMenuItem1->Text = L"Courses";
			// 
			// registerCourseToolStripMenuItem
			// 
			this->registerCourseToolStripMenuItem->Name = L"registerCourseToolStripMenuItem";
			this->registerCourseToolStripMenuItem->Size = System::Drawing::Size(371, 44);
			this->registerCourseToolStripMenuItem->Text = L"Register Course";
			this->registerCourseToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::registerCourseToolStripMenuItem_Click);
			// 
			// viewCourseToolStripMenuItem
			// 
			this->viewCourseToolStripMenuItem->Name = L"viewCourseToolStripMenuItem";
			this->viewCourseToolStripMenuItem->Size = System::Drawing::Size(371, 44);
			this->viewCourseToolStripMenuItem->Text = L"View Course";
			this->viewCourseToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::viewCourseToolStripMenuItem_Click);
			// 
			// lecturersToolStripMenuItem
			// 
			this->lecturersToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->viewLecturersToolStripMenuItem });
			this->lecturersToolStripMenuItem->Name = L"lecturersToolStripMenuItem";
			this->lecturersToolStripMenuItem->Size = System::Drawing::Size(130, 38);
			this->lecturersToolStripMenuItem->Text = L"Lecturers";
			// 
			// viewLecturersToolStripMenuItem
			// 
			this->viewLecturersToolStripMenuItem->Name = L"viewLecturersToolStripMenuItem";
			this->viewLecturersToolStripMenuItem->Size = System::Drawing::Size(301, 44);
			this->viewLecturersToolStripMenuItem->Text = L"View Lecturers";
			this->viewLecturersToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::viewLecturersToolStripMenuItem_Click);
			// 
			// gradesToolStripMenuItem
			// 
			this->gradesToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->overallGradesToolStripMenuItem,
					this->generateTranscriptToolStripMenuItem
			});
			this->gradesToolStripMenuItem->Name = L"gradesToolStripMenuItem";
			this->gradesToolStripMenuItem->Size = System::Drawing::Size(107, 38);
			this->gradesToolStripMenuItem->Text = L"Grades";
			// 
			// overallGradesToolStripMenuItem
			// 
			this->overallGradesToolStripMenuItem->Name = L"overallGradesToolStripMenuItem";
			this->overallGradesToolStripMenuItem->Size = System::Drawing::Size(353, 44);
			this->overallGradesToolStripMenuItem->Text = L"Overall grades";
			this->overallGradesToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::overallGradesToolStripMenuItem_Click);
			// 
			// generateTranscriptToolStripMenuItem
			// 
			this->generateTranscriptToolStripMenuItem->Name = L"generateTranscriptToolStripMenuItem";
			this->generateTranscriptToolStripMenuItem->Size = System::Drawing::Size(353, 44);
			this->generateTranscriptToolStripMenuItem->Text = L"Generate Transcript";
			this->generateTranscriptToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::generateTranscriptToolStripMenuItem_Click);
			//
			// feesToolStripMenuItem
			//
			this->feesToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->viewFeesToolStripMenuItem });
			this->feesToolStripMenuItem->Name = L"feesToolStripMenuItem";
			this->feesToolStripMenuItem->Size = System::Drawing::Size(84, 38);
			this->feesToolStripMenuItem->Text = L"Fees";
			//
			// viewFeesToolStripMenuItem
			//
			this->viewFeesToolStripMenuItem->Name = L"viewFeesToolStripMenuItem";
			this->viewFeesToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->viewFeesToolStripMenuItem->Text = L"View Fees";
			this->viewFeesToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::viewFeesToolStripMenuItem_Click);
			//
			// viewPersonalCoursesToolStripMenuItem
			//
			this->viewPersonalCoursesToolStripMenuItem->Name = L"viewPersonalCoursesToolStripMenuItem";
			this->viewPersonalCoursesToolStripMenuItem->Size = System::Drawing::Size(371, 44);
			this->viewPersonalCoursesToolStripMenuItem->Text = L"ViewPersonalCourses";
			this->viewPersonalCoursesToolStripMenuItem->Click += gcnew System::EventHandler(this, &studentpage::viewPersonalCoursesToolStripMenuItem_Click);
			//
			// studentpage
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::Maroon;
			this->ClientSize = System::Drawing::Size(1421, 1267);
			this->Controls->Add(this->menuStrip1);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"studentpage";
			this->Text = L"studentpage";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->Load += gcnew System::EventHandler(this, &studentpage::studentpage_Load);
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
	private: System::Void studentpage_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void viewProfileToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		ICPFinal::frmstudentProfile frmProf(user);// so the profile knows whose profile to load
		frmProf.ShowDialog();
	}
private: System::Void registerCourseToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	
	Student^ s = safe_cast<Student^>(user);
	s->enrollCourse();
}
private: System::Void viewCourseToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmCourses frmCourses;// no user passed, so it shows every course
	frmCourses.ShowDialog();
}
private: System::Void viewProfileToolStripMenuItem_Click_1(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmstudentProfile frmstudentProfile(user);//registers the right student
	frmstudentProfile.ShowDialog();
}
private: System::Void viewLecturersToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmLecturers frmLect(user);
	frmLect.ShowDialog();
}
private: System::Void overallGradesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	
	Student^ s = safe_cast<Student^>(user);
	s->viewGrades();
}
private: System::Void generateTranscriptToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	ICPFinal::frmTranscript frmTranscript(user);
	frmTranscript.ShowDialog();
}
private: System::Void viewFeesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	Student^ s = safe_cast<Student^>(user);
	s->viewFees();
}
private: System::Void viewPersonalCoursesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
	Student^ s = safe_cast<Student^>(user);
	ICPFinal::frmMyCourses frmMine(s);
	frmMine.ShowDialog();
}
};
}
