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
	/// Administration > Publish Grades
	/// Lists the grades lecturers have entered for a session, semester and course and flips
	/// grades.is_published. Students only see published grades on their Overall Grades page.
	/// </summary>
	public ref class frmAdminPublish : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		bool loading = false;// stops the dropdown events firing while the dropdowns are being filled

	public:
		frmAdminPublish(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminPublish(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			LoadSessions();
			LoadCourses();
			LoadGrades();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminPublish()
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
	private: System::Windows::Forms::Label^ lblSummary;
	private: System::Windows::Forms::ComboBox^ cmbSession;
	private: System::Windows::Forms::ComboBox^ cmbSemester;
	private: System::Windows::Forms::ComboBox^ cmbCourse;
	private: System::Windows::Forms::Button^ btnShow;
	private: System::Windows::Forms::Panel^ panel1;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
	private: System::Windows::Forms::Button^ btnPublishSelected;
	private: System::Windows::Forms::Button^ btnUnpublishSelected;
	private: System::Windows::Forms::Button^ btnPublishAll;
	private: System::Windows::Forms::Button^ btnCancel;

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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminPublish::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			this->cmbSession = (gcnew System::Windows::Forms::ComboBox());
			this->cmbSemester = (gcnew System::Windows::Forms::ComboBox());
			this->cmbCourse = (gcnew System::Windows::Forms::ComboBox());
			this->btnShow = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->btnPublishSelected = (gcnew System::Windows::Forms::Button());
			this->btnUnpublishSelected = (gcnew System::Windows::Forms::Button());
			this->btnPublishAll = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1->SuspendLayout();
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 13.875F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(520, 20);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(282, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Publish Grades";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(60, 94);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(88, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Session:";
			//
			// cmbSession
			//
			this->cmbSession->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSession->FormattingEnabled = true;
			this->cmbSession->Location = System::Drawing::Point(170, 90);
			this->cmbSession->Name = L"cmbSession";
			this->cmbSession->Size = System::Drawing::Size(220, 33);
			this->cmbSession->TabIndex = 2;
			this->cmbSession->SelectedIndexChanged += gcnew System::EventHandler(this, &frmAdminPublish::filter_Changed);
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(420, 94);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(104, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Semester:";
			//
			// cmbSemester
			//
			this->cmbSemester->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbSemester->FormattingEnabled = true;
			this->cmbSemester->Items->AddRange(gcnew cli::array< System::Object^  >(2) { L"1", L"2" });
			this->cmbSemester->Location = System::Drawing::Point(540, 90);
			this->cmbSemester->Name = L"cmbSemester";
			this->cmbSemester->Size = System::Drawing::Size(100, 33);
			this->cmbSemester->TabIndex = 4;
			this->cmbSemester->SelectedIndexChanged += gcnew System::EventHandler(this, &frmAdminPublish::filter_Changed);
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(670, 94);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(84, 25);
			this->label4->TabIndex = 5;
			this->label4->Text = L"Course:";
			//
			// cmbCourse
			//
			this->cmbCourse->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbCourse->FormattingEnabled = true;
			this->cmbCourse->Location = System::Drawing::Point(770, 90);
			this->cmbCourse->Name = L"cmbCourse";
			this->cmbCourse->Size = System::Drawing::Size(510, 33);
			this->cmbCourse->TabIndex = 6;
			//
			// btnShow
			//
			this->btnShow->Location = System::Drawing::Point(170, 146);
			this->btnShow->Name = L"btnShow";
			this->btnShow->Size = System::Drawing::Size(200, 40);
			this->btnShow->TabIndex = 7;
			this->btnShow->Text = L"Show Grades";
			this->btnShow->UseVisualStyleBackColor = true;
			this->btnShow->Click += gcnew System::EventHandler(this, &frmAdminPublish::btnShow_Click);
			//
			// lblSummary
			//
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 7.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSummary->Location = System::Drawing::Point(400, 154);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->Size = System::Drawing::Size(20, 25);
			this->lblSummary->TabIndex = 8;
			this->lblSummary->Text = L"-";
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 206);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1220, 480);
			this->panel1->TabIndex = 9;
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
			this->dataGridView1->Location = System::Drawing::Point(20, 20);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->RowHeadersWidth = 50;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(1180, 440);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->DataBindingComplete += gcnew System::Windows::Forms::DataGridViewBindingCompleteEventHandler(this, &frmAdminPublish::dataGridView1_DataBindingComplete);
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->ForeColor = System::Drawing::Color::DimGray;
			this->label5->Location = System::Drawing::Point(60, 696);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(430, 25);
			this->label5->TabIndex = 10;
			this->label5->Text = L"Hold Ctrl or Shift to select several rows.";
			//
			// btnPublishSelected
			//
			this->btnPublishSelected->Location = System::Drawing::Point(256, 740);
			this->btnPublishSelected->Name = L"btnPublishSelected";
			this->btnPublishSelected->Size = System::Drawing::Size(200, 40);
			this->btnPublishSelected->TabIndex = 11;
			this->btnPublishSelected->Text = L"Publish Selected";
			this->btnPublishSelected->UseVisualStyleBackColor = true;
			this->btnPublishSelected->Click += gcnew System::EventHandler(this, &frmAdminPublish::btnPublishSelected_Click);
			//
			// btnUnpublishSelected
			//
			this->btnUnpublishSelected->Location = System::Drawing::Point(480, 740);
			this->btnUnpublishSelected->Name = L"btnUnpublishSelected";
			this->btnUnpublishSelected->Size = System::Drawing::Size(220, 40);
			this->btnUnpublishSelected->TabIndex = 12;
			this->btnUnpublishSelected->Text = L"Unpublish Selected";
			this->btnUnpublishSelected->UseVisualStyleBackColor = true;
			this->btnUnpublishSelected->Click += gcnew System::EventHandler(this, &frmAdminPublish::btnUnpublishSelected_Click);
			//
			// btnPublishAll
			//
			this->btnPublishAll->Location = System::Drawing::Point(724, 740);
			this->btnPublishAll->Name = L"btnPublishAll";
			this->btnPublishAll->Size = System::Drawing::Size(220, 40);
			this->btnPublishAll->TabIndex = 13;
			this->btnPublishAll->Text = L"Publish All Shown";
			this->btnPublishAll->UseVisualStyleBackColor = true;
			this->btnPublishAll->Click += gcnew System::EventHandler(this, &frmAdminPublish::btnPublishAll_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(968, 740);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 14;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminPublish::btnCancel_Click);
			//
			// frmAdminPublish
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1340, 810);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnPublishAll);
			this->Controls->Add(this->btnUnpublishSelected);
			this->Controls->Add(this->btnPublishSelected);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->btnShow);
			this->Controls->Add(this->cmbCourse);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->cmbSemester);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->cmbSession);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminPublish";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Publish Grades";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Session dropdown, starting on the active session and its current semester
		void LoadSessions()
		{
			loading = true;
			try {
				AdminDb::FillCombo(cmbSession, nullptr, "SELECT id, session_name FROM academic_sessions ORDER BY session_name DESC");
				DataTable^ dt = AdminDb::Query("SELECT id, current_semester FROM academic_sessions WHERE is_active = 1 ORDER BY id DESC LIMIT 1");
				if (dt->Rows->Count > 0) {
					AdminDb::SelectId(cmbSession, Convert::ToInt32(dt->Rows[0]["id"]));
					cmbSemester->Text = dt->Rows[0]["current_semester"]->ToString();
				}
				else {
					cmbSemester->SelectedIndex = 0;
				}
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
			loading = false;
		}

		// Courses that have registrations in the picked session and semester
		void LoadCourses()
		{
			loading = true;
			try {
				AdminDb::FillCombo(cmbCourse, "(All courses)",
					"SELECT DISTINCT c.id, CONCAT(c.course_code, ' - ', c.course_title) AS course "
					"FROM enrollments e JOIN courses c ON c.id = e.course_id "
					"WHERE e.session_id = @session AND e.semester = @semester ORDER BY course",
					"@session", AdminDb::SelectedId(cmbSession), "@semester", cmbSemester->Text);
				cmbCourse->SelectedIndex = 0;// all courses
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
			loading = false;
		}

		// Fills the grid with the grades for the picked session, semester and course
		void LoadGrades()
		{
			if (cmbSession->SelectedIndex < 0 || cmbSemester->SelectedIndex < 0) {
				return;
			}
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT g.id AS 'ID', st.index_number AS 'Index Number', CONCAT(u.first_name, ' ', u.last_name) AS 'Student', "
					"c.course_code AS 'Code', c.course_title AS 'Course', g.score AS 'Score', IFNULL(g.grade_letter, '-') AS 'Grade', "
					"IF(g.is_published = 1, 'Published', 'Not published') AS 'Status' "
					"FROM grades g "
					"JOIN enrollments e ON e.id = g.enrollment_id "
					"JOIN students st ON st.id = e.student_id "
					"JOIN users u ON u.id = st.user_id "
					"JOIN courses c ON c.id = e.course_id "
					"WHERE e.session_id = @session AND e.semester = @semester AND (@course = 0 OR e.course_id = @course) "
					"ORDER BY c.course_code, st.index_number",
					"@session", AdminDb::SelectedId(cmbSession), "@semester", cmbSemester->Text,
					"@course", AdminDb::SelectedId(cmbCourse));
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 30;
				dataGridView1->Columns["Code"]->FillWeight = 60;
				dataGridView1->Columns["Course"]->FillWeight = 160;
				dataGridView1->Columns["Score"]->FillWeight = 50;
				dataGridView1->Columns["Grade"]->FillWeight = 50;

				int published = 0;
				for each (DataRow ^ row in dt->Rows) {
					if (String::Equals(row["Status"]->ToString(), "Published")) {
						published++;
					}
				}
				if (dt->Rows->Count == 0) {
					lblSummary->Text = "No grades have been entered for this selection yet";
				}
				else {
					lblSummary->Text = String::Format("{0} of {1} grades published", published, dt->Rows->Count);
				}
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Sets is_published on the given grade ids. graded_at = graded_at stops MySQL
		// changing the time the grade was entered (that column updates itself on every change).
		void SetPublished(System::Collections::Generic::List<int>^ ids, bool publish)
		{
			if (ids->Count == 0) {
				MessageBox::Show("Select the grades in the list first", "Publish Grades", MessageBoxButtons::OK, MessageBoxIcon::Information);
				return;
			}
			// the ids come from the grid as numbers, so they are safe to put straight into the IN list
			System::Text::StringBuilder^ idList = gcnew System::Text::StringBuilder();
			for (int i = 0; i < ids->Count; i++) {
				if (i > 0) {
					idList->Append(",");
				}
				idList->Append(ids[i]);
			}
			try {
				AdminDb::Execute(
					"UPDATE grades SET is_published = @publish, graded_at = graded_at WHERE id IN (" + idList->ToString() + ")",
					"@publish", publish ? 1 : 0);
				LoadGrades();
				String^ done = "unpublished";
				if (publish) {
					done = "published";
				}
				MessageBox::Show(String::Format("{0} grade(s) {1}", ids->Count, done));
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		System::Collections::Generic::List<int>^ SelectedIds()
		{
			System::Collections::Generic::List<int>^ ids = gcnew System::Collections::Generic::List<int>();
			for each (DataGridViewRow ^ row in dataGridView1->SelectedRows) {
				ids->Add(Convert::ToInt32(row->Cells["ID"]->Value));
			}
			return ids;
		}

	private: System::Void filter_Changed(System::Object^ sender, System::EventArgs^ e) {
		if (loading) {
			return;
		}
		LoadCourses();// the course list depends on the session and semester
		LoadGrades();
	}
	private: System::Void btnShow_Click(System::Object^ sender, System::EventArgs^ e) {
		if (AdminDb::IsNotPicked(cmbSession, "a Session") || AdminDb::IsNotPicked(cmbSemester, "the Semester")) {
			return;
		}
		LoadGrades();
	}
	// Published rows are shaded green so they stand out
	private: System::Void dataGridView1_DataBindingComplete(System::Object^ sender, System::Windows::Forms::DataGridViewBindingCompleteEventArgs^ e) {
		if (!dataGridView1->Columns->Contains("Status")) {
			return;
		}
		for each (DataGridViewRow ^ row in dataGridView1->Rows) {
			bool isPublished = String::Equals(row->Cells["Status"]->Value->ToString(), "Published");
			row->DefaultCellStyle->BackColor = isPublished ? System::Drawing::Color::Honeydew : System::Drawing::Color::White;
		}
		dataGridView1->ClearSelection();
	}
	private: System::Void btnPublishSelected_Click(System::Object^ sender, System::EventArgs^ e) {
		SetPublished(SelectedIds(), true);
	}
	private: System::Void btnUnpublishSelected_Click(System::Object^ sender, System::EventArgs^ e) {
		SetPublished(SelectedIds(), false);
	}
	private: System::Void btnPublishAll_Click(System::Object^ sender, System::EventArgs^ e) {
		if (dataGridView1->Rows->Count == 0) {
			MessageBox::Show("There are no grades in the list to publish", "Publish Grades", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}
		if (MessageBox::Show(String::Format("Publish all {0} grades in the list? Students will be able to see them.", dataGridView1->Rows->Count),
			"Confirm Publish", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		System::Collections::Generic::List<int>^ ids = gcnew System::Collections::Generic::List<int>();
		for each (DataGridViewRow ^ row in dataGridView1->Rows) {
			ids->Add(Convert::ToInt32(row->Cells["ID"]->Value));
		}
		SetPublished(ids, true);
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
