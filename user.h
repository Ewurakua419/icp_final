#pragma once
using namespace System;
public ref class User {
public:
    int id;
    String^ fName;
    String^ lName;
    String^ email;
    String^ password;
    int roleNum;
    static String^ PicturePath(String^ path) {
        if (String::IsNullOrEmpty(path)) {
            return "";
        }
        if (!System::IO::Path::IsPathRooted(path)) {
            path = System::IO::Path::Combine(System::Windows::Forms::Application::StartupPath, path);
        }
        if (System::IO::File::Exists(path)) {
            return path;
        }
        return "";// no file, the picture box just stays empty
    }
    User() {
        id = 0;
        roleNum = 0;
    }
};