#include <iostream>
#include "MyForm.h"
#include"SQL/sqlite3.h"
#include <fstream>
#include<vector>

using namespace Hw323;
using namespace System;
using namespace System::Windows::Forms;


//void f(std::vector<std::string> v) {
//    std::vector<std::string> v1 = v;
//    for (std::string e : v1) {
//		std::cout << e << std::endl;
//    }
//	v1.clear();
//}


[STAThreadAttribute]
int main(array<System::String^>^ args)
{
	Application::EnableVisualStyles;
	Application::SetCompatibleTextRenderingDefault;
	Application::Run(gcnew MyForm());
	sqlite3_close(db);
	return 0;
}
