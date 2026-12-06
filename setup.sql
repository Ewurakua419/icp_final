CREATE DATABASE IF NOT EXISTS `AcademicManagement` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE `AcademicManagement`;



DROP TABLE IF EXISTS `department`;
CREATE TABLE `department` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `department_name` VARCHAR(200) NOT NULL,
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_department_name` (`department_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `academic_sessions`;
CREATE TABLE `academic_sessions` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `session_name` VARCHAR(20) NOT NULL COMMENT 'e.g., 2025/2026',
  `current_semester` ENUM('1', '2') NOT NULL DEFAULT '1',
  `is_active` TINYINT(1) NOT NULL DEFAULT 0,
  `registration_open` TINYINT(1) NOT NULL DEFAULT 0,
  `grade_entry_open` TINYINT(1) NOT NULL DEFAULT 0,
  `start_date` DATE DEFAULT NULL,
  `end_date` DATE DEFAULT NULL,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_session_name` (`session_name`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `grading_scale`;
CREATE TABLE `grading_scale` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `min_score` DECIMAL(5,2) NOT NULL,
  `max_score` DECIMAL(5,2) NOT NULL,
  `grade_letter` VARCHAR(5) NOT NULL,
  `grade_point` DECIMAL(3,2) NOT NULL,
  `remark` VARCHAR(50) NOT NULL,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_grade_letter` (`grade_letter`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `users`;
CREATE TABLE `users` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `first_name` VARCHAR(100) NOT NULL,
  `last_name` VARCHAR(100) NOT NULL,
  `other_names` VARCHAR(100) DEFAULT NULL,
  `email` VARCHAR(150) NOT NULL,
  `phone` VARCHAR(25) DEFAULT NULL,
  `password_hash` VARCHAR(255) NOT NULL,
  `role` ENUM('admin', 'lecturer', 'student') NOT NULL,
  `is_active` TINYINT(1) NOT NULL DEFAULT 1,
  `created_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
  `updated_at` TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
  `profile_picture` VARCHAR(255) DEFAULT 'uploads/avatars/default.png'
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_user_email` (`email`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;




DROP TABLE IF EXISTS `programmes`;
CREATE TABLE `programmes` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `department_id` INT(11) NOT NULL,
  `programme_name` VARCHAR(200) NOT NULL,
  `programme_type` VARCHAR(50) NOT NULL COMMENT 'e.g., BA, BSc, MA, MSc, PhD',
  `normal_duration_years` TINYINT(2) NOT NULL DEFAULT 4,
  `max_duration_years` TINYINT(2) NOT NULL DEFAULT 6,
  PRIMARY KEY (`id`),
  KEY `idx_prog_dept` (`department_id`),
  CONSTRAINT `fk_prog_dept` FOREIGN KEY (`department_id`) REFERENCES `department` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `graduation_requirements`;
CREATE TABLE `graduation_requirements` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `programme_id` INT(11) NOT NULL,
  `min_total_credits` INT(11) NOT NULL,
  `min_core_credits` INT(11) NOT NULL,
  `min_elective_credits` INT(11) NOT NULL,
  `min_cgpa` DECIMAL(3,2) NOT NULL DEFAULT 1.00,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_grad_req_prog` (`programme_id`),
  CONSTRAINT `fk_grad_req_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `courses`;
CREATE TABLE `courses` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `course_code` VARCHAR(50) NOT NULL,
  `course_title` VARCHAR(300) NOT NULL,
  `course_credit` INT(11) NOT NULL,
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_course_code` (`course_code`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `programme_courses`;
CREATE TABLE `programme_courses` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `programme_id` INT(11) NOT NULL,
  `course_id` INT(11) NOT NULL,
  `level` INT(11) NOT NULL COMMENT '100, 200, 300, 400, 500',
  `semester` ENUM('1', '2') NOT NULL,
  `course_type` ENUM('Core', 'Elective', 'General') NOT NULL DEFAULT 'Core',
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_prog_course_placement` (`programme_id`, `course_id`, `level`, `semester`),
  KEY `idx_pc_course` (`course_id`),
  CONSTRAINT `fk_pc_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `fk_pc_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `course_prerequisites`;
CREATE TABLE `course_prerequisites` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `course_id` INT(11) NOT NULL COMMENT 'The advanced course',
  `prerequisite_course_id` INT(11) NOT NULL COMMENT 'The required prior course',
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_course_prereq` (`course_id`, `prerequisite_course_id`),
  KEY `idx_prereq_target` (`prerequisite_course_id`),
  CONSTRAINT `fk_prereq_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `fk_prereq_required` FOREIGN KEY (`prerequisite_course_id`) REFERENCES `courses` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;


DROP TABLE IF EXISTS `students`;
CREATE TABLE `students` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `user_id` INT(11) NOT NULL,
  `index_number` VARCHAR(50) NOT NULL,
  `programme_id` INT(11) NOT NULL,
  `admission_session_id` INT(11) NOT NULL,
  `current_level` INT(11) NOT NULL DEFAULT 100,
  `expected_graduation_year` YEAR NOT NULL,
  `enrollment_status` ENUM('Active', 'Deferred', 'Graduated', 'Withdrawn', 'Timed Out') NOT NULL DEFAULT 'Active',
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_student_user` (`user_id`),
  UNIQUE KEY `uk_student_index` (`index_number`),
  KEY `idx_student_prog` (`programme_id`),
  KEY `idx_student_session` (`admission_session_id`),
  CONSTRAINT `fk_student_user` FOREIGN KEY (`user_id`) REFERENCES `users` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `fk_student_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `fk_student_session` FOREIGN KEY (`admission_session_id`) REFERENCES `academic_sessions` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `lecturers`;
CREATE TABLE `lecturers` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `user_id` INT(11) NOT NULL,
  `staff_id` VARCHAR(50) NOT NULL,
  `department_id` INT(11) NOT NULL,
  `academic_title` VARCHAR(50) DEFAULT NULL COMMENT 'e.g., Dr., Prof., Mr., Ms.',
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_lecturer_user` (`user_id`),
  UNIQUE KEY `uk_lecturer_staff_id` (`staff_id`),
  KEY `idx_lecturer_dept` (`department_id`),
  CONSTRAINT `fk_lecturer_user` FOREIGN KEY (`user_id`) REFERENCES `users` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  CONSTRAINT `fk_lecturer_dept` FOREIGN KEY (`department_id`) REFERENCES `department` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `admins`;
CREATE TABLE `admins` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `user_id` INT(11) NOT NULL,
  `staff_id` VARCHAR(50) NOT NULL,
  `office_title` VARCHAR(100) NOT NULL COMMENT 'e.g., Academic Registrar, Finance Officer, System Admin',
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_admin_user` (`user_id`),
  UNIQUE KEY `uk_admin_staff_id` (`staff_id`),
  CONSTRAINT `fk_admin_user` FOREIGN KEY (`user_id`) REFERENCES `users` (`id`) ON DELETE CASCADE ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;



DROP TABLE IF EXISTS `fee_structures`;
CREATE TABLE `fee_structures` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `programme_id` INT(11) NOT NULL,
  `session_id` INT(11) NOT NULL,
  `level` INT(11) NOT NULL,
  `total_amount` DECIMAL(10,2) NOT NULL COMMENT 'Amount in GHS',
  `min_registration_pct` DECIMAL(5,2) NOT NULL DEFAULT 60.00 COMMENT 'Min % required to enroll',
  `min_results_pct` DECIMAL(5,2) NOT NULL DEFAULT 100.00 COMMENT 'Min % required to view grades',
  PRIMARY KEY (`id`),
  UNIQUE KEY `uk_fee_structure` (`programme_id`, `session_id`, `level`),
  KEY `idx_fs_session` (`session_id`),
  CONSTRAINT `fk_fs_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE,
  CONSTRAINT `fk_fs_session` FOREIGN KEY (`session_id`) REFERENCES `academic_sessions` (`id`) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS `fee_payments`;
CREATE TABLE `fee_payments` (
  `id` INT(11) NOT NULL AUTO_INCREMENT,
  `student_id` INT(11) NOT NULL,
	session_id INT(11) NOT NULL,
	amount_paid DECIMAL(10,2) NOT NULL,
	receipt_number VARCHAR(100) NOT NULL,
	payment_method ENUM('Bank Deposit', 'Mobile Money', 'Card', 'Scholarship/Waiver') NOT NULL,
	payment_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
	verified_by INT(11) DEFAULT NULL COMMENT 'Admin user_id',
	PRIMARY KEY (id),
	UNIQUE KEY uk_receipt_number (receipt_number),
	KEY idx_fp_student (student_id),
	KEY idx_fp_session (session_id),
	KEY idx_fp_verifier (verified_by),
	CONSTRAINT fk_fp_student FOREIGN KEY (student_id) REFERENCES students (id) ON DELETE RESTRICT 	ON UPDATE CASCADE,
	CONSTRAINT fk_fp_session FOREIGN KEY (session_id) REFERENCES academic_sessions (id) ON DELETE 	RESTRICT ON UPDATE CASCADE,
	CONSTRAINT fk_fp_verifier FOREIGN KEY (verified_by) REFERENCES users (id) ON DELETE SET NULL 	ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS student_clearances;
CREATE TABLE student_clearances (
id INT(11) NOT NULL AUTO_INCREMENT,
student_id INT(11) NOT NULL,
session_id INT(11) NOT NULL,
cleared_for_registration TINYINT(1) NOT NULL DEFAULT 0,
cleared_for_results TINYINT(1) NOT NULL DEFAULT 0,
override_reason VARCHAR(255) DEFAULT NULL,
updated_by INT(11) DEFAULT NULL,
updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
PRIMARY KEY (id),
UNIQUE KEY uk_student_session_clearance (student_id, session_id),
KEY idx_sc_session (session_id),
KEY idx_sc_updater (updated_by),
CONSTRAINT fk_sc_student FOREIGN KEY (student_id) REFERENCES students (id) ON DELETE CASCADE ON UPDATE CASCADE,
CONSTRAINT fk_sc_session FOREIGN KEY (session_id) REFERENCES academic_sessions (id) ON DELETE RESTRICT ON UPDATE CASCADE,
CONSTRAINT fk_sc_updater FOREIGN KEY (updated_by) REFERENCES users (id) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;


DROP TABLE IF EXISTS course_allocations;
CREATE TABLE course_allocations (
id INT(11) NOT NULL AUTO_INCREMENT,
lecturer_id INT(11) NOT NULL,
course_id INT(11) NOT NULL,
session_id INT(11) NOT NULL,
semester ENUM('1', '2') NOT NULL,
PRIMARY KEY (id),
UNIQUE KEY uk_course_alloc (lecturer_id, course_id, session_id, semester),
KEY idx_ca_course (course_id),
KEY idx_ca_session (session_id),
CONSTRAINT fk_ca_lecturer FOREIGN KEY (lecturer_id) REFERENCES lecturers (id) ON DELETE RESTRICT ON UPDATE CASCADE,
CONSTRAINT fk_ca_course FOREIGN KEY (course_id) REFERENCES courses (id) ON DELETE RESTRICT ON UPDATE CASCADE,
CONSTRAINT fk_ca_session FOREIGN KEY (session_id) REFERENCES academic_sessions (id) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS enrollments;
CREATE TABLE enrollments (
id INT(11) NOT NULL AUTO_INCREMENT,
student_id INT(11) NOT NULL,
course_id INT(11) NOT NULL,
session_id INT(11) NOT NULL,
semester ENUM('1', '2') NOT NULL,
is_retake TINYINT(1) NOT NULL DEFAULT 0,
enrolled_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
PRIMARY KEY (id),
UNIQUE KEY uk_student_course_session (student_id, course_id, session_id, semester),
KEY idx_enr_course (course_id),
KEY idx_enr_session (session_id),
CONSTRAINT fk_enr_student FOREIGN KEY (student_id) REFERENCES students (id) ON DELETE RESTRICT ON UPDATE CASCADE,
CONSTRAINT fk_enr_course FOREIGN KEY (course_id) REFERENCES courses (id) ON DELETE RESTRICT ON UPDATE CASCADE,
CONSTRAINT fk_enr_session FOREIGN KEY (session_id) REFERENCES academic_sessions (id) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS grades;
CREATE TABLE grades (
id INT(11) NOT NULL AUTO_INCREMENT,
enrollment_id INT(11) NOT NULL,
ca_score DECIMAL(5,2) NOT NULL DEFAULT 0.00 COMMENT ,
exam_score DECIMAL(5,2) NOT NULL DEFAULT 0.00 COMMENT,
total_score DECIMAL(5,2) NOT NULL DEFAULT 0.00,
grade_letter VARCHAR(5) NOT NULL,
grade_point DECIMAL(3,2) NOT NULL,
is_published TINYINT(1) NOT NULL DEFAULT 0,
entered_by INT(11) DEFAULT NULL,
updated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP ON UPDATE CURRENT_TIMESTAMP,
PRIMARY KEY (id),
UNIQUE KEY uk_grade_enrollment (enrollment_id),
KEY idx_grade_lecturer (entered_by),
CONSTRAINT fk_grade_enrollment FOREIGN KEY (enrollment_id) REFERENCES enrollments (id) ON DELETE RESTRICT ON UPDATE CASCADE,
CONSTRAINT fk_grade_lecturer FOREIGN KEY (entered_by) REFERENCES lecturers (id) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS semester_summaries;
CREATE TABLE semester_summaries (
id INT(11) NOT NULL AUTO_INCREMENT,
student_id INT(11) NOT NULL,
session_id INT(11) NOT NULL,
semester ENUM('1', '2') NOT NULL,
credits_attempted INT(11) NOT NULL DEFAULT 0,
credits_earned INT(11) NOT NULL DEFAULT 0,
gpa DECIMAL(3,2) NOT NULL DEFAULT 0.00,
cgpa DECIMAL(3,2) NOT NULL DEFAULT 0.00,
academic_standing ENUM('Good Standing', 'Probation', 'Withdrawn') NOT NULL DEFAULT 'Good Standing',
PRIMARY KEY (id),
UNIQUE KEY uk_sem_summary (student_id, session_id, semester),
KEY idx_ss_session (session_id),
CONSTRAINT fk_ss_student FOREIGN KEY (student_id) REFERENCES students (id) ON DELETE CASCADE ON UPDATE CASCADE,
CONSTRAINT fk_ss_session FOREIGN KEY (session_id) REFERENCES academic_sessions (id) ON DELETE RESTRICT ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

DROP TABLE IF EXISTS academic_leaves;
CREATE TABLE academic_leaves (
id INT(11) NOT NULL AUTO_INCREMENT,
student_id INT(11) NOT NULL,
session_id INT(11) NOT NULL,
semester ENUM('1', '2', 'Both') NOT NULL,
leave_type ENUM('Deferment', 'Medical', 'Suspension') NOT NULL,
reason TEXT DEFAULT NULL,
approved_by INT(11) DEFAULT NULL,
created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
PRIMARY KEY (id),
KEY idx_al_student (student_id),
KEY idx_al_session (session_id),
KEY idx_al_approver (approved_by),
CONSTRAINT fk_al_student FOREIGN KEY (student_id) REFERENCES students (id) ON DELETE CASCADE ON UPDATE CASCADE,
CONSTRAINT fk_al_session FOREIGN KEY (session_id) REFERENCES academic_sessions (id) ON DELETE RESTRICT ON UPDATE CASCADE,
CONSTRAINT fk_al_approver FOREIGN KEY (approved_by) REFERENCES users (id) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;


DROP TABLE IF EXISTS audit_logs;
CREATE TABLE audit_logs (
id INT(11) NOT NULL AUTO_INCREMENT,
user_id INT(11) DEFAULT NULL,
action VARCHAR(100) NOT NULL COMMENT 'e.g., UPDATE_GRADE, OVERRIDE_FEE_CLEARANCE',
table_name VARCHAR(100) NOT NULL,
record_id INT(11) NOT NULL,
old_value TEXT DEFAULT NULL,
new_value TEXT DEFAULT NULL,
created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
PRIMARY KEY (id),
KEY idx_audit_user (user_id),
CONSTRAINT fk_audit_user FOREIGN KEY (user_id) REFERENCES users (id) ON DELETE SET NULL ON UPDATE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;