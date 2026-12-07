#pragma once
// adminDb.h
// Shared database code for the admin forms, so each form doesn't repeat the
// connection string and the open / run / close steps.

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace System::Windows::Forms;
	using namespace MySql::Data::MySqlClient;

	public ref class AdminDb abstract sealed
	{
	public:
		literal String^ ConnectionStr = "datasource=localhost; port=3306; username=root; password=; database=academicmanagement; CharSet=utf8mb4;";

		// Builds a command. args come in pairs: "@name", value, "@name2", value2, ...
		// A nullptr value is saved as NULL.
		static MySqlCommand^ MakeCommand(MySqlConnection^ conn, MySqlTransaction^ trans, String^ sql, array<Object^>^ args)
		{
			MySqlCommand^ cmd = gcnew MySqlCommand(sql, conn);
			if (trans != nullptr) {
				cmd->Transaction = trans;
			}
			if (args != nullptr) {
				for (int i = 0; i + 1 < args->Length; i += 2) {
					Object^ value = args[i + 1];
					if (value == nullptr) {
						value = DBNull::Value;
					}
					cmd->Parameters->AddWithValue(args[i]->ToString(), value);
				}
			}
			return cmd;
		}

		// Runs a SELECT and returns the rows
		static DataTable^ Query(String^ sql, ... array<Object^>^ args)
		{
			return QueryArgs(sql, args);
		}

		static DataTable^ QueryArgs(String^ sql, array<Object^>^ args)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				DataTable^ dt = gcnew DataTable();
				MySqlDataAdapter^ da = gcnew MySqlDataAdapter(MakeCommand(conn, nullptr, sql, args));
				da->Fill(dt);
				return dt;
			}
			finally {
				conn->Close();
			}
		}

		// Runs a SELECT that returns a single value, e.g. COUNT(*)
		static Object^ Scalar(String^ sql, ... array<Object^>^ args)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				return MakeCommand(conn, nullptr, sql, args)->ExecuteScalar();
			}
			finally {
				conn->Close();
			}
		}

		// Runs an INSERT, UPDATE or DELETE and returns how many rows changed
		static int Execute(String^ sql, ... array<Object^>^ args)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				return MakeCommand(conn, nullptr, sql, args)->ExecuteNonQuery();
			}
			finally {
				conn->Close();
			}
		}

		// Same as Execute but inside a transaction, for saves that touch several tables.
		// Returns the new id after an INSERT.
		static long long ExecuteIn(MySqlConnection^ conn, MySqlTransaction^ trans, String^ sql, ... array<Object^>^ args)
		{
			MySqlCommand^ cmd = MakeCommand(conn, trans, sql, args);
			cmd->ExecuteNonQuery();
			return cmd->LastInsertedId;
		}

		// Undoes a transaction after an error. Safe to call if it was already committed.
		static void Rollback(MySqlTransaction^ trans)
		{
			if (trans == nullptr) {
				return;
			}
			try {
				trans->Rollback();
			}
			catch (Exception^) {
				// already committed or the connection dropped, nothing to undo
			}
		}

		// Fills a dropdown. The query's first column is the id, the second is the text shown.
		// noneText adds a first row with id 0, e.g. "(None)". Pass nullptr to leave it out.
		static void FillCombo(ComboBox^ cmb, String^ noneText, String^ sql, ... array<Object^>^ args)
		{
			DataTable^ dt = QueryArgs(sql, args);
			if (noneText != nullptr) {
				int noneId = 0;
				DataRow^ row = dt->NewRow();
				row[0] = noneId;
				row[1] = noneText;
				dt->Rows->InsertAt(row, 0);
			}
			cmb->DataSource = nullptr;
			cmb->DisplayMember = dt->Columns[1]->ColumnName;
			cmb->ValueMember = dt->Columns[0]->ColumnName;
			cmb->DataSource = dt;
			cmb->SelectedIndex = -1;
		}

		// The id of the picked dropdown row, 0 if nothing is picked
		static int SelectedId(ComboBox^ cmb)
		{
			if (cmb->SelectedIndex < 0 || cmb->SelectedValue == nullptr) {
				return 0;
			}
			return Convert::ToInt32(cmb->SelectedValue);
		}

		// Picks the dropdown row with this id, or clears the dropdown if it isn't there
		static void SelectId(ComboBox^ cmb, int id)
		{
			cmb->SelectedValue = id;
			if (cmb->SelectedValue == nullptr || Convert::ToInt32(cmb->SelectedValue) != id) {
				cmb->SelectedIndex = -1;
			}
		}

		// The active session's id, 0 if no session is active
		static int ActiveSessionId()
		{
			Object^ value = Scalar("SELECT id FROM academic_sessions WHERE is_active = 1 ORDER BY id DESC LIMIT 1");
			if (value == nullptr || value == DBNull::Value) {
				return 0;
			}
			return Convert::ToInt32(value);
		}

		// Shows a warning and puts the cursor in the box when it is empty
		static bool IsMissing(Control^ box, String^ name)
		{
			if (box->Text->Trim()->Length == 0) {
				MessageBox::Show("Please enter " + name, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				box->Focus();
				return true;
			}
			return false;
		}

		// Shows a warning when nothing is picked in a dropdown
		static bool IsNotPicked(ComboBox^ cmb, String^ name)
		{
			if (cmb->SelectedIndex < 0) {
				MessageBox::Show("Please select " + name, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				cmb->Focus();
				return true;
			}
			return false;
		}

		// Very small email check: something@something.something with no spaces
		static bool IsValidEmail(String^ email)
		{
			int at = email->IndexOf('@');
			return at > 0 && email->LastIndexOf('.') > at + 1 && !email->EndsWith(".") && email->IndexOf(' ') < 0;
		}

		// Empty text is saved as NULL
		static Object^ NullIfEmpty(String^ text)
		{
			text = text->Trim();
			if (text->Length == 0) {
				return nullptr;
			}
			return text;
		}

		// An id of 0 (nothing picked) is saved as NULL
		static Object^ NullIfZero(int id)
		{
			if (id == 0) {
				return nullptr;
			}
			return id;
		}

		// Plain messages for the MySQL errors users will actually hit
		// 1062 = duplicate value in a unique column, 1451 = other rows still point at this one
		static void ShowError(Exception^ ex, String^ duplicateText, String^ inUseText)
		{
			MySqlException^ sqlEx = dynamic_cast<MySqlException^>(ex);
			if (sqlEx != nullptr && sqlEx->Number == 1062 && duplicateText != nullptr) {
				MessageBox::Show(duplicateText, "Already Exists", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
			else if (sqlEx != nullptr && sqlEx->Number == 1451 && inUseText != nullptr) {
				MessageBox::Show(inUseText, "Record In Use", MessageBoxButtons::OK, MessageBoxIcon::Warning);
			}
			else {
				MessageBox::Show("Database Error: " + ex->Message, "Database Error", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	};
}
