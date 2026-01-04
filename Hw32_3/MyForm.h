#pragma once
#include <iostream>
#include "SQL/sqlite3.h"
#include <msclr/marshal_cppstd.h>
#include <vector>
#include "PizzaClass.h"


namespace Hw323 {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace msclr::interop;

	sqlite3* db;
	std::vector<std::string> toppings;

	int callback(void* info, int size, char** arg, char** col_name) {
		for (int i = 0; i < size; i++) {
			std::cout << "[" << col_name[i] << "]";
			if (arg[i] != nullptr) {
				std::cout << arg[i];
			}
			else {
				std::cout << "NULL";
			}
			std::cout << "\n";
		}
		std::cout << "\n";
		return 0;
	}

	/// <summary>
	/// Summary for MyForm
	/// </summary>
	public ref class MyForm : public System::Windows::Forms::Form
	{
	public:
		MyForm(void)
		{
			InitializeComponent();
			//
			//TODO: Add the constructor code here
			//
		}

	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~MyForm()
		{
			if (components)
			{
				delete components;
			}
		}
	private: System::Windows::Forms::TextBox^ Topping;
	private: System::Windows::Forms::Button^ Add;
	protected:

	protected:

	private: System::Windows::Forms::Button^ Order;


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
			this->Topping = (gcnew System::Windows::Forms::TextBox());
			this->Add = (gcnew System::Windows::Forms::Button());
			this->Order = (gcnew System::Windows::Forms::Button());
			this->SuspendLayout();
			// 
			// Topping
			// 
			this->Topping->Location = System::Drawing::Point(221, 58);
			this->Topping->Name = L"Topping";
			this->Topping->Size = System::Drawing::Size(132, 22);
			this->Topping->TabIndex = 0;
			this->Topping->Text = L"Write ingr here";
			// 
			// Add
			// 
			this->Add->Location = System::Drawing::Point(68, 182);
			this->Add->Name = L"Add";
			this->Add->Size = System::Drawing::Size(149, 23);
			this->Add->TabIndex = 1;
			this->Add->Text = L"Add ingridient";
			this->Add->UseVisualStyleBackColor = true;
			this->Add->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// Order
			// 
			this->Order->Location = System::Drawing::Point(386, 182);
			this->Order->Name = L"Order";
			this->Order->Size = System::Drawing::Size(111, 23);
			this->Order->TabIndex = 2;
			this->Order->Text = L"Order pizza";
			this->Order->UseVisualStyleBackColor = true;
			this->Order->Click += gcnew System::EventHandler(this, &MyForm::Order_Click);
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(8, 16);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(580, 378);
			this->Controls->Add(this->Order);
			this->Controls->Add(this->Add);
			this->Controls->Add(this->Topping);
			this->Name = L"MyForm";
			this->Text = L"MyForm";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion
		
	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		toppings.push_back(marshal_as<std::string>(Topping->Text));
		for (std::string topping : toppings) {
			std::cout<< topping + " ";
		}
		std::cout << std::endl;
		Topping->Clear();
	}
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
		if (sqlite3_open("test.db", &db) == SQLITE_OK) {
			std::cout << "OK\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		std::string reqest = "CREATE TABLE IF NOT EXISTS PIZZAS("
			"ID INTEGER PRIMARY KEY AUTOINCREMENT NOT NULL,"
			"TOPPINGS NVARCHAR(100) NOT NULL"
			")";
		if (sqlite3_exec(db, reqest.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
			std::cout << "TABLE CREATED\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
	}
	private: System::Void Order_Click(System::Object^ sender, System::EventArgs^ e) {
		if (db == nullptr) {
			std::cout << "Database is not initialized!\n";
			return;
		}
		Pizza* p = new Pizza(db, toppings);
		std::string toppingsst = "";
		for (std::string topping : toppings) {
			toppingsst += topping + " ";
		}
		std::string reqest1 = "INSERT INTO PIZZAS (TOPPINGS) VALUES ('" + toppingsst + "')";
		if (sqlite3_exec(db, reqest1.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK) {
			std::cout << "PIZZA ORDERED\n";
		}
		else
		{
			std::cout << "ERROR\n";
		}
		toppings.clear();
		if (sqlite3_open("test.db", &db) == SQLITE_OK) {
			std::string reqest = "SELECT * FROM PIZZAS";
			char* msg = nullptr;
			if (sqlite3_exec(db, reqest.c_str(), callback, nullptr, &msg) == SQLITE_OK) {
				std::cout << "OK\n";
			}
			else {
				std::cout << "ERROR:\n" + (std::string)msg + "\n";
			}
		}
	}
};
}
