
#include "student.h"
#include "lecturer.h"
#include "user.h"
#include "mainLogin.h"
#include "lecturerpage.h"
#include "admin.h"
#include "StudentUser.h"
#include "AdminUser.h"
#include "FacultyUser.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]// Windows Forms needs this for file dialogs (e.g. Upload Photo)
int main(array<String^>^ args) {
    Application::EnableVisualStyles();    // NOTE: as in the PDF; normally written EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    while (true) {
        ICPFinal::mainLogin login;
        login.ShowDialog();
        User^ user = login.user;
        if (user->roleNum == 1) {
            Faculty^ f = gcnew Faculty();
            ICPFinal::lecturer lecturerlogin(f);
            lecturerlogin.ShowDialog();
        }
        else if (user->roleNum == 2) {
            Student^ s = gcnew Student();
            ICPFinal::student studentlogin(s);
            studentlogin.ShowDialog();
        }
        else if (user->roleNum == 3) {
            Admin^ a = gcnew Admin();
            ICPFinal::admin adminlogin(a);
            adminlogin.ShowDialog();
        }
        else {
            break;
        }
    }
    return 0;
}