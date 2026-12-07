# ICP Final: Academic Management System
## Group 3
## Members
- Ewurakua Amoah 74492028
- Gabriel Akurang 35882028
- Haris Issah Tiyumtaba 41942028

## What you need
- **Visual Studio Community 2026** (the project uses the v145 toolset), with:
  - the **Desktop development with C++** workload
  - **C++/CLI support** (Individual components)
  - **.NET Framework 4.7.2 targeting pack** (Individual components)
- **XAMPP**, or another MySQL/MariaDB server on `localhost:3306` with user `root` and no password
- **MySQL Connector/NET** (`MySql.Data.dll`)
 

# Setup

## 1. Set up the database
1. Start **Apache** and **MySQL** in XAMPP, then open http://localhost/phpmyadmin
2. Import `academicmanagement (2).sql`. This creates the database. **Re-importing it erases existing tables.**
3. Import `admin_pages.sql`.
4. Run the SQL under *Create the admin accounts* below.
 
## 2. Open and run the project
1. Clone or download the repository and open `ICP Final.slnx`.
2. In Solution Explorer, expand **References**. If `MySql.Data` has a warning, remove it, then right-click the project, choose **Add > Reference > Browse** and select your `MySql.Data.dll`. The saved path points to a Downloads folder that may not exist on your computer.
3. Select **Debug** and **x64** in the toolbar.
4. Choose **Build > Build Solution**, then press **F5**.
5. Choose a role, click the login button, then enter the email and password.
 

# Sample admin accounts

Demo data for a **local** copy of the `academicmanagement` database. 

## Logins

### Admin accounts
| # | Name | Username (email) | Password | Staff ID | Office |
|---|---|---|---|---|---|
| 1 | Adwoa Sarpong | adwoa.sarpong.admin@example.edu | `Admin@Demo01` | ADM001 | System Admin |
| 2 | Nana Frimpong | nana.frimpong.admin@example.edu | `Admin@Demo02` | ADM002 | Academic Registrar |
| 3 | Esi Quaye | esi.quaye.admin@example.edu | `Admin@Demo03` | ADM003 | Exams Officer |

### Lecturers
| Name | Username (email) | Password |
|---|---|---|
| Ama Mensah | ama.mensah@example.edu | `lecturer123` |
| Kwame Boateng | kwame.boateng@example.edu | `lecturer123` |
| Efua Owusu | efua.owusu@example.edu | `lecturer123` |
| Yaw Asante | yaw.asante@example.edu | `lecturer123` |
| Akosua Darko | akosua.darko@example.edu | `lecturer123` |
 
### Students
| Name | Username (email) | Password |
|---|---|---|
| Kofi Adjei | kofi.adjei@example.edu | `student123` |
| Abena Ofori | abena.ofori@example.edu | `student123` |
| Kojo Appiah | kojo.appiah@example.edu | `student123` |
| Adwoa Antwi | adwoa.antwi@example.edu | `student123` |
| Kwesi Amoako | kwesi.amoako@example.edu | `student123` |


The code consists of three views, the student, admin and lecturer views. 

### Admin view
The admin view is the most extensive

- it allows the user to manage the system
    - Add and delete students
    -  Add and delete courses
    - Add and delete staff members
    - Assign staff to courses
    - Create academic semesters
    - Publish grades
    - Generate reports. 
 
### Lecturer view
The lecturer view allows the user to manage their courses and student grades.

- Add, edit and delete grades for students in their courses
- View their department
- View their courses and the students in those courses\

### Student view
the student view allows the user to view their grades and courses.
- View their courses and grades
- Reguster courses for the semester
- Generate Transcripts
- View their Lecturers