#pragma once
#include "user.h"
#include "frmAdminFaculty.h"
#include "frmAdminStudent.h"
#include "frmAdminAllocate.h"
#include "frmAdminPublish.h"
#include "frmAdminClearance.h"
#include "frmAdminDepartment.h"
#include "frmAdminCourse.h"
#include "frmAdminProgramme.h"
#include "frmAdminSession.h"
#include "frmAdminAccount.h"
#include "frmAdminFees.h"
#include "frmAdminPayments.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Admin home window. Everything the admin does is reached from the two menus:
	/// Administration (day-to-day work) and System Setup (adding records).
	/// </summary>
	public ref class frmMain : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();

		frmMain(void)
		{
			InitializeComponent();
		}

		frmMain(User^ u)
		{
			InitializeComponent();
			user = u;
			lblWelcome->Text = "Welcome, " + user->fName + " " + user->lName;
			lblSignedIn->Text = "Signed in as " + user->email;
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmMain()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::MenuStrip^ menuStrip1;
	private: System::Windows::Forms::ToolStripMenuItem^ administrationToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ manageFacultyToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ manageStudentToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ allocateCoursesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ publishGradesToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ studentClearanceToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ systemSetupToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addFacultyToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addDepartmentToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addCourseToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addProgramsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addAcademicSessionsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addAdminToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ addStudentsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ feePaymentsToolStripMenuItem;
	private: System::Windows::Forms::ToolStripMenuItem^ setFeesToolStripMenuItem;
	private: System::Windows::Forms::Label^ lblWelcome;
	private: System::Windows::Forms::Label^ lblSignedIn;
	private: System::Windows::Forms::Label^ lblHint;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmMain::typeid));
			this->menuStrip1 = (gcnew System::Windows::Forms::MenuStrip());
			this->administrationToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->manageFacultyToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->manageStudentToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->allocateCoursesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->publishGradesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->studentClearanceToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->systemSetupToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addFacultyToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addDepartmentToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addCourseToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addProgramsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addAcademicSessionsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addAdminToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->addStudentsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->feePaymentsToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->setFeesToolStripMenuItem = (gcnew System::Windows::Forms::ToolStripMenuItem());
			this->lblWelcome = (gcnew System::Windows::Forms::Label());
			this->lblSignedIn = (gcnew System::Windows::Forms::Label());
			this->lblHint = (gcnew System::Windows::Forms::Label());
			this->menuStrip1->SuspendLayout();
			this->SuspendLayout();
			//
			// menuStrip1
			//
			this->menuStrip1->GripMargin = System::Windows::Forms::Padding(2, 2, 0, 2);
			this->menuStrip1->ImageScalingSize = System::Drawing::Size(32, 32);
			this->menuStrip1->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(2) {
				this->administrationToolStripMenuItem,
					this->systemSetupToolStripMenuItem
			});
			this->menuStrip1->Location = System::Drawing::Point(0, 0);
			this->menuStrip1->Name = L"menuStrip1";
			this->menuStrip1->Size = System::Drawing::Size(1132, 40);
			this->menuStrip1->TabIndex = 0;
			this->menuStrip1->Text = L"menuStrip1";
			//
			// administrationToolStripMenuItem
			//
			this->administrationToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(6) {
				this->manageFacultyToolStripMenuItem,
					this->manageStudentToolStripMenuItem, this->allocateCoursesToolStripMenuItem, this->publishGradesToolStripMenuItem, this->studentClearanceToolStripMenuItem,
					this->feePaymentsToolStripMenuItem
			});
			this->administrationToolStripMenuItem->Name = L"administrationToolStripMenuItem";
			this->administrationToolStripMenuItem->Size = System::Drawing::Size(191, 36);
			this->administrationToolStripMenuItem->Text = L"Administration";
			//
			// manageFacultyToolStripMenuItem
			//
			this->manageFacultyToolStripMenuItem->Name = L"manageFacultyToolStripMenuItem";
			this->manageFacultyToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->manageFacultyToolStripMenuItem->Text = L"Manage Faculty";
			this->manageFacultyToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::manageFacultyToolStripMenuItem_Click);
			//
			// manageStudentToolStripMenuItem
			//
			this->manageStudentToolStripMenuItem->Name = L"manageStudentToolStripMenuItem";
			this->manageStudentToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->manageStudentToolStripMenuItem->Text = L"Manage Student";
			this->manageStudentToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::manageStudentToolStripMenuItem_Click);
			//
			// allocateCoursesToolStripMenuItem
			//
			this->allocateCoursesToolStripMenuItem->Name = L"allocateCoursesToolStripMenuItem";
			this->allocateCoursesToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->allocateCoursesToolStripMenuItem->Text = L"Allocate Courses";
			this->allocateCoursesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::allocateCoursesToolStripMenuItem_Click);
			//
			// publishGradesToolStripMenuItem
			//
			this->publishGradesToolStripMenuItem->Name = L"publishGradesToolStripMenuItem";
			this->publishGradesToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->publishGradesToolStripMenuItem->Text = L"Publish Grades";
			this->publishGradesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::publishGradesToolStripMenuItem_Click);
			//
			// studentClearanceToolStripMenuItem
			//
			this->studentClearanceToolStripMenuItem->Name = L"studentClearanceToolStripMenuItem";
			this->studentClearanceToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->studentClearanceToolStripMenuItem->Text = L"Student Clearance";
			this->studentClearanceToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::studentClearanceToolStripMenuItem_Click);
			//
			// feePaymentsToolStripMenuItem
			//
			this->feePaymentsToolStripMenuItem->Name = L"feePaymentsToolStripMenuItem";
			this->feePaymentsToolStripMenuItem->Size = System::Drawing::Size(359, 44);
			this->feePaymentsToolStripMenuItem->Text = L"Fee Payments";
			this->feePaymentsToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::feePaymentsToolStripMenuItem_Click);
			//
			// systemSetupToolStripMenuItem
			//
			this->systemSetupToolStripMenuItem->DropDownItems->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(8) {
				this->addFacultyToolStripMenuItem,
					this->addDepartmentToolStripMenuItem, this->addCourseToolStripMenuItem, this->addProgramsToolStripMenuItem, this->addAcademicSessionsToolStripMenuItem,
					this->setFeesToolStripMenuItem, this->addAdminToolStripMenuItem, this->addStudentsToolStripMenuItem
			});
			this->systemSetupToolStripMenuItem->Name = L"systemSetupToolStripMenuItem";
			this->systemSetupToolStripMenuItem->Size = System::Drawing::Size(177, 36);
			this->systemSetupToolStripMenuItem->Text = L"System Setup";
			//
			// addFacultyToolStripMenuItem
			//
			this->addFacultyToolStripMenuItem->Name = L"addFacultyToolStripMenuItem";
			this->addFacultyToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->addFacultyToolStripMenuItem->Text = L"Add Faculty";
			this->addFacultyToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::addFacultyToolStripMenuItem_Click);
			//
			// addDepartmentToolStripMenuItem
			//
			this->addDepartmentToolStripMenuItem->Name = L"addDepartmentToolStripMenuItem";
			this->addDepartmentToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->addDepartmentToolStripMenuItem->Text = L"Add Department";
			this->addDepartmentToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::addDepartmentToolStripMenuItem_Click);
			//
			// addCourseToolStripMenuItem
			//
			this->addCourseToolStripMenuItem->Name = L"addCourseToolStripMenuItem";
			this->addCourseToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->addCourseToolStripMenuItem->Text = L"Add Course";
			this->addCourseToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::addCourseToolStripMenuItem_Click);
			//
			// addProgramsToolStripMenuItem
			//
			this->addProgramsToolStripMenuItem->Name = L"addProgramsToolStripMenuItem";
			this->addProgramsToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->addProgramsToolStripMenuItem->Text = L"Add Programs";
			this->addProgramsToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::addProgramsToolStripMenuItem_Click);
			//
			// addAcademicSessionsToolStripMenuItem
			//
			this->addAcademicSessionsToolStripMenuItem->Name = L"addAcademicSessionsToolStripMenuItem";
			this->addAcademicSessionsToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->addAcademicSessionsToolStripMenuItem->Text = L"Add Academic Sessions";
			this->addAcademicSessionsToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::addAcademicSessionsToolStripMenuItem_Click);
			//
			// setFeesToolStripMenuItem
			//
			this->setFeesToolStripMenuItem->Name = L"setFeesToolStripMenuItem";
			this->setFeesToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->setFeesToolStripMenuItem->Text = L"Set Fees";
			this->setFeesToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::setFeesToolStripMenuItem_Click);
			//
			// addAdminToolStripMenuItem
			//
			this->addAdminToolStripMenuItem->Name = L"addAdminToolStripMenuItem";
			this->addAdminToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->addAdminToolStripMenuItem->Text = L"Add Admin";
			this->addAdminToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::addAdminToolStripMenuItem_Click);
			//
			// addStudentsToolStripMenuItem
			//
			this->addStudentsToolStripMenuItem->Name = L"addStudentsToolStripMenuItem";
			this->addStudentsToolStripMenuItem->Size = System::Drawing::Size(400, 44);
			this->addStudentsToolStripMenuItem->Text = L"Add Students";
			this->addStudentsToolStripMenuItem->Click += gcnew System::EventHandler(this, &frmMain::addStudentsToolStripMenuItem_Click);
			//
			// lblWelcome
			//
			this->lblWelcome->AutoSize = true;
			this->lblWelcome->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblWelcome->Location = System::Drawing::Point(60, 100);
			this->lblWelcome->Name = L"lblWelcome";
			this->lblWelcome->Size = System::Drawing::Size(190, 42);
			this->lblWelcome->TabIndex = 1;
			this->lblWelcome->Text = L"Welcome";
			//
			// lblSignedIn
			//
			this->lblSignedIn->AutoSize = true;
			this->lblSignedIn->Location = System::Drawing::Point(64, 160);
			this->lblSignedIn->Name = L"lblSignedIn";
			this->lblSignedIn->Size = System::Drawing::Size(120, 25);
			this->lblSignedIn->TabIndex = 2;
			this->lblSignedIn->Text = L"Signed in as";
			//
			// lblHint
			//
			this->lblHint->AutoSize = true;
			this->lblHint->ForeColor = System::Drawing::Color::DimGray;
			this->lblHint->Location = System::Drawing::Point(64, 210);
			this->lblHint->Name = L"lblHint";
			this->lblHint->Size = System::Drawing::Size(760, 25);
			this->lblHint->TabIndex = 3;
			this->lblHint->Text = L"Use the Administration and System Setup menus above to get started.";
			//
			// frmMain
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::Color::Gainsboro;
			this->ClientSize = System::Drawing::Size(1132, 923);
			this->Controls->Add(this->lblHint);
			this->Controls->Add(this->lblSignedIn);
			this->Controls->Add(this->lblWelcome);
			this->Controls->Add(this->menuStrip1);
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->MainMenuStrip = this->menuStrip1;
			this->Name = L"frmMain";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
			this->Text = L"Academic Records Management - Admin";
			this->WindowState = System::Windows::Forms::FormWindowState::Maximized;
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &frmMain::frmMain_FormClosing);
			this->menuStrip1->ResumeLayout(false);
			this->menuStrip1->PerformLayout();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	// ---------- Administration ----------
	private: System::Void manageFacultyToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminFaculty frm(user, true);
		frm.ShowDialog();
	}
	private: System::Void manageStudentToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminStudent frm(user, true);
		frm.ShowDialog();
	}
	private: System::Void allocateCoursesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminAllocate frm(user);
		frm.ShowDialog();
	}
	private: System::Void publishGradesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminPublish frm(user);
		frm.ShowDialog();
	}
	private: System::Void studentClearanceToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminClearance frm(user);
		frm.ShowDialog();
	}
	private: System::Void feePaymentsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminPayments frm(user);
		frm.ShowDialog();
	}

	// ---------- System Setup ----------
	private: System::Void addFacultyToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminFaculty frm(user, false);
		frm.ShowDialog();
	}
	private: System::Void addDepartmentToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminDepartment frm(user);
		frm.ShowDialog();
	}
	private: System::Void addCourseToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminCourse frm(user);
		frm.ShowDialog();
	}
	private: System::Void addProgramsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminProgramme frm(user);
		frm.ShowDialog();
	}
	private: System::Void addAcademicSessionsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminSession frm(user);
		frm.ShowDialog();
	}
	private: System::Void setFeesToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminFees frm(user);
		frm.ShowDialog();
	}
	private: System::Void addAdminToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminAccount frm(user);
		frm.ShowDialog();
	}
	private: System::Void addStudentsToolStripMenuItem_Click(System::Object^ sender, System::EventArgs^ e) {
		frmAdminStudent frm(user, false);
		frm.ShowDialog();
	}

	// Closing this window signs the admin out and goes back to the login screen, so check first
	private: System::Void frmMain_FormClosing(System::Object^ sender, System::Windows::Forms::FormClosingEventArgs^ e) {
		if (MessageBox::Show("Do you want to sign out?", "Sign Out",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			e->Cancel = true;
		}
	}
	};
}
