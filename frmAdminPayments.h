#pragma once
#include "user.h"
#include "adminDb.h"
#include "AdminUser.h"
#include "Fee.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace MySql::Data::MySqlClient;

	/// <summary>
	/// Administration > Fee Payments
	/// Records what a student has paid towards a fee and shows their balance. Once a student has paid
	/// the share the fee asks for, they are cleared for registration and/or results automatically.
	/// </summary>
	public ref class frmAdminPayments : public System::Windows::Forms::Form
	{
		User^ user = gcnew User();
		int globalStudentID = 0;     // students.id of the picked student, 0 means none
		int globalPaymentID = 0;     // payment picked from the grid, 0 means none
		int globalPaymentFeeID = 0;  // the fee that payment belongs to
		bool loading = false;        // true while the code fills the dropdowns, so their change events are ignored

	public:
		frmAdminPayments(void)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
		}
		frmAdminPayments(User^ u)
		{
			InitializeComponent();
			AdminDb::FitToScreen(this);
			user = u;
			for each (String^ method in Fee::paymentMethods()) {
				cmbMethod->Items->Add(method);
			}
			LoadStudents("");
			ClearForm();
			LoadPayments();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmAdminPayments()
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
	private: System::Windows::Forms::Label^ lblSummary;
	private: System::Windows::Forms::Label^ lblClearance;
	private: System::Windows::Forms::ComboBox^ cmbStudent;
	private: System::Windows::Forms::ComboBox^ cmbFee;
	private: System::Windows::Forms::TextBox^ txtAmount;
	private: System::Windows::Forms::ComboBox^ cmbMethod;
	private: System::Windows::Forms::TextBox^ txtReference;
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
			System::ComponentModel::ComponentResourceManager^ resources = (gcnew System::ComponentModel::ComponentResourceManager(frmAdminPayments::typeid));
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->label3 = (gcnew System::Windows::Forms::Label());
			this->label4 = (gcnew System::Windows::Forms::Label());
			this->label5 = (gcnew System::Windows::Forms::Label());
			this->label6 = (gcnew System::Windows::Forms::Label());
			this->label7 = (gcnew System::Windows::Forms::Label());
			this->lblSummary = (gcnew System::Windows::Forms::Label());
			this->lblClearance = (gcnew System::Windows::Forms::Label());
			this->cmbStudent = (gcnew System::Windows::Forms::ComboBox());
			this->cmbFee = (gcnew System::Windows::Forms::ComboBox());
			this->txtAmount = (gcnew System::Windows::Forms::TextBox());
			this->cmbMethod = (gcnew System::Windows::Forms::ComboBox());
			this->txtReference = (gcnew System::Windows::Forms::TextBox());
			this->btnSave = (gcnew System::Windows::Forms::Button());
			this->btnUpdate = (gcnew System::Windows::Forms::Button());
			this->btnDelete = (gcnew System::Windows::Forms::Button());
			this->btnClear = (gcnew System::Windows::Forms::Button());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			this->panel1 = (gcnew System::Windows::Forms::Panel());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->txtFind = (gcnew System::Windows::Forms::TextBox());
			this->btnFind = (gcnew System::Windows::Forms::Button());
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
			this->label1->Size = System::Drawing::Size(231, 42);
			this->label1->TabIndex = 0;
			this->label1->Text = L"Fee Payments";
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Location = System::Drawing::Point(100, 90);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(89, 25);
			this->label2->TabIndex = 1;
			this->label2->Text = L"Student:";
			//
			// cmbStudent
			//
			this->cmbStudent->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbStudent->FormattingEnabled = true;
			this->cmbStudent->Location = System::Drawing::Point(300, 86);
			this->cmbStudent->Name = L"cmbStudent";
			this->cmbStudent->Size = System::Drawing::Size(600, 33);
			this->cmbStudent->TabIndex = 2;
			this->cmbStudent->SelectedIndexChanged += gcnew System::EventHandler(this, &frmAdminPayments::cmbStudent_SelectedIndexChanged);
			//
			// label3
			//
			this->label3->AutoSize = true;
			this->label3->Location = System::Drawing::Point(100, 145);
			this->label3->Name = L"label3";
			this->label3->Size = System::Drawing::Size(51, 25);
			this->label3->TabIndex = 3;
			this->label3->Text = L"Fee:";
			//
			// cmbFee
			//
			this->cmbFee->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbFee->FormattingEnabled = true;
			this->cmbFee->Location = System::Drawing::Point(300, 141);
			this->cmbFee->Name = L"cmbFee";
			this->cmbFee->Size = System::Drawing::Size(600, 33);
			this->cmbFee->TabIndex = 4;
			this->cmbFee->SelectedIndexChanged += gcnew System::EventHandler(this, &frmAdminPayments::cmbFee_SelectedIndexChanged);
			//
			// lblSummary
			//
			this->lblSummary->AutoSize = true;
			this->lblSummary->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 7.875F, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblSummary->Location = System::Drawing::Point(100, 198);
			this->lblSummary->Name = L"lblSummary";
			this->lblSummary->Size = System::Drawing::Size(340, 25);
			this->lblSummary->TabIndex = 5;
			this->lblSummary->Text = L"Pick a student to see their fees";
			//
			// lblClearance
			//
			this->lblClearance->AutoSize = true;
			this->lblClearance->Location = System::Drawing::Point(100, 236);
			this->lblClearance->Name = L"lblClearance";
			this->lblClearance->Size = System::Drawing::Size(0, 25);
			this->lblClearance->TabIndex = 6;
			//
			// label4
			//
			this->label4->AutoSize = true;
			this->label4->Location = System::Drawing::Point(100, 292);
			this->label4->Name = L"label4";
			this->label4->Size = System::Drawing::Size(150, 25);
			this->label4->TabIndex = 7;
			this->label4->Text = L"Amount (GHS):";
			//
			// txtAmount
			//
			this->txtAmount->Location = System::Drawing::Point(300, 288);
			this->txtAmount->Name = L"txtAmount";
			this->txtAmount->Size = System::Drawing::Size(180, 31);
			this->txtAmount->TabIndex = 8;
			//
			// label5
			//
			this->label5->AutoSize = true;
			this->label5->Location = System::Drawing::Point(520, 292);
			this->label5->Name = L"label5";
			this->label5->Size = System::Drawing::Size(84, 25);
			this->label5->TabIndex = 9;
			this->label5->Text = L"Method:";
			//
			// cmbMethod
			//
			this->cmbMethod->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
			this->cmbMethod->FormattingEnabled = true;
			this->cmbMethod->Location = System::Drawing::Point(620, 288);
			this->cmbMethod->Name = L"cmbMethod";
			this->cmbMethod->Size = System::Drawing::Size(230, 33);
			this->cmbMethod->TabIndex = 10;
			//
			// label6
			//
			this->label6->AutoSize = true;
			this->label6->Location = System::Drawing::Point(880, 292);
			this->label6->Name = L"label6";
			this->label6->Size = System::Drawing::Size(111, 25);
			this->label6->TabIndex = 11;
			this->label6->Text = L"Reference:";
			//
			// txtReference
			//
			this->txtReference->Location = System::Drawing::Point(1000, 288);
			this->txtReference->Name = L"txtReference";
			this->txtReference->Size = System::Drawing::Size(240, 31);
			this->txtReference->TabIndex = 12;
			//
			// btnSave
			//
			this->btnSave->Location = System::Drawing::Point(300, 350);
			this->btnSave->Name = L"btnSave";
			this->btnSave->Size = System::Drawing::Size(116, 40);
			this->btnSave->TabIndex = 13;
			this->btnSave->Text = L"Record";
			this->btnSave->UseVisualStyleBackColor = true;
			this->btnSave->Click += gcnew System::EventHandler(this, &frmAdminPayments::btnSave_Click);
			//
			// btnUpdate
			//
			this->btnUpdate->Location = System::Drawing::Point(440, 350);
			this->btnUpdate->Name = L"btnUpdate";
			this->btnUpdate->Size = System::Drawing::Size(116, 40);
			this->btnUpdate->TabIndex = 14;
			this->btnUpdate->Text = L"Update";
			this->btnUpdate->UseVisualStyleBackColor = true;
			this->btnUpdate->Click += gcnew System::EventHandler(this, &frmAdminPayments::btnUpdate_Click);
			//
			// btnDelete
			//
			this->btnDelete->Location = System::Drawing::Point(580, 350);
			this->btnDelete->Name = L"btnDelete";
			this->btnDelete->Size = System::Drawing::Size(116, 40);
			this->btnDelete->TabIndex = 15;
			this->btnDelete->Text = L"Delete";
			this->btnDelete->UseVisualStyleBackColor = true;
			this->btnDelete->Click += gcnew System::EventHandler(this, &frmAdminPayments::btnDelete_Click);
			//
			// btnClear
			//
			this->btnClear->Location = System::Drawing::Point(720, 350);
			this->btnClear->Name = L"btnClear";
			this->btnClear->Size = System::Drawing::Size(116, 40);
			this->btnClear->TabIndex = 16;
			this->btnClear->Text = L"Clear";
			this->btnClear->UseVisualStyleBackColor = true;
			this->btnClear->Click += gcnew System::EventHandler(this, &frmAdminPayments::btnClear_Click);
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(860, 350);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(116, 40);
			this->btnCancel->TabIndex = 17;
			this->btnCancel->Text = L"Cancel";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmAdminPayments::btnCancel_Click);
			//
			// panel1
			//
			this->panel1->Controls->Add(this->dataGridView1);
			this->panel1->Location = System::Drawing::Point(60, 420);
			this->panel1->Name = L"panel1";
			this->panel1->Size = System::Drawing::Size(1180, 360);
			this->panel1->TabIndex = 18;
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
			this->dataGridView1->MultiSelect = false;
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->RowHeadersWidth = 50;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->SelectionMode = System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
			this->dataGridView1->Size = System::Drawing::Size(1140, 320);
			this->dataGridView1->TabIndex = 0;
			this->dataGridView1->CellClick += gcnew System::Windows::Forms::DataGridViewCellEventHandler(this, &frmAdminPayments::dataGridView1_CellClick);
			//
			// label7
			//
			this->label7->AutoSize = true;
			this->label7->Location = System::Drawing::Point(220, 814);
			this->label7->Name = L"label7";
			this->label7->Size = System::Drawing::Size(139, 25);
			this->label7->TabIndex = 19;
			this->label7->Text = L"Find Student:";
			//
			// txtFind
			//
			this->txtFind->Location = System::Drawing::Point(400, 810);
			this->txtFind->Name = L"txtFind";
			this->txtFind->Size = System::Drawing::Size(420, 31);
			this->txtFind->TabIndex = 20;
			//
			// btnFind
			//
			this->btnFind->Location = System::Drawing::Point(850, 806);
			this->btnFind->Name = L"btnFind";
			this->btnFind->Size = System::Drawing::Size(116, 40);
			this->btnFind->TabIndex = 21;
			this->btnFind->Text = L"Find";
			this->btnFind->UseVisualStyleBackColor = true;
			this->btnFind->Click += gcnew System::EventHandler(this, &frmAdminPayments::btnFind_Click);
			//
			// frmAdminPayments
			//
			this->AcceptButton = this->btnFind;
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->BackColor = System::Drawing::SystemColors::ScrollBar;
			this->ClientSize = System::Drawing::Size(1300, 880);
			this->Controls->Add(this->btnFind);
			this->Controls->Add(this->txtFind);
			this->Controls->Add(this->label7);
			this->Controls->Add(this->panel1);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->btnClear);
			this->Controls->Add(this->btnDelete);
			this->Controls->Add(this->btnUpdate);
			this->Controls->Add(this->btnSave);
			this->Controls->Add(this->txtReference);
			this->Controls->Add(this->label6);
			this->Controls->Add(this->cmbMethod);
			this->Controls->Add(this->label5);
			this->Controls->Add(this->txtAmount);
			this->Controls->Add(this->label4);
			this->Controls->Add(this->lblClearance);
			this->Controls->Add(this->lblSummary);
			this->Controls->Add(this->cmbFee);
			this->Controls->Add(this->label3);
			this->Controls->Add(this->cmbStudent);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->label1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedSingle;
			this->Icon = (cli::safe_cast<System::Drawing::Icon^>(resources->GetObject(L"$this.Icon")));
			this->Name = L"frmAdminPayments";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"Fee Payments";
			this->panel1->ResumeLayout(false);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// The signed in admin. frmMain passes an Admin; this covers a plain User just in case.
		Admin^ CurrentAdmin()
		{
			Admin^ admin = dynamic_cast<Admin^>(user);
			if (admin == nullptr) {
				admin = gcnew Admin();
				admin->id = user->id;
			}
			return admin;
		}

		static String^ YesNo(bool value)
		{
			if (value) {
				return "Yes";
			}
			return "No";
		}

		// Fills the Student dropdown. find matches part of the index number or name, "" lists everyone.
		void LoadStudents(String^ find)
		{
			bool wasLoading = loading;
			loading = true;
			try {
				AdminDb::FillCombo(cmbStudent, nullptr,
					"SELECT st.id, CONCAT(st.index_number, ' - ', u.first_name, ' ', u.last_name) AS name "
					"FROM students st JOIN users u ON u.id = st.user_id "
					"WHERE st.index_number LIKE @like OR CONCAT(u.first_name, ' ', u.last_name) LIKE @like "
					"ORDER BY st.index_number",
					"@like", "%" + find + "%");
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
			loading = wasLoading;
		}

		// Lists the fees set for the student's programme and picks the one for the active
		// session and their current level. studentID 0 empties the Fee dropdown.
		void PickStudent(int studentID)
		{
			globalStudentID = studentID;
			bool wasLoading = loading;
			loading = true;
			try {
				if (studentID == 0) {
					cmbFee->DataSource = nullptr;
				}
				else {
					AdminDb::FillCombo(cmbFee, nullptr,
						"SELECT f.id, CONCAT(s.session_name, ', Level ', f.level, ', GHS ', FORMAT(f.total_amount, 2)) AS name "
						"FROM fee_structures f "
						"JOIN students st ON st.programme_id = f.programme_id "
						"JOIN academic_sessions s ON s.id = f.session_id "
						"WHERE st.id = @student "
						"ORDER BY s.id DESC, f.level DESC",
						"@student", studentID);
					Fee^ current = Fee::forStudent(studentID, AdminDb::ActiveSessionId());
					if (current != nullptr) {
						AdminDb::SelectId(cmbFee, current->id);
					}
					else if (cmbFee->Items->Count > 0) {
						cmbFee->SelectedIndex = 0;
					}
				}
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
			loading = wasLoading;
			ShowSummary();
		}

		// Shows the picked fee, what the student has paid, the balance and their clearance in that session
		void ShowSummary()
		{
			lblClearance->Text = "";
			if (globalStudentID == 0) {
				lblSummary->Text = "Pick a student to see their fees";
				return;
			}
			if (cmbFee->Items->Count == 0) {
				lblSummary->Text = "No fee is set for this student's programme yet. Add one in System Setup > Set Fees.";
				return;
			}
			int feeID = AdminDb::SelectedId(cmbFee);
			if (feeID == 0) {
				lblSummary->Text = "Pick the fee the payment is for";
				return;
			}
			try {
				Fee^ fee = Fee::load(feeID);
				if (fee == nullptr) {
					lblSummary->Text = "That fee no longer exists";
					return;
				}
				double paid = fee->paidBy(globalStudentID);
				lblSummary->Text = String::Format("Fee: GHS {0:N2}        Paid: GHS {1:N2}        Balance: GHS {2:N2}        ({3}% paid)",
					fee->amount, paid, Math::Round(fee->amount - paid, 2), fee->percentPaid(paid));

				DataTable^ dt = AdminDb::Query(
					"SELECT cleared_for_registration, cleared_for_results FROM student_clearances "
					"WHERE student_id = @student AND session_id = @session",
					"@student", globalStudentID, "@session", fee->sessionID);
				bool forRegistration = false;
				bool forResults = false;
				if (dt->Rows->Count > 0) {
					forRegistration = Convert::ToBoolean(dt->Rows[0]["cleared_for_registration"]);
					forResults = Convert::ToBoolean(dt->Rows[0]["cleared_for_results"]);
				}
				lblClearance->Text = String::Format(
					"{0}:   cleared for registration: {1} (at GHS {2:N2} paid)      cleared for results: {3} (at GHS {4:N2} paid)",
					fee->sessionName, YesNo(forRegistration), fee->neededToRegister(), YesNo(forResults), fee->neededForResults());
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Payments of the picked student, or the latest payments of everyone when no student is picked
		void LoadPayments()
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT fp.id AS 'ID', CONCAT(st.index_number, ' - ', u.first_name, ' ', u.last_name) AS 'Student', "
					"s.session_name AS 'Session', f.level AS 'Level', FORMAT(fp.amount_paid, 2) AS 'Amount (GHS)', "
					"fp.payment_method AS 'Method', IFNULL(fp.payment_reference, '-') AS 'Reference', "
					"DATE_FORMAT(fp.payment_date, '%d/%m/%Y') AS 'Date' "
					"FROM fee_payments fp "
					"JOIN students st ON st.id = fp.student_id "
					"JOIN users u ON u.id = st.user_id "
					"JOIN fee_structures f ON f.id = fp.fee_structure_id "
					"JOIN academic_sessions s ON s.id = f.session_id "
					"WHERE @student = 0 OR fp.student_id = @student "
					"ORDER BY fp.payment_date DESC, fp.id DESC LIMIT 200",
					"@student", globalStudentID);
				dataGridView1->DataSource = dt;
				dataGridView1->Columns["ID"]->FillWeight = 30;
				dataGridView1->Columns["Student"]->FillWeight = 175;
				dataGridView1->Columns["Session"]->FillWeight = 95;
				dataGridView1->Columns["Level"]->FillWeight = 55;
				dataGridView1->Columns["Amount (GHS)"]->FillWeight = 95;
				dataGridView1->Columns["Method"]->FillWeight = 105;
				dataGridView1->Columns["Reference"]->FillWeight = 90;
				dataGridView1->Columns["Date"]->FillWeight = 90;
			}
			catch (Exception^ ex) {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Puts one payment into the boxes so it can be updated or deleted
		void LoadPayment(int paymentID)
		{
			try {
				DataTable^ dt = AdminDb::Query(
					"SELECT student_id, fee_structure_id, amount_paid, payment_method, IFNULL(payment_reference, '') AS reference "
					"FROM fee_payments WHERE id = @id",
					"@id", paymentID);
				if (dt->Rows->Count == 0) {
					MessageBox::Show("That payment no longer exists", "Fee Payments", MessageBoxButtons::OK, MessageBoxIcon::Warning);
					return;
				}
				DataRow^ row = dt->Rows[0];
				int studentID = Convert::ToInt32(row["student_id"]);
				int feeID = Convert::ToInt32(row["fee_structure_id"]);

				loading = true;
				AdminDb::SelectId(cmbStudent, studentID);
				if (AdminDb::SelectedId(cmbStudent) != studentID) {
					LoadStudents("");// Find had hidden this student, so list everyone again
					AdminDb::SelectId(cmbStudent, studentID);
				}
				if (studentID != globalStudentID) {
					PickStudent(studentID);
				}
				AdminDb::SelectId(cmbFee, feeID);
				loading = false;
				ShowSummary();

				globalPaymentID = paymentID;
				globalPaymentFeeID = feeID;
				txtAmount->Text = Convert::ToDouble(row["amount_paid"]).ToString("0.00");
				cmbMethod->SelectedItem = row["payment_method"]->ToString();
				txtReference->Text = row["reference"]->ToString();
			}
			catch (Exception^ ex) {
				loading = false;
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

		// Reads the Amount box. Shows a message and returns false if it isn't a number.
		bool ReadAmount(double% amount)
		{
			if (!Double::TryParse(txtAmount->Text->Trim()->Replace(",", ""), amount)) {
				MessageBox::Show("The amount must be a number, e.g. 1500.00", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				txtAmount->Focus();
				return false;
			}
			amount = Math::Round(amount, 2);
			return true;
		}

		// Checks the boxes every payment needs. Shows a message and returns false if one is missing.
		bool PaymentBoxesOk()
		{
			if (globalStudentID == 0) {
				MessageBox::Show("Please select the Student", "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				cmbStudent->Focus();
				return false;
			}
			if (cmbFee->Items->Count == 0) {
				MessageBox::Show("No fee is set for this student's programme yet. Add one in System Setup > Set Fees first.",
					"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return false;
			}
			if (AdminDb::IsNotPicked(cmbFee, "the Fee the payment is for") || AdminDb::IsMissing(txtAmount, "the Amount")
				|| AdminDb::IsNotPicked(cmbMethod, "the payment Method")) {
				return false;
			}
			return true;
		}

		void ClearPaymentBoxes()
		{
			globalPaymentID = 0;
			globalPaymentFeeID = 0;
			txtAmount->Text = "";
			cmbMethod->SelectedIndex = -1;
			txtReference->Text = "";
		}

		void ClearForm()
		{
			ClearPaymentBoxes();
			txtFind->Text = "";
			loading = true;
			cmbStudent->SelectedIndex = -1;
			loading = false;
			PickStudent(0);
		}

		// A rule broken in Admin (e.g. paying more than the balance) is shown as it is, anything else as a database error
		void ShowProblem(Exception^ ex)
		{
			if (dynamic_cast<ArgumentException^>(ex) != nullptr) {
				MessageBox::Show(ex->Message, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
			else {
				AdminDb::ShowError(ex, nullptr, nullptr);
			}
		}

	private: System::Void cmbStudent_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) {
			return;
		}
		ClearPaymentBoxes();
		PickStudent(AdminDb::SelectedId(cmbStudent));
		LoadPayments();
	}
	private: System::Void cmbFee_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		if (loading) {
			return;
		}
		ShowSummary();
	}
	private: System::Void btnSave_Click(System::Object^ sender, System::EventArgs^ e) {
		double amount = 0;
		if (!PaymentBoxesOk() || !ReadAmount(amount)) {
			return;
		}
		try {
			CurrentAdmin()->recordPayment(globalStudentID, AdminDb::SelectedId(cmbFee), amount,
				cmbMethod->SelectedItem->ToString(), txtReference->Text);
			MessageBox::Show("The payment is recorded successfully");
			ClearPaymentBoxes();
			ShowSummary();// shows the new balance and any clearance the payment earned
			LoadPayments();
		}
		catch (Exception^ ex) {
			ShowProblem(ex);
		}
	}
	private: System::Void btnUpdate_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPaymentID == 0) {
			MessageBox::Show("No Payment selected. Click one in the list first.", "Select Payment",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		double amount = 0;
		if (!PaymentBoxesOk() || !ReadAmount(amount)) {
			return;
		}
		if (AdminDb::SelectedId(cmbFee) != globalPaymentFeeID) {
			MessageBox::Show("A payment can't be moved to a different fee. Delete it and record it again against the right fee.",
				"Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		try {
			CurrentAdmin()->updatePayment(globalPaymentID, amount, cmbMethod->SelectedItem->ToString(), txtReference->Text);
			MessageBox::Show("Update is successful");
			ClearPaymentBoxes();
			ShowSummary();
			LoadPayments();
		}
		catch (Exception^ ex) {
			ShowProblem(ex);
		}
	}
	private: System::Void btnDelete_Click(System::Object^ sender, System::EventArgs^ e) {
		if (globalPaymentID == 0) {
			MessageBox::Show("No Payment selected. Click one in the list first.", "Select Payment",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
			return;
		}
		if (MessageBox::Show("Delete this payment of GHS " + txtAmount->Text->Trim() + "?\n\n"
			"If this payment is what cleared the student, their clearance stays until you change it in Student Clearance.",
			"Confirm Delete", MessageBoxButtons::YesNo, MessageBoxIcon::Question) != System::Windows::Forms::DialogResult::Yes) {
			return;
		}
		try {
			CurrentAdmin()->delPayment(globalPaymentID);
			MessageBox::Show("The payment is deleted successfully");
			ClearPaymentBoxes();
			ShowSummary();
			LoadPayments();
		}
		catch (Exception^ ex) {
			ShowProblem(ex);
		}
	}
	private: System::Void btnClear_Click(System::Object^ sender, System::EventArgs^ e) {
		LoadStudents("");
		ClearForm();
		LoadPayments();
	}
	private: System::Void btnFind_Click(System::Object^ sender, System::EventArgs^ e) {
		String^ find = txtFind->Text->Trim();
		LoadStudents(find);
		ClearPaymentBoxes();
		if (cmbStudent->Items->Count == 1) {
			cmbStudent->SelectedIndex = 0;// one match, pick it straight away (the change event loads it)
		}
		else {
			PickStudent(0);
			LoadPayments();
			if (cmbStudent->Items->Count == 0) {
				MessageBox::Show("No student matches " + find, "Find", MessageBoxButtons::OK, MessageBoxIcon::Information);
				LoadStudents("");
			}
			else {
				cmbStudent->Focus();
				cmbStudent->DroppedDown = true;// several matches, let the admin pick one
			}
		}
	}
	private: System::Void dataGridView1_CellClick(System::Object^ sender, System::Windows::Forms::DataGridViewCellEventArgs^ e) {
		if (e->RowIndex < 0) {
			return;// header row
		}
		LoadPayment(Convert::ToInt32(dataGridView1->Rows[e->RowIndex]->Cells["ID"]->Value));
	}
	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
