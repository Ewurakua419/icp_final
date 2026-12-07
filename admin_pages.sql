-- Run this once on the academicmanagement database before using the admin pages.
-- It only adds what the admin side needs and is safe to run more than once.

USE academicmanagement;

-- Administration > Student Clearance
-- One row per student per session. A student must be cleared for registration
-- in the active session before Register Course will let them register.
CREATE TABLE IF NOT EXISTS student_clearances (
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
