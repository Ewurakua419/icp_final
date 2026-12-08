#pragma once
// formHelper.h
// Small screen helpers shared by the forms: dropdowns, input checks,
// error messages and the profile picture box.
#include "database.h"
#include "models/Person.h"

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace System::Windows::Forms;
	using namespace MySql::Data::MySqlClient;

	public ref class FormHelper abstract sealed
	{
	public:
		// Fills a dropdown. The query's first column is the id, the second is the text shown.
		// noneText adds a first row with id 0, e.g. "(None)". Pass nullptr to leave it out.
		static void FillCombo(ComboBox^ cmb, String^ noneText, String^ sql, ... array<Object^>^ args)
		{
			DataTable^ dt = Database::QueryArgs(sql, args);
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

		// Shows the message a model's Validate() returned. Returns true when there was one.
		static bool HasError(String^ error)
		{
			if (error != nullptr) {
				MessageBox::Show(error, "Data Entry Error", MessageBoxButtons::OK, MessageBoxIcon::Warning);
				return true;
			}
			return false;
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

		// ---------- Profile pictures ----------

		// Shows a saved picture path in a picture box. A missing file just leaves the box empty.
		static void ShowPicture(PictureBox^ box, String^ path)
		{
			box->ImageLocation = Person::PicturePath(path);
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
	};
}
