#pragma once
#include "user.h"
#include "adminDb.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// System Setup > Add Course
	/// A course has a code, title and credit. The Programmes list places it in one or more
	/// programmes (programme_courses) and the Prerequisites list says which courses come first
	/// (course_prerequisites).
	/// </summary>
	public ref class frmAdminCourse : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalCourseID = 0;// course picked from the grid or Find, 0 means none

	public:
		frmAdminCourse(void)
		{
			InitializeComponent();
		}
		frmAdminCourse(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadProgrammes();
			LoadCourseList();
			ClearForm();
			LoadData("");
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminCourse()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::Label^ label3;
	private: System::Windows::Forms::Label^ label4;
	private: System::Windows::Forms::Label^ label5;
	private: System::Windows::Forms::Label^ label6;
	private: System::Windows::Forms::Label^ label7;
	private: System::Windows::Forms::Label^ label8;
	private: System::Windows::Forms::Label^ label9;
	private: System::Windows::Forms::Label^ label10;
	private: System::Windows::Forms::TextBox^ txtCode;
	private: System::Windows::Forms::ComboBox^ cmbCredit;
	private: System::Windows::Forms::TextBox^ txtTitle;
	private: System::Windows::Forms::GroupBox^ grpProgrammes;
	private: System::Windows::Forms::ComboBox^ cmbProgramme;
	private: System::Windows::Forms::ComboBox^ cmbLevel;
	private: System::Windows::Forms::ComboBox^ cmbSemester;
	private: System::Windows::Forms::ComboBox^ cmbType;
	private: System::Windows::Forms::Button^ btnAddProgramme;
	private: System::Windows::Forms::Button^ btnRemoveProgramme;
	private: System::Windows::Forms::DataGridView^ gridProgrammes;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colProgId;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colProgName;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colLevel;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colSemester;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colType;
	private: System::Windows::Forms::GroupBox^ grpPrereq;
	private: System::Windows::Forms::CheckBox^ chkHasPrereq;
	private: System::Windows::Forms::ComboBox^ cmbPrereq;
	private: System::Windows::Forms::Button^ btnAddPrereq;
	private: System::Windows::Forms::Button^ btnRemovePrereq;
	private: System::Windows::Forms::DataGridView^ gridPrereq;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colPrereqId;
	private: System::Windows::Forms::DataGridViewTextBoxColumn^ colPrereqCourse;
	private: System::Windows::Forms::Button^ btnSave;
	private: System::Windows::Forms::Button^ btnUpdate;
	private: System::Windows::Forms::Button^ btnDelete;
	private: System::Windows::Forms::Button^ btnClear;
	private: System::Windows::Forms::Button^ btnCancel;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::TextBox^ txtFind;
	private: System::Windows::Forms::Button^ btnFind;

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
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->label8 = (gcnew System::Windows::Forms::Label());
			this->label9 = (gcnew System::Windows::Forms::Label());
			this->label10 = (gcnew System::Windows::Forms::Label());
			this->txtCode = (gcnew System::Windows::Forms::TextBox());
			this->cmbCredit = (gcnew System::Windows::Forms::ComboBox());
			this->txtTitle = (gcnew System::Windows::Forms::TextBox());
			this->grpProgrammes = (gcnew System::Windows::Forms::GroupBox());
			this->cmbProgramme = (gcnew System::Windows::Forms::ComboBox());
			this->cmbLevel = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->cmbType = (gcnew System::Windows::Forms::ComboBox());
			this->btnAddProgramme = (gcnew System::Windows::Forms::Button());
			this->btnRemoveProgramme = (gcnew System::Windows::Forms::Button());
			this->gridProgrammes = (gcnew System::Windows::Forms::DataGridView());
			this->colProgId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colProgName = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colLevel = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colSemester = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colType = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->grpPrereq = (gcnew System::Windows::Forms::GroupBox());
			this->chkHasPrereq = (gcnew System::Windows::Forms::CheckBox());
			this->cmbPrereq = (gcnew System::Windows::Forms::ComboBox());
			this->btnAddPrereq = (gcnew System::Windows::Forms::Button());
			this->btnRemovePrereq = (gcnew System::Windows::Forms::Button());
			this->gridPrereq = (gcnew System::Windows::Forms::DataGridView());
			this->colPrereqId = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->colPrereqCourse = (gcnew System::Windows::Forms::DataGridViewTextBoxColumn());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
			this->grpProgrammes->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridProgrammes))->BeginInit();
			this->grpPrereq->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridPrereq))->BeginInit();
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(610, 16);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(150, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Courses";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(60, 84);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(144, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Course Code:";
			//
			// txtCode
			//
			this->txtCode->Location = System::Drawing::Point(240, 80);
			this->txtCode->Name = L"txtCode";
			this->txtCode->Size = System::Drawing::Size(260, 31);
			this->txtCode->TabIndex = 2;
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(560, 84);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(72, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Credit:";
			//
			// cmbCredit
			//
			this->cmbCredit->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCredit->FormattingEnabled = true;
			this->cmbCredit->Items->AddRange(gcnew cli::array< System::Object^  >(6) { L"1", L"2", L"3", L"4", L"5", L"6" });
			this->cmbCredit->Location = System::Drawing::Point(650, 80);
			this->cmbCredit->Name = L"cmbCredit";
			this->cmbCredit->Size = System::Drawing::Size(120, 33);
			this->cmbCredit->TabIndex = 4;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(60, 140);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(134, 25);
			this->label4->TabIndex = 5;
			this->label4->Text = L"Course Title:";
			//
			// txtTitle
			//
			this->txtTitle->Location = System::Drawing::Point(240, 136);
			this->txtTitle->Name = L"txtTitle";
			this->txtTitle->Size = System::Drawing::Size(1080, 31);
			this->txtTitle->TabIndex = 6;
			//
			// grpProgrammes
			//
			this->grpProgrammes->Controls->Add(this->gridProgrammes);
			this->grpProgrammes->Controls->Add(this->btnRemoveProgramme);
			this->grpProgrammes->Controls->Add(this->btnAddProgramme);
			this->grpProgrammes->Controls->Add(this->cmbType);
			this->grpProgrammes->Controls->Add(this->label8);
			this->grpProgrammes->Controls->Add(this->cmbSemester);
			this->grpProgrammes->Controls->Add(this->label7);
			this->grpProgrammes->Controls->Add(this->cmbLevel);
			this->grpProgrammes->Controls->Add(this->label6);
			this->grpProgrammes->Controls->Add(this->cmbProgramme);
			this->grpProgrammes->Controls->Add(this->label5);
			this->grpProgrammes->Location = System::Drawing::Point(40, 190);
			this->grpProgrammes->Name = L"grpProgrammes";
			this->grpProgrammes->Size = System::Drawing::Size(640, 400);
			this->grpProgrammes->TabIndex = 7;
			this->grpProgrammes->TabStop = false;
			this->grpProgrammes->Text = L"Programmes offering this course";
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(20, 45);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(123, 25);
			this->label5->TabIndex = 0;
			this->label5->Text = L"Programme:";
			//
			// cmbProgramme
			//
			this->cmbProgramme->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbProgramme->FormattingEnabled = true;
			this->cmbProgramme->Location = System::Drawing::Point(150, 41);
			this->cmbProgramme->Name = L"cmbProgramme";
			this->cmbProgramme->Size = System::Drawing::Size(470, 33);
			this->cmbProgramme->TabIndex = 1;
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(20, 95);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(65, 25);
			this->label6->TabIndex = 2;
			this->label6->Text = L"Level:";
			//
			// cmbLevel
			//
			this->cmbLevel->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbLevel->FormattingEnabled = true;
			this->cmbLevel->Items->AddRange(gcnew cli::array< System::Object^  >(6) { L"100", L"200", L"300", L"400", L"500", L"600" });
			this->cmbLevel->Location = System::Drawing::Point(150, 91);
			this->cmbLevel->Name = L"cmbLevel";
			this->cmbLevel->Size = System::Drawing::Size(120, 33);
			this->cmbLevel->TabIndex = 3;
			//
			// label7
			//
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(300, 95);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(104, 25);
			this->label7->TabIndex = 4;
			this->label7->Text = L"Semester:";
			//
			// cmbSemester
			//
			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->FormattingEnabled = true;
			this->cmbSemester->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"1", L"2" });
			this->cmbSemester->Location = System::Drawing::Point(420, 91);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(100, 33);
			this->cmbSemester->TabIndex = 5;
			//
			// label8
			//
			this->label8->AutoSize = true;
			this->label8->Location = System::Drawing::Point(20, 145);
			this->label8->Name = L"label8";
			this->label8->Size = System::Drawing::Size(60, 25);
			this->label8->TabIndex = 6;
			this->label8->Text = L"Type:";
			//
			// cmbType
			//
			this->cmbType->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbType->FormattingEnabled = true;
			this->cmbType->Items->AddRange(gcnew cli::array< System::Object^  >(3) { L"Core", L"Elective", L"General" });
			this->cmbType->Location = System::Drawing::Point(150, 141);
			this->cmbType->Name = L"cmbType";
			this->cmbType->Size = System::Drawing::Size(170, 33);
			this->cmbType->TabIndex = 7;
			//
			// btnAddProgramme
			//
			this->btnAddProgramme->Location = System::Drawing::Point(360, 138);
			this->btnAddProgramme->Name = L"btnAddProgramme";
			this->btnAddProgramme->Size = System::Drawing::Size(120, 40);
			this->btnAddProgramme->TabIndex = 8;
			this->btnAddProgramme->Text = L"Add";
			this->btnAddProgramme->UseVisualStyleBackColor = true;
			this->btnAddProgramme->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnAddProgramme_Click);
			//
			// btnRemoveProgramme
			//
			this->btnRemoveProgramme->Location = System::Drawing::Point(500, 138);
			this->btnRemoveProgramme->Name = L"btnRemoveProgramme";
			this->btnRemoveProgramme->Size = System::Drawing::Size(120, 40);
			this->btnRemoveProgramme->TabIndex = 9;
			this->btnRemoveProgramme->Text = L"Remove";
			this->btnRemoveProgramme->UseVisualStyleBackColor = true;
			this->btnRemoveProgramme->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnRemoveProgramme_Click);
			//
			// gridProgrammes
			//
			this->gridProgrammes->AllowUserToAddRows = false;
			this->gridProgrammes->AllowUserToDeleteRows = false;
			this->gridProgrammes->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->gridProgrammes->BackgroundColor = System::Drawing::Color::White;
			this->gridProgrammes->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->gridProgrammes->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(5) {
				this->colProgId,
					this->colProgName, this->colLevel, this->colSemester, this->colType
			});
			this->gridProgrammes->Location = System::Drawing::Point(20, 195);
			this->gridProgrammes->MultiSelect = false;
			this->gridProgrammes->Name = L"gridProgrammes";
			this->gridProgrammes->ReadOnly = true;
			this->gridProgrammes->RowHeadersVisible = false;
			this->gridProgrammes->RowHeadersWidth = 50;
			this->gridProgrammes->RowTemplate->Height = 33;
			this->gridProgrammes->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->gridProgrammes->Size = System::Drawing::Size(600, 185);
			this->gridProgrammes->TabIndex = 10;
			//
			// colProgId
			//
			this->colProgId->HeaderText = L"ProgId";
			this->colProgId->Name = L"colProgId";
			this->colProgId->ReadOnly = true;
			this->colProgId->Visible = false;
			//
			// colProgName
			//
			this->colProgName->FillWeight = 220;
			this->colProgName->HeaderText = L"Programme";
			this->colProgName->Name = L"colProgName";
			this->colProgName->ReadOnly = true;
			//
			// colLevel
			//
			this->colLevel->FillWeight = 60;
			this->colLevel->HeaderText = L"Level";
			this->colLevel->Name = L"colLevel";
			this->colLevel->ReadOnly = true;
			//
			// colSemester
			//
			this->colSemester->FillWeight = 70;
			this->colSemester->HeaderText = L"Semester";
			this->colSemester->Name = L"colSemester";
			this->colSemester->ReadOnly = true;
			//
			// colType
			//
			this->colType->FillWeight = 70;
			this->colType->HeaderText = L"Type";
			this->colType->Name = L"colType";
			this->colType->ReadOnly = true;
			//
			// grpPrereq
			//
			this->grpPrereq->Controls->Add(this->gridPrereq);
			this->grpPrereq->Controls->Add(this->btnRemovePrereq);
			this->grpPrereq->Controls->Add(this->btnAddPrereq);
			this->grpPrereq->Controls->Add(this->cmbPrereq);
			this->grpPrereq->Controls->Add(this->label9);
			this->grpPrereq->Controls->Add(this->chkHasPrereq);
			this->grpPrereq->Location = System::Drawing::Point(700, 190);
			this->grpPrereq->Name = L"grpPrereq";
			this->grpPrereq->Size = System::Drawing::Size(640, 400);
			this->grpPrereq->TabIndex = 8;
			this->grpPrereq->TabStop = false;
			this->grpPrereq->Text = L"Prerequisites";
			//
			// chkHasPrereq
			//
			this->chkHasPrereq->AutoSize = true;
			this->chkHasPrereq->Location = System::Drawing::Point(20, 45);
			this->chkHasPrereq->Name = L"chkHasPrereq";
			this->chkHasPrereq->Size = System::Drawing::Size(334, 29);
			this->chkHasPrereq->TabIndex = 0;
			this->chkHasPrereq->Text = L"This course has prerequisites";
			this->chkHasPrereq->UseVisualStyleBackColor = true;
			this->chkHasPrereq->CheckedChanged += gcnew System::EventHandler(this, &frmAdminCourse::chkHasPrereq_CheckedChanged);
			//
			// label9
			//
			this->label9->AutoSize = true;
			this->label9->Location = System::Drawing::Point(20, 95);
			this->label9->Name = L"label9";
			this->label9->Size = System::Drawing::Size(84, 25);
			this->label9->TabIndex = 1;
			this->label9->Text = L"Course:";
			//
			// cmbPrereq
			//
			this->cmbPrereq->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbPrereq->FormattingEnabled = true;
			this->cmbPrereq->Location = System::Drawing::Point(130, 91);
			this->cmbPrereq->Name = L"cmbPrereq";
			this->cmbPrereq->Size = System::Drawing::Size(490, 33);
			this->cmbPrereq->TabIndex = 2;
			//
			// btnAddPrereq
			//
			this->btnAddPrereq->Location = System::Drawing::Point(360, 138);
			this->btnAddPrereq->Name = L"btnAddPrereq";
			this->btnAddPrereq->Size = System::Drawing::Size(120, 40);
			this->btnAddPrereq->TabIndex = 3;
			this->btnAddPrereq->Text = L"Add";
			this->btnAddPrereq->UseVisualStyleBackColor = true;
			this->btnAddPrereq->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnAddPrereq_Click);
			//
			// btnRemovePrereq
			//
			this->btnRemovePrereq->Location = System::Drawing::Point(500, 138);
			this->btnRemovePrereq->Name = L"btnRemovePrereq";
			this->btnRemovePrereq->Size = System::Drawing::Size(120, 40);
			this->btnRemovePrereq->TabIndex = 4;
			this->btnRemovePrereq->Text = L"Remove";
			this->btnRemovePrereq->UseVisualStyleBackColor = true;
			this->btnRemovePrereq->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnRemovePrereq_Click);
			//
			// gridPrereq
			//
			this->gridPrereq->AllowUserToAddRows = false;
			this->gridPrereq->AllowUserToDeleteRows = false;
			this->gridPrereq->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->gridPrereq->BackgroundColor = System::Drawing::Color::White;
			this->gridPrereq->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->gridPrereq->Columns->AddRange(gcnew cli::array< System::Windows::Forms::DataGridViewColumn^  >(2) {
				this->colPrereqId,
					this->colPrereqCourse
			});
			this->gridPrereq->Location = System::Drawing::Point(20, 195);
			this->gridPrereq->MultiSelect = false;
			this->gridPrereq->Name = L"gridPrereq";
			this->gridPrereq->ReadOnly = true;
			this->gridPrereq->RowHeadersVisible = false;
			this->gridPrereq->RowHeadersWidth = 50;
			this->gridPrereq->RowTemplate->Height = 33;
			this->gridPrereq->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->gridPrereq->Size = System::Drawing::Size(600, 185);
			this->gridPrereq->TabIndex = 5;
			//
			// colPrereqId
			//
			this->colPrereqId->HeaderText = L"PrereqId";
			this->colPrereqId->Name = L"colPrereqId";
			this->colPrereqId->ReadOnly = true;
			this->colPrereqId->Visible = false;
			//
			// colPrereqCourse
			//
			this->colPrereqCourse->HeaderText = L"Required course";
			this->colPrereqCourse->Name = L"colPrereqCourse";
			this->colPrereqCourse->ReadOnly = true;
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(330, 610);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 9;
			this->btnSave->Text = L"Save";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(470, 610);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 10;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->Location = System::Drawing::Point(610, 610);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(116, 40);
			this->btnDelete->TabIndex = 11;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnDelete_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(750, 610);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 12;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(890, 610);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 13;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(40, 670);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1300, 250);
			this->panel1->TabIndex = 14;
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->dataGridView1->Location = System::Drawing::Point(20, 15);
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->RowHeadersWidth = 50;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(1260, 220);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminCourse::dataGridView1_CellClick);
			//
			// label10
			//
			this->label10->AutoSize = true;
			this->label10->Location = System::Drawing::Point(330, 950);
			this->label10->Name = L"label10";
			this->label10->Size = System::Drawing::Size(136, 25);
			this->label10->TabIndex = 15;
			this->label10->Text = L"Find Course:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(480, 946);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(320, 31);
			this->txtFind->TabIndex = 16;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(830, 942);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 17;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminCourse::btnFind_Click);
			//
			// frmAdminCourse
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1380, 1010);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label10);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->grpPrereq);
			this->Controls->Add(this->grpProgrammes);
			this->Controls->Add(this->txtTitle);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->cmbCredit);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->txtCode);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->MaximizeBox = false;
			this->Name = L"frmAdminCourse";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Courses";
			this->grpProgrammes->ResumeLayout(false);
			this->grpProgrammes->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridProgrammes))->EndInit();
			this->grpPrereq->ResumeLayout(false);
			this->grpPrereq->PerformLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->gridPrereq))->EndInit();
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Fills the main grid. find matches part of the code or title, "" shows everything
		void LoadData(String^ find)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT c.id AS 'ID', c.course_code AS 'Code', c.course_title AS 'Title', c.course_credit AS 'Credit', "
					"IFNULL((SELECT GROUP_CONCAT(CONCAT(p.programme_name, ' (L', CAST(pc.level AS CHAR), ' S', pc.semester, ')') "
					"ORDER BY p.programme_name SEPARATOR '; ') "
					"FROM programme_courses pc JOIN programmes p ON p.id = pc.programme_id WHERE pc.course_id = c.id), '-') AS 'Programmes', "
					"IFNULL((SELECT GROUP_CONCAT(pr.course_code ORDER BY pr.course_code SEPARATOR ', ') "
					"FROM course_prerequisites cp JOIN courses pr ON pr.id = cp.prerequisite_course_id WHERE cp.course_id = c.id), '-') AS 'Prerequisites' "
					"FROM courses c "
					"WHERE c.course_code LIKE @like OR c.course_title LIKE @like "
					"ORDER BY c.course_code",
					"@like", "%" + find + "%");
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 25;
				dataGridView1->Columns["Code"]->FillWeight = 50;
				dataGridView1->Columns["Credit"]->FillWeight = 35;
				dataGridView1->Columns["Title"]->FillWeight = 160;
				dataGridView1->Columns["Programmes"]->FillWeight = 220;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void LoadProgrammes()
		{
			try {
				AdminDb::FillCombo(cmbProgramme, nullptr,
					"SELECT id, programme_name FROM programmes ORDER BY programme_name");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Every course, for the prerequisite dropdown
		void LoadCourseList()
		{
			try {
				AdminDb::FillCombo(cmbPrereq, nullptr,
					"SELECT id, CONCAT(course_code, ' - ', course_title) AS course FROM courses ORDER BY course_code");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one course, its programmes and its prerequisites into the form
		void LoadRecord(int id)
		{
			try {
				DataTable^ dt = AdminDb::Query("SELECT course_code, course_title, course_credit FROM courses WHERE id = @id", "@id", id);
				if (dt->Rows->Count == 0) {
					MessageBox::Show("The Course ID does not exist", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				globalCourseID = id;
				txtCode->Text = dt->Rows[0]["course_code"]->ToString();
				txtTitle->Text = dt->Rows[0]["course_title"]->ToString();
				cmbCredit->Text = dt->Rows[0]["course_credit"]->ToString();

				DataTable^ places = AdminDb::Query(
					"SELECT pc.programme_id, p.programme_name, pc.level, pc.semester, pc.course_type "
					"FROM programme_courses pc JOIN programmes p ON p.id = pc.programme_id "
					"WHERE pc.course_id = @id ORDER BY p.programme_name, pc.level, pc.semester", "@id", id);
				gridProgrammes->Rows->Clear();
				for each (DataRow ^ row in places->Rows) {
					gridProgrammes->Rows->Add(row["programme_id"], row["programme_name"], row["level"], row["semester"], row["course_type"]);
				}

				DataTable^ prereqs = AdminDb::Query(
					"SELECT cp.prerequisite_course_id, CONCAT(pr.course_code, ' - ', pr.course_title) AS course "
					"FROM course_prerequisites cp JOIN courses pr ON pr.id = cp.prerequisite_course_id "
					"WHERE cp.course_id = @id ORDER BY pr.course_code", "@id", id);
				chkHasPrereq->Checked = prereqs->Rows->Count > 0;// unticking also empties the list
				gridPrereq->Rows->Clear();
				for each (DataRow ^ row in prereqs->Rows) {
					gridPrereq->Rows->Add(row["prerequisite_course_id"], row["course"]);
				}
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		void ClearForm()
		{
			globalCourseID = 0;
			txtCode->Text = "";
			txtTitle->Text = "";
			cmbCredit->SelectedIndex = -1;
			cmbProgramme->SelectedIndex = -1;
			cmbLevel->SelectedIndex = -1;
			cmbSemester->SelectedIndex = -1;
			cmbType->SelectedIndex = 0;// Core
			gridProgrammes->Rows->Clear();
			chkHasPrereq->Checked = false;
			gridPrereq->Rows->Clear();
			cmbPrereq->SelectedIndex = -1;
			SetPrereqEnabled(false);
			txtFind->Text = "";
		}

		// The prerequisite controls only work while the box is ticked
		void SetPrereqEnabled(bool on)
		{
			label9->Enabled = on;
			cmbPrereq->Enabled = on;
			btnAddPrereq->Enabled = on;
			btnRemovePrereq->Enabled = on;
			gridPrereq->Enabled = on;
		}

		// Checks the form before Save or Update
		bool IsValid()
		{
			if (AdminDb::IsMissing(txtCode, "the Course Code")) {
				return false;
			}
			if (AdminDb::IsMissing(txtTitle, "the Course Title")) {
				return false;
			}
			if (AdminDb::IsNotPicked(cmbCredit, "the Course Credit")) {
				return false;
			}
			if (gridProgrammes->Rows->Count == 0) {
				MessageBox::Show("Add at least one programme that offers this course", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (chkHasPrereq->Checked && gridPrereq->Rows->Count == 0) {
				MessageBox::Show("Add at least one prerequisite, or untick 'This course has prerequisites'", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			return true;
		}

		// Saves a new course (id 0) or updates one, together with its programmes and prerequisites.
		// Everything is in one transaction so a failure leaves nothing half saved.
		void SaveCourse(int id)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
			MySqlTransaction^ trans = nullptr;
			try {
				conn->Open();
				trans = conn->BeginTransaction();
				int courseID = id;
				if (id == 0) {
					courseID = static_cast<int>(AdminDb::ExecuteIn(conn, trans,
						"INSERT INTO courses (course_code, course_title, course_credit) VALUES (@code, @title, @credit)",
						"@code", txtCode->Text->Trim(), "@title", txtTitle->Text->Trim(), "@credit", Convert::ToInt32(cmbCredit->Text)));
				}
				else {
					AdminDb::ExecuteIn(conn, trans,
						"UPDATE courses SET course_code = @code, course_title = @title, course_credit = @credit WHERE id = @id",
						"@code", txtCode->Text->Trim(), "@title", txtTitle->Text->Trim(), "@credit", Convert::ToInt32(cmbCredit->Text), "@id", id);
					// the lists below are saved again from scratch
					AdminDb::ExecuteIn(conn, trans, "DELETE FROM programme_courses WHERE course_id = @id", "@id", id);
					AdminDb::ExecuteIn(conn, trans, "DELETE FROM course_prerequisites WHERE course_id = @id", "@id", id);
				}

				for each (DataGridViewRow ^ row in gridProgrammes->Rows) {
					AdminDb::ExecuteIn(conn, trans,
						"INSERT INTO programme_courses (programme_id, course_id, level, semester, course_type) "
						"VALUES (@prog, @course, @level, @semester, @type)",
						"@prog", Convert::ToInt32(row->Cells["colProgId"]->Value), "@course", courseID,
						"@level", Convert::ToInt32(row->Cells["colLevel"]->Value),
						"@semester", row->Cells["colSemester"]->Value->ToString(), "@type", row->Cells["colType"]->Value->ToString());
				}
				if (chkHasPrereq->Checked) {
					for each (DataGridViewRow ^ row in gridPrereq->Rows) {
						AdminDb::ExecuteIn(conn, trans,
							"INSERT INTO course_prerequisites (course_id, prerequisite_course_id) VALUES (@course, @prereq)",
							"@course", courseID, "@prereq", Convert::ToInt32(row->Cells["colPrereqId"]->Value));
					}
				}
				trans->Commit();
				MessageBox::Show(id == 0 ? "Course is saved successfully" : "Update is successful");
				ClearForm();
				LoadCourseList();
				LoadData("");
			}
			catch (Exception^ ex) {
				AdminDb::Rollback(trans);
				AdminDb::ShowError(ex, "A course with that code already exists", nullptr);
			}
			finally {
				conn->Close();
			}
		}

	private: System::Void btnAddProgramme_Click(System::Object^ sender, System::EventArgs^ e) {
		if (AdminDb::IsNotPicked(cmbProgramme, "a Programme")) {
			return;
		}
		if (AdminDb::IsNotPicked(cmbLevel, "the Level")) {
			return;
		}
		if (AdminDb::IsNotPicked(cmbSemester, "the Semester")) {
			return;
		}
		if (AdminDb::IsNotPicked(cmbType, "the course Type")) {
			return;
		}
		int progID = AdminDb::SelectedId(cmbProgramme);
		for each (DataGridViewRow ^ row in gridProgrammes->Rows) {
			if (Convert::ToInt32(row->Cells["colProgId"]->Value) == progID &&
				String::Equals(row->Cells["colLevel"]->Value->ToString(), cmbLevel->Text) &&
				String::Equals(row->Cells["colSemester"]->Value->ToString(), cmbSemester->Text)) {
				MessageBox::Show("The course is already in that programme for this level and semester", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
		}
		gridProgrammes->Rows->Add(progID, cmbProgramme->Text, cmbLevel->Text, cmbSemester->Text, cmbType->Text);
	}
	private: System::Void btnRemoveProgramme_Click(System::Object^ sender, System::EventArgs^ e) {
		if (gridProgrammes->SelectedRows->Count == 0) {
			MessageBox::Show("Click the programme to remove in the list first", "Remove Programme",
				MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		gridProgrammes->Rows->Remove(gridProgrammes->SelectedRows[0]);
	}
	private: System::Void chkHasPrereq_CheckedChanged(System::Object^ sender, System::EventArgs^ e) {
		SetPrereqEnabled(chkHasPrereq->Checked);
		if (!chkHasPrereq->Checked) {
			gridPrereq->Rows->Clear();// no prerequisites, so nothing in the list
		}
	}
	private: System::Void btnAddPrereq_Click(System::Object^ sender, System::EventArgs^ e) {
		if (AdminDb::IsNotPicked(cmbPrereq, "the required course")) {
			return;
		}
		int prereqID = AdminDb::SelectedId(cmbPrereq);
		if (prereqID == globalCourseID) {
			MessageBox::Show("A course can't be a prerequisite of itself", "Data Entry Error",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		for each (DataGridViewRow ^ row in gridPrereq->Rows) {
			if (Convert::ToInt32(row->Cells["colPrereqId"]->Value) == prereqID) {
				MessageBox::Show("That course is already in the list", "Data Entry Error",
					MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return;
			}
		}
		gridPrereq->Rows->Add(prereqID, cmbPrereq->Text);
	}
	private: System::Void btnRemovePrereq_Click(System::Object^ sender, System::EventArgs^ e) {
		if (gridPrereq->SelectedRows->Count == 0) {
			MessageBox::Show("Click the prerequisite to remove in the list first", "Remove Prerequisite",
				MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		gridPrereq->Rows->Remove(gridPrereq->SelectedRows[0]);
	}
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		if (IsValid()) {
			SaveCourse(0);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalCourseID == 0) {
			MessageBox::Show("No Course selected. Click one in the list or use Find first.", "Select Course",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (IsValid()) {
			SaveCourse(globalCourseID);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalCourseID == 0) {
			MessageBox::Show("No Course selected. Click one in the list or use Find first.", "Select Course",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (MessageBox::Show("Delete the course " + txtCode->Text->Trim() + "?", "Confirm Delete",
			MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		MySqlConnection^ conn = gcnew MySqlConnection(AdminDb::ConnectionStr);
		MySqlTransaction^ trans = nullptr;
		try {
			conn->Open();
			trans = conn->BeginTransaction();
			AdminDb::ExecuteIn(conn, trans, "DELETE FROM programme_courses WHERE course_id = @id", "@id", globalCourseID);
			AdminDb::ExecuteIn(conn, trans, "DELETE FROM course_prerequisites WHERE course_id = @id", "@id", globalCourseID);
			AdminDb::ExecuteIn(conn, trans, "DELETE FROM courses WHERE id = @id", "@id", globalCourseID);
			trans->Commit();
			MessageBox::Show("The course is deleted successfully");
			ClearForm();
			LoadCourseList();
			LoadData("");
		}
		catch (Exception^ ex) {
			AdminDb::Rollback(trans);// puts the programmes and prerequisites back
			AdminDb::ShowError(ex, nullptr,
				"This course can't be deleted because students have registered for it, it is allocated to a lecturer, "
				"or it is a prerequisite of another course.");
		}
		finally {
			conn->Close();
		}
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		ClearForm();
		LoadData("");
	}
	private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ find = txtFind->Text->Trim();
		LoadData(find);
		if (dataGridView1->Rows->Count == 1) {
			LoadRecord(Convert::ToInt32(dataGridView1->Rows[0]->Cells["ID"]->Value));// one match, load it straight away
		}
		else if (dataGridView1->Rows->Count == 0) {
			MessageBox::Show("No course matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
		}
	}
	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) {
			return;// header row
		}
		LoadRecord(Convert::ToInt32(dataGridView1->Rows[e->RowIndex]->Cells["ID"]->Value));
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
