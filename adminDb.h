#pragma once
// adminDb.h
// Shared database code for the admin forms, so each form doesn't repeat the
// connection string and the open / run / close steps.
#include "user.h"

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

		// ---------- Profile pictures ----------
		// users.profile_picture holds a path relative to the program's folder (where the .exe is),
		// e.g. uploads/avatars/default.png. User::PicturePath turns it into the full path.
		literal String^ DefaultPicture = "uploads/avatars/default.png";

		// Shows a saved picture path in a picture box. A missing file just leaves the box empty.
		static void ShowPicture(PictureBox^ box, String^ path)
		{
			box->ImageLocation = User::PicturePath(path);
		}

		// Lets the admin choose a picture file. Returns nullptr if they cancel.
		static String^ BrowsePicture()
		{
			OpenFileDialog^ dlg = gcnew OpenFileDialog();
			dlg->Title = "Choose a profile picture";
			dlg->Filter = "Image files (*.png;*.jpg;*.jpeg;*.bmp;*.gif)|*.png;*.jpg;*.jpeg;*.bmp;*.gif";
			if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
				return dlg->FileName;
			}
			return nullptr;
		}

		// Copies the chosen picture into uploads/avatars next to the program, under a new
		// name so two people never overwrite each other, and returns the path to save.
		static String^ SavePicture(String^ sourceFile)
		{
			String^ folder = IO::Path::Combine(Application::StartupPath, "uploads", "avatars");
			IO::Directory::CreateDirectory(folder);// does nothing if it is already there
			String^ fileName = "avatar_" + Guid::NewGuid().ToString("N") + IO::Path::GetExtension(sourceFile)->ToLower();
			IO::File::Copy(sourceFile, IO::Path::Combine(folder, fileName));
			return "uploads/avatars/" + fileName;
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

		// Call straight after InitializeComponent. It does two things:
		// 1. Makes the page big enough for all its controls again. Windows cuts a form down to the
		//    screen size before WinForms shrinks it for a high-DPI screen, so on a 200% laptop a
		//    page designed wider or taller than the screen lost its right or bottom edge.
		// 2. Lets the page be maximized without everything staying in the top-left corner.
		//    When the form loads, its biggest table (and the panel it sits in) is set to grow
		//    downwards, controls above it stay at the top, controls below it stay at the bottom,
		//    and the whole page stays centred left to right.
		static void FitToScreen(Form^ form)
		{
			int margin = Int32::MaxValue;// the gap on the left, used for the right and bottom too
			int right = 0;
			int bottom = 0;
			for each (Control^ c in form->Controls) {
				if (c->Dock == DockStyle::None) {
					margin = Math::Min(margin, c->Left);
					right = Math::Max(right, c->Right);
					bottom = Math::Max(bottom, c->Bottom);
				}
			}
			if (margin != Int32::MaxValue) {
				Drawing::Rectangle screen = Screen::FromPoint(Control::MousePosition)->WorkingArea;
				int frameW = form->Width - form->ClientSize.Width;// title bar and borders
				int frameH = form->Height - form->ClientSize.Height;
				int width = Math::Min(Math::Max(form->ClientSize.Width, right + margin), screen.Width - frameW);
				int height = Math::Min(Math::Max(form->ClientSize.Height, bottom + margin), screen.Height - frameH);
				form->ClientSize = Drawing::Size(width, height);
			}
			form->Load += gcnew EventHandler(&AdminDb::AnchorControls);
		}

	private:
		// Runs on Load, after the constructor has finished hiding or moving controls
		static void AnchorControls(Object^ sender, EventArgs^ e)
		{
			Form^ form = safe_cast<Form^>(sender);
			Control^ holder = BiggestGrid(form);// ends up as the form's own control that the table sits in
			while (holder != nullptr && holder->Parent != form) {
				holder->Anchor = AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
				holder = holder->Parent;
			}
			for each (Control^ c in form->Controls) {
				if (c->Dock != DockStyle::None) {
					continue;// docked controls already resize with the form
				}
				if (c == holder) {
					c->Anchor = AnchorStyles::Top | AnchorStyles::Bottom;
				}
				else if (holder != nullptr && c->Top >= holder->Bottom) {
					c->Anchor = AnchorStyles::Bottom;
				}
				else {
					c->Anchor = AnchorStyles::Top;// no Left or Right, so it keeps its place in the middle
				}
			}
		}

		static DataGridView^ BiggestGrid(Control^ parent)
		{
			DataGridView^ best = nullptr;
			for each (Control^ c in parent->Controls) {
				DataGridView^ found = dynamic_cast<DataGridView^>(c);
				if (found == nullptr) {
					found = BiggestGrid(c);
				}
				if (found != nullptr && (best == nullptr || found->Width * found->Height > best->Width * best->Height)) {
					best = found;
				}
			}
			return best;
		}
	};
}
