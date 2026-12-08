#pragma once
#include "user.h"
#include "adminDb.h"
#include "Fee.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;

	/// <summary>
	/// Student > Fees > View Fees
	/// Read only: the student's fee for the active session, what they have paid, the balance,
	/// whether they are cleared, and every payment the admin has recorded for them.
	/// </summary>
	public ref class frmStudentFees : public System::Windows::Forms::Form
	{
	public:
		User^ user = gcnew User();
		frmStudentFees(void)
		{
			InitializeComponent();
		}
		// Student::viewFees passes in the signed in student
		frmStudentFees(User^ u)
		{
			InitializeComponent();
			user = u;
			LoadFees();
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~frmStudentFees()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::Label^ label1;
	private: System::Windows::Forms::Label^ lblFeeFor;
	private: System::Windows::Forms::Label^ lblAmount;
	private: System::Windows::Forms::Label^ lblPaid;
	private: System::Windows::Forms::Label^ lblBalance;
	private: System::Windows::Forms::Label^ lblRegistration;
	private: System::Windows::Forms::Label^ lblResults;
	private: System::Windows::Forms::Label^ label2;
	private: System::Windows::Forms::DataGridView^ dataGridView1;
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
			this->label1 = (gcnew System::Windows::Forms::Label());
			this->lblFeeFor = (gcnew System::Windows::Forms::Label());
			this->lblAmount = (gcnew System::Windows::Forms::Label());
			this->lblPaid = (gcnew System::Windows::Forms::Label());
			this->lblBalance = (gcnew System::Windows::Forms::Label());
			this->lblRegistration = (gcnew System::Windows::Forms::Label());
			this->lblResults = (gcnew System::Windows::Forms::Label());
			this->label2 = (gcnew System::Windows::Forms::Label());
			this->dataGridView1 = (gcnew System::Windows::Forms::DataGridView());
			this->btnCancel = (gcnew System::Windows::Forms::Button());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->BeginInit();
			this->SuspendLayout();
			//
			// label1
			//
			this->label1->AutoSize = true;
			this->label1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 18, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label1->Location = System::Drawing::Point(430, 40);
			this->label1->Name = L"label1";
			this->label1->Size = System::Drawing::Size(220, 55);
			this->label1->TabIndex = 0;
			this->label1->Text = L"My Fees";
			//
			// lblFeeFor
			//
			this->lblFeeFor->AutoSize = true;
			this->lblFeeFor->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblFeeFor->Location = System::Drawing::Point(40, 130);
			this->lblFeeFor->Name = L"lblFeeFor";
			this->lblFeeFor->Size = System::Drawing::Size(200, 31);
			this->lblFeeFor->TabIndex = 1;
			this->lblFeeFor->Text = L"Fee for";
			//
			// lblAmount
			//
			this->lblAmount->AutoSize = true;
			this->lblAmount->Location = System::Drawing::Point(40, 185);
			this->lblAmount->Name = L"lblAmount";
			this->lblAmount->Size = System::Drawing::Size(100, 25);
			this->lblAmount->TabIndex = 2;
			this->lblAmount->Text = L"Fee: -";
			//
			// lblPaid
			//
			this->lblPaid->AutoSize = true;
			this->lblPaid->Location = System::Drawing::Point(40, 225);
			this->lblPaid->Name = L"lblPaid";
			this->lblPaid->Size = System::Drawing::Size(100, 25);
			this->lblPaid->TabIndex = 3;
			this->lblPaid->Text = L"Paid: -";
			//
			// lblBalance
			//
			this->lblBalance->AutoSize = true;
			this->lblBalance->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 14, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->lblBalance->Location = System::Drawing::Point(40, 265);
			this->lblBalance->Name = L"lblBalance";
			this->lblBalance->Size = System::Drawing::Size(200, 44);
			this->lblBalance->TabIndex = 4;
			this->lblBalance->Text = L"Balance: -";
			//
			// lblRegistration
			//
			this->lblRegistration->AutoSize = true;
			this->lblRegistration->Location = System::Drawing::Point(40, 335);
			this->lblRegistration->Name = L"lblRegistration";
			this->lblRegistration->Size = System::Drawing::Size(100, 25);
			this->lblRegistration->TabIndex = 5;
			//
			// lblResults
			//
			this->lblResults->AutoSize = true;
			this->lblResults->Location = System::Drawing::Point(40, 375);
			this->lblResults->Name = L"lblResults";
			this->lblResults->Size = System::Drawing::Size(100, 25);
			this->lblResults->TabIndex = 6;
			//
			// label2
			//
			this->label2->AutoSize = true;
			this->label2->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold, System::Drawing::GraphicsUnit::Point,
				static_cast<System::Byte>(0)));
			this->label2->Location = System::Drawing::Point(40, 430);
			this->label2->Name = L"label2";
			this->label2->Size = System::Drawing::Size(220, 31);
			this->label2->TabIndex = 7;
			this->label2->Text = L"Payment History";
			//
			// dataGridView1
			//
			this->dataGridView1->AllowUserToAddRows = false;
			this->dataGridView1->AllowUserToDeleteRows = false;
			this->dataGridView1->AutoSizeColumnsMode = System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
			this->dataGridView1->BackgroundColor = System::Drawing::Color::White;
			this->dataGridView1->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
			this->dataGridView1->Location = System::Drawing::Point(40, 475);
			this->dataGridView1->Name = L"dataGridView1";
			this->dataGridView1->ReadOnly = true;
			this->dataGridView1->RowHeadersVisible = false;
			this->dataGridView1->RowHeadersWidth = 82;
			this->dataGridView1->RowTemplate->Height = 33;
			this->dataGridView1->Size = System::Drawing::Size(1000, 250);
			this->dataGridView1->TabIndex = 8;
			//
			// btnCancel
			//
			this->btnCancel->Location = System::Drawing::Point(865, 750);
			this->btnCancel->Name = L"btnCancel";
			this->btnCancel->Size = System::Drawing::Size(175, 60);
			this->btnCancel->TabIndex = 9;
			this->btnCancel->Text = L"Close";
			this->btnCancel->UseVisualStyleBackColor = true;
			this->btnCancel->Click += gcnew System::EventHandler(this, &frmStudentFees::btnCancel_Click);
			//
			// frmStudentFees
			//
			this->AutoScaleDimensions = System::Drawing::SizeF(12, 25);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->CancelButton = this->btnCancel;
			this->ClientSize = System::Drawing::Size(1080, 840);
			this->Controls->Add(this->btnCancel);
			this->Controls->Add(this->dataGridView1);
			this->Controls->Add(this->label2);
			this->Controls->Add(this->lblResults);
			this->Controls->Add(this->lblRegistration);
			this->Controls->Add(this->lblBalance);
			this->Controls->Add(this->lblPaid);
			this->Controls->Add(this->lblAmount);
			this->Controls->Add(this->lblFeeFor);
			this->Controls->Add(this->label1);
			this->Name = L"frmStudentFees";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = L"My Fees";
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->dataGridView1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

		// Loads the fee for the active session and the student's payment history
		void LoadFees() {
			try {
				// user->id is users.id, the fee tables use students.id
				Object^ found = AdminDb::Scalar("SELECT id FROM students WHERE user_id = @user", "@user", user->id);
				if (found == nullptr) {
					lblFeeFor->Text = "No student record was found for this account";
					return;
				}
				int studentID = Convert::ToInt32(found);
				ShowCurrentFee(studentID);
				LoadPayments(studentID);
			}
			catch (Exception^ ex) {
				MessageBox::Show("Loading Fees Failed " + ex->Message);
			}
		}

		void ShowCurrentFee(int studentID) {
			int sessionID = AdminDb::ActiveSessionId();
			Fee^ fee = Fee::forStudent(studentID, sessionID);
			if (fee == nullptr) {
				lblFeeFor->Text = "No fee has been set for your programme and level this session yet";
				return;
			}
			double paid = fee->paidBy(studentID);
			lblFeeFor->Text = fee->describe();
			lblAmount->Text = String::Format("Fee: GHS {0:N2}", fee->amount);
			lblPaid->Text = String::Format("Paid: GHS {0:N2}  ({1}% of the fee)", paid, fee->percentPaid(paid));
			lblBalance->Text = String::Format("Balance: GHS {0:N2}", Math::Round(fee->amount - paid, 2));

			// No clearance row means the student hasn't been cleared yet
			DataTable^ dt = AdminDb::Query(
				"SELECT cleared_for_registration, cleared_for_results FROM student_clearances "
				"WHERE student_id = @student AND session_id = @session",
				"@student", studentID, "@session", fee->sessionID);
			bool forRegistration = false;
			bool forResults = false;
			if (dt->Rows->Count > 0) {
				forRegistration = Convert::ToBoolean(dt->Rows[0]["cleared_for_registration"]);
				forResults = Convert::ToBoolean(dt->Rows[0]["cleared_for_results"]);
			}
			lblRegistration->Text = ClearanceText("Course registration", forRegistration, fee->neededToRegister(), fee->minRegistrationPct, paid);
			lblResults->Text = ClearanceText("Results", forResults, fee->neededForResults(), fee->minResultsPct, paid);
		}

		// e.g. "Course registration: pay at least GHS 3,000.00 (60% of the fee) to be cleared"
		String^ ClearanceText(String^ what, bool cleared, double needed, double percent, double paid) {
			if (cleared) {
				return what + ": cleared";
			}
			if (paid + 0.001 >= needed) {
				return what + ": not cleared yet, please contact the administration office";
			}
			return String::Format("{0}: pay at least GHS {1:N2} ({2}% of the fee) to be cleared", what, needed, percent);
		}

		void LoadPayments(int studentID) {
			DataTable^ dt = AdminDb::Query(
				"SELECT s.session_name AS 'Session', f.level AS 'Level', FORMAT(fp.amount_paid, 2) AS 'Amount (GHS)', "
				"fp.payment_method AS 'Method', IFNULL(fp.payment_reference, '-') AS 'Reference', "
				"fp.payment_status AS 'Status', DATE_FORMAT(fp.payment_date, '%d/%m/%Y') AS 'Date' "
				"FROM fee_payments fp "
				"JOIN fee_structures f ON f.id = fp.fee_structure_id "
				"JOIN academic_sessions s ON s.id = f.session_id "
				"WHERE fp.student_id = @student "
				"ORDER BY fp.payment_date DESC, fp.id DESC",
				"@student", studentID);
			dataGridView1->DataSource = dt;
			dataGridView1->Columns["Method"]->FillWeight = 130;
		}

	private: System::Void btnCancel_Click(System::Object^ sender, System::EventArgs^ e) {
		this->Close();
	}
	};
}
