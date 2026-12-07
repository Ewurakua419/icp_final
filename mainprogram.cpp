
#include "student.h"
#include "lecturer.h"
#include "user.h"
#include "mainLogin.h"
#include "lecturerpage.h"

using namespace System;
using namespace System::Windows::Forms;

int main(array<String^>^ args) {
    Application::EnableVisualStyles();    // NOTE: as in the PDF; normally written EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);
    while (true) {
        ICPFinal::mainLogin login;
        login.ShowDialog();
        User^ user = login.user;
        if (user->roleNum == 1) {
            ICPFinal::lecturer lecturerlogin(user);
            lecturerlogin.ShowDialog();
        }
        else if (user->roleNum == 2) {
            ICPFinal::student studentlogin(user);
            studentlogin.ShowDialog();
        }
        else {
            break;
        }
    }
    return 0;
}