#pragma once
// database.h
// Shared database access for the model classes and the forms, so nothing else
// repeats the connection string or the open / run / close steps.
// It has no screens or message boxes in it: the forms decide how to show errors.

namespace ICPFinal {

	using namespace System;
	using namespace System::Data;
	using namespace MySql::Data::MySqlClient;

	public ref class Database abstract sealed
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

		// Runs one INSERT and returns the id the new row was given
		static int Insert(String^ sql, ... array<Object^>^ args)
		{
			MySqlConnection^ conn = gcnew MySqlConnection(ConnectionStr);
			try {
				conn->Open();
				return (int)ExecuteIn(conn, nullptr, sql, args);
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

		// ---------- Small conversions ----------

		// Empty text is saved as NULL
		static Object^ NullIfEmpty(String^ text)
		{
			if (text == nullptr || text->Trim()->Length == 0) {
				return nullptr;
			}
			return text->Trim();
		}

		// An id of 0 (nothing picked) is saved as NULL
		static Object^ NullIfZero(int id)
		{
			if (id == 0) {
				return nullptr;
			}
			return id;
		}

		// Reads a number from a database value. NULL becomes 0.
		static int ToInt(Object^ value)
		{
			if (value == nullptr || value == DBNull::Value) {
				return 0;
			}
			return Convert::ToInt32(value);
		}

		static double ToDouble(Object^ value)
		{
			if (value == nullptr || value == DBNull::Value) {
				return 0;
			}
			return Convert::ToDouble(value);
		}

		static bool ToBool(Object^ value)
		{
			return ToInt(value) != 0;
		}

		// NULL becomes ""
		static String^ ToText(Object^ value)
		{
			if (value == nullptr || value == DBNull::Value) {
				return "";
			}
			return value->ToString();
		}
	};
}
