
#include "student.h"
#include "lecturer.h"
#include "user.h"
#include "mainLogin.h"
#include "lecturerpage.h"
#include "admin.h"

using namespace System;
using namespace System::Windows::Forms;

int main(array<String^>^ args) {
    Application::EnableVisualStyles();    // NOTE: as in the PDF; normally written EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    ICPFinal::mainLogin login;
    login.ShowDialog();
    //Application::Run(% frmlogin);
    User^ user = login.user;
    
    if (user->roleNum != 0) {
		if (user->roleNum == 1) {
			ICPFinal::lecturer lecturerlogin(user);
			Application::Run(% lecturerlogin);
		}
		else if (user->roleNum == 2) {
			ICPFinal::student studentlogin(user);
			Application::Run(% studentlogin);
		}
        else if (user->roleNum == 3) {
            ICPFinal::admin adminlogin(user);
            Application::Run(% adminlogin);
        }
    
    }
    else {
        MessageBox::Show("Authentication Canceled", "", MessageBoxButtons::OK);
    }
}