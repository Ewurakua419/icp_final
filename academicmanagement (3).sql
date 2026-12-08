-- phpMyAdmin SQL Dump
-- version 5.2.3
-- https://www.phpmyadmin.net/
--
-- Host: 127.0.0.1
-- Generation Time: Dec 08, 2026 at 04:27 PM
-- Server version: 10.11.19-MariaDB
-- PHP Version: 8.5.13

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `academicmanagement`
--
CREATE DATABASE IF NOT EXISTS `academicmanagement` DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_general_ci;
USE `academicmanagement`;

-- --------------------------------------------------------

--
-- Table structure for table `academic_sessions`
--

DROP TABLE IF EXISTS `academic_sessions`;
CREATE TABLE `academic_sessions` (
  `id` int(11) NOT NULL,
  `session_name` varchar(20) NOT NULL COMMENT 'e.g., 2025/2026',
  `current_semester` enum('1','2') NOT NULL DEFAULT '1',
  `is_active` tinyint(1) NOT NULL DEFAULT 0,
  `registration_open` tinyint(1) NOT NULL DEFAULT 0,
  `grade_entry_open` tinyint(1) NOT NULL DEFAULT 0,
  `start_date` date DEFAULT NULL,
  `end_date` date DEFAULT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `academic_sessions`
--

INSERT INTO `academic_sessions` (`id`, `session_name`, `current_semester`, `is_active`, `registration_open`, `grade_entry_open`, `start_date`, `end_date`) VALUES
(1, '2025/2026', '1', 1, 1, 1, '2025-08-25', '2026-05-15'),
(2, '2024/2025', '2', 0, 0, 0, '2024-08-26', '2025-05-16');

-- --------------------------------------------------------

--
-- Table structure for table `admins`
--

DROP TABLE IF EXISTS `admins`;
CREATE TABLE `admins` (
  `id` int(11) NOT NULL,
  `user_id` int(11) NOT NULL,
  `staff_id` varchar(50) NOT NULL,
  `office_title` varchar(100) NOT NULL COMMENT 'e.g., Academic Registrar, Finance Officer, System Admin'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `admins`
--

INSERT INTO `admins` (`id`, `user_id`, `staff_id`, `office_title`) VALUES
(1, 61, 'ADM001', 'System Admin'),
(2, 62, 'ADM002', 'Academic Registrar'),
(3, 63, 'ADM003', 'Exams Officer'),
(4, 64, 'ADM004', 'Finance Officer'),
(5, 65, 'ADM005', 'System Admin'),
(6, 66, 'ADM006', 'Academic Registrar'),
(7, 67, 'ADM007', 'Exams Officer'),
(8, 68, 'ADM008', 'Finance Officer'),
(9, 69, 'ADM009', 'Exams Officer'),
(10, 70, 'ADM010', 'Academic Registrar');

-- --------------------------------------------------------

--
-- Table structure for table `courses`
--

DROP TABLE IF EXISTS `courses`;
CREATE TABLE `courses` (
  `id` int(11) NOT NULL,
  `course_code` varchar(50) NOT NULL,
  `course_title` varchar(300) NOT NULL,
  `course_credit` int(11) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `courses`
--

INSERT INTO `courses` (`id`, `course_code`, `course_title`, `course_credit`) VALUES
(1, 'CS111', 'Introduction to Programming', 3),
(2, 'CS112', 'Object Oriented Programming', 3),
(3, 'MATH141', 'Calculus I', 3),
(4, 'WRIT101', 'Written and Oral Communication', 3),
(5, 'CS221', 'Data Structures and Algorithms', 3),
(6, 'CS222', 'Database Systems', 3),
(7, 'IS101', 'Introduction to Information Systems', 3),
(8, 'IS201', 'Systems Analysis and Design', 3),
(9, 'BUSA101', 'Foundations of Business', 3),
(10, 'ECON101', 'Principles of Economics', 3),
(11, 'ACCT101', 'Financial Accounting', 3),
(12, 'ACCT201', 'Management Accounting', 3),
(13, 'ENGR101', 'Introduction to Engineering', 3),
(14, 'PHYS101', 'Physics for Engineers', 4),
(15, 'ENGR212', 'Engineering Mechanics', 3);

-- --------------------------------------------------------

--
-- Table structure for table `course_allocations`
--

DROP TABLE IF EXISTS `course_allocations`;
CREATE TABLE `course_allocations` (
  `id` int(11) NOT NULL,
  `lecturer_id` int(11) NOT NULL,
  `course_id` int(11) NOT NULL,
  `session_id` int(11) NOT NULL,
  `semester` enum('1','2') NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `course_allocations`
--

INSERT INTO `course_allocations` (`id`, `lecturer_id`, `course_id`, `session_id`, `semester`) VALUES
(1, 1, 1, 1, '1'),
(2, 1, 2, 1, '2'),
(3, 1, 5, 1, '1'),
(5, 2, 3, 1, '1'),
(6, 2, 4, 1, '1'),
(4, 2, 6, 1, '1'),
(7, 3, 7, 1, '1'),
(8, 3, 8, 1, '1'),
(9, 4, 9, 1, '1'),
(10, 4, 10, 1, '1'),
(11, 4, 11, 1, '1'),
(12, 4, 12, 1, '1'),
(13, 5, 13, 1, '1'),
(14, 5, 14, 1, '1'),
(15, 5, 15, 1, '1'),
(16, 6, 14, 1, '2');

-- --------------------------------------------------------

--
-- Table structure for table `course_prerequisites`
--

DROP TABLE IF EXISTS `course_prerequisites`;
CREATE TABLE `course_prerequisites` (
  `id` int(11) NOT NULL,
  `course_id` int(11) NOT NULL COMMENT 'The advanced course',
  `prerequisite_course_id` int(11) NOT NULL COMMENT 'The required prior course'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `department`
--

DROP TABLE IF EXISTS `department`;
CREATE TABLE `department` (
  `id` int(11) NOT NULL,
  `department_name` varchar(200) NOT NULL,
  `created_at` timestamp NULL DEFAULT current_timestamp(),
  `hod_lecturer_id` int(11) DEFAULT NULL COMMENT 'lecturers.id of the head of department'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `department`
--

INSERT INTO `department` (`id`, `department_name`, `created_at`, `hod_lecturer_id`) VALUES
(1, 'Computer Science and Information Systems', '2026-12-07 17:12:27', NULL),
(2, 'Business Administration', '2026-12-07 17:12:27', NULL),
(3, 'Engineering', '2026-12-07 17:12:27', NULL),
(5, 'Law and Public Policy', '2026-12-08 03:03:07', 3);

-- --------------------------------------------------------

--
-- Table structure for table `enrollments`
--

DROP TABLE IF EXISTS `enrollments`;
CREATE TABLE `enrollments` (
  `id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `course_id` int(11) NOT NULL,
  `session_id` int(11) NOT NULL,
  `semester` enum('1','2') NOT NULL,
  `is_retake` tinyint(1) NOT NULL DEFAULT 0,
  `enrolled_at` timestamp NULL DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `enrollments`
--

INSERT INTO `enrollments` (`id`, `student_id`, `course_id`, `session_id`, `semester`, `is_retake`, `enrolled_at`) VALUES
(1, 1, 1, 1, '1', 0, '2026-12-07 17:12:27'),
(2, 2, 1, 1, '1', 0, '2026-12-07 17:12:27'),
(3, 3, 1, 1, '1', 0, '2026-12-07 17:12:27'),
(4, 4, 1, 1, '1', 0, '2026-12-07 17:12:27'),
(5, 5, 1, 1, '1', 0, '2026-12-07 17:12:27'),
(6, 1, 3, 1, '1', 0, '2026-12-07 17:12:27'),
(7, 2, 3, 1, '1', 0, '2026-12-07 17:12:27'),
(8, 3, 3, 1, '1', 0, '2026-12-07 17:12:27'),
(9, 6, 5, 1, '1', 0, '2026-12-07 17:12:27'),
(10, 7, 5, 1, '1', 0, '2026-12-07 17:12:27'),
(11, 8, 7, 1, '1', 0, '2026-12-07 17:12:27'),
(12, 9, 7, 1, '1', 0, '2026-12-07 17:12:27'),
(13, 11, 9, 1, '1', 0, '2026-12-07 17:12:27'),
(14, 12, 9, 1, '1', 0, '2026-12-07 17:12:27'),
(15, 14, 13, 1, '1', 0, '2026-12-07 17:12:27'),
(16, 10, 7, 1, '1', 0, '2026-12-07 17:12:27'),
(17, 13, 9, 1, '1', 0, '2026-12-07 17:12:27'),
(18, 15, 13, 1, '1', 0, '2026-12-07 17:12:27'),
(19, 14, 14, 1, '1', 0, '2026-12-07 17:12:27'),
(20, 15, 14, 1, '1', 0, '2026-12-07 17:12:27'),
(23, 1, 4, 1, '1', 0, '2026-12-08 02:13:09'),
(25, 1, 14, 1, '1', 0, '2026-12-08 02:13:38'),
(26, 16, 1, 1, '1', 0, '2026-12-08 02:14:11'),
(27, 16, 3, 1, '1', 0, '2026-12-08 02:22:54'),
(30, 16, 14, 1, '1', 0, '2026-12-08 02:34:21'),
(31, 16, 4, 1, '1', 0, '2026-12-08 03:24:37');

-- --------------------------------------------------------

--
-- Table structure for table `fee_payments`
--

DROP TABLE IF EXISTS `fee_payments`;
CREATE TABLE `fee_payments` (
  `id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `fee_structure_id` int(11) NOT NULL,
  `amount_paid` decimal(10,2) NOT NULL,
  `payment_reference` varchar(100) DEFAULT NULL,
  `payment_method` enum('Cash','Mobile Money','Bank Transfer','Card') NOT NULL,
  `payment_status` enum('Pending','Successful','Failed') NOT NULL DEFAULT 'Pending',
  `payment_date` timestamp NULL DEFAULT current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `fee_payments`
--

INSERT INTO `fee_payments` (`id`, `student_id`, `fee_structure_id`, `amount_paid`, `payment_reference`, `payment_method`, `payment_status`, `payment_date`) VALUES
(1, 17, 1, 20000.00, 'Second  installment', 'Mobile Money', 'Successful', '2026-12-08 02:45:22');

-- --------------------------------------------------------

--
-- Table structure for table `fee_structures`
--

DROP TABLE IF EXISTS `fee_structures`;
CREATE TABLE `fee_structures` (
  `id` int(11) NOT NULL,
  `programme_id` int(11) NOT NULL,
  `session_id` int(11) NOT NULL,
  `level` int(11) NOT NULL,
  `total_amount` decimal(10,2) NOT NULL COMMENT 'Amount in GHS',
  `min_registration_pct` decimal(5,2) NOT NULL DEFAULT 60.00 COMMENT 'Min % required to enroll',
  `min_results_pct` decimal(5,2) NOT NULL DEFAULT 100.00 COMMENT 'Min % required to view grades'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `fee_structures`
--

INSERT INTO `fee_structures` (`id`, `programme_id`, `session_id`, `level`, `total_amount`, `min_registration_pct`, `min_results_pct`) VALUES
(1, 4, 1, 100, 300000.00, 60.00, 100.00),
(2, 1, 1, 300, 30000.00, 70.00, 100.00);

-- --------------------------------------------------------

--
-- Table structure for table `grades`
--

DROP TABLE IF EXISTS `grades`;
CREATE TABLE `grades` (
  `id` int(11) NOT NULL,
  `enrollment_id` int(11) NOT NULL,
  `score` decimal(5,2) NOT NULL,
  `grade_letter` varchar(5) DEFAULT NULL,
  `graded_at` timestamp NULL DEFAULT current_timestamp() ON UPDATE current_timestamp(),
  `is_published` tinyint(1) NOT NULL DEFAULT 0
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `grades`
--

INSERT INTO `grades` (`id`, `enrollment_id`, `score`, `grade_letter`, `graded_at`, `is_published`) VALUES
(1, 1, 70.00, 'B', '2026-12-08 03:30:54', 1),
(2, 2, 78.00, 'B+', '2026-12-07 17:12:27', 0),
(3, 3, 72.00, 'B', '2026-12-07 17:12:27', 0),
(4, 4, 60.00, 'C', '2026-12-08 01:43:08', 0),
(5, 5, 58.00, 'D+', '2026-12-07 17:12:27', 0),
(6, 6, 91.00, 'A', '2026-12-07 17:12:27', 1),
(7, 7, 49.00, 'E', '2026-12-07 17:12:27', 1),
(8, 8, 63.00, 'C', '2026-12-07 17:12:27', 0),
(9, 9, 50.00, 'D', '2026-12-07 17:16:26', 0),
(10, 10, 81.00, 'A', '2026-12-07 17:12:27', 0),
(11, 11, 69.00, 'C+', '2026-12-07 17:12:27', 0),
(12, 12, 55.00, 'D+', '2026-12-07 17:12:27', 0),
(13, 13, 88.00, 'A', '2026-12-07 17:12:27', 0),
(14, 14, 52.00, 'D', '2026-12-07 17:12:27', 0),
(15, 15, 76.00, 'B+', '2026-12-07 17:12:27', 0),
(17, 27, 80.00, 'A', '2026-12-08 02:36:18', 0),
(18, 26, 90.00, 'A', '2026-12-08 03:31:14', 0);

-- --------------------------------------------------------

--
-- Table structure for table `grading_scale`
--

DROP TABLE IF EXISTS `grading_scale`;
CREATE TABLE `grading_scale` (
  `id` int(11) NOT NULL,
  `min_score` decimal(5,2) NOT NULL,
  `max_score` decimal(5,2) NOT NULL,
  `grade_letter` varchar(5) NOT NULL,
  `grade_point` decimal(3,2) NOT NULL,
  `remark` varchar(50) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `grading_scale`
--

INSERT INTO `grading_scale` (`id`, `min_score`, `max_score`, `grade_letter`, `grade_point`, `remark`) VALUES
(1, 80.00, 100.00, 'A', 4.00, 'Excellent'),
(2, 75.00, 79.99, 'B+', 3.50, 'Very Good'),
(3, 70.00, 74.99, 'B', 3.00, 'Good'),
(4, 65.00, 69.99, 'C+', 2.50, 'Fairly Good'),
(5, 60.00, 64.99, 'C', 2.00, 'Average'),
(6, 55.00, 59.99, 'D+', 1.50, 'Below Average'),
(7, 50.00, 54.99, 'D', 1.00, 'Pass'),
(8, 0.00, 49.99, 'E', 0.00, 'Fail');

-- --------------------------------------------------------

--
-- Table structure for table `graduation_requirements`
--

DROP TABLE IF EXISTS `graduation_requirements`;
CREATE TABLE `graduation_requirements` (
  `id` int(11) NOT NULL,
  `programme_id` int(11) NOT NULL,
  `min_total_credits` int(11) NOT NULL,
  `min_core_credits` int(11) NOT NULL,
  `min_elective_credits` int(11) NOT NULL,
  `min_cgpa` decimal(3,2) NOT NULL DEFAULT 1.00
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

-- --------------------------------------------------------

--
-- Table structure for table `lecturers`
--

DROP TABLE IF EXISTS `lecturers`;
CREATE TABLE `lecturers` (
  `id` int(11) NOT NULL,
  `user_id` int(11) NOT NULL,
  `staff_id` varchar(50) NOT NULL,
  `department_id` int(11) NOT NULL,
  `academic_title` varchar(50) DEFAULT NULL COMMENT 'e.g., Dr., Prof., Mr., Ms.'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `lecturers`
--

INSERT INTO `lecturers` (`id`, `user_id`, `staff_id`, `department_id`, `academic_title`) VALUES
(1, 1, 'STF101', 1, 'Dr.'),
(2, 2, 'STF102', 1, 'Mr.'),
(3, 3, 'STF103', 1, 'Dr.'),
(4, 4, 'STF104', 2, 'Prof.'),
(5, 5, 'STF105', 3, 'Dr.'),
(6, 74, 'JD123', 2, 'Dr.');

-- --------------------------------------------------------

--
-- Table structure for table `programmes`
--

DROP TABLE IF EXISTS `programmes`;
CREATE TABLE `programmes` (
  `id` int(11) NOT NULL,
  `department_id` int(11) NOT NULL,
  `programme_name` varchar(200) NOT NULL,
  `programme_type` varchar(50) NOT NULL COMMENT 'e.g., BA, BSc, MA, MSc, PhD',
  `normal_duration_years` tinyint(4) NOT NULL DEFAULT 4,
  `max_duration_years` tinyint(4) NOT NULL DEFAULT 6
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `programmes`
--

INSERT INTO `programmes` (`id`, `department_id`, `programme_name`, `programme_type`, `normal_duration_years`, `max_duration_years`) VALUES
(1, 1, 'Computer Science', 'BSc', 4, 6),
(2, 1, 'Management Information Systems', 'BSc', 4, 6),
(3, 2, 'Business Administration', 'BSc', 4, 6),
(4, 3, 'Mechanical Engineering', 'BSc', 4, 6),
(5, 5, 'Intro to Court Sessions', 'BSc', 3, 5);

-- --------------------------------------------------------

--
-- Table structure for table `programme_courses`
--

DROP TABLE IF EXISTS `programme_courses`;
CREATE TABLE `programme_courses` (
  `id` int(11) NOT NULL,
  `programme_id` int(11) NOT NULL,
  `course_id` int(11) NOT NULL,
  `level` int(11) NOT NULL COMMENT '100, 200, 300, 400, 500',
  `semester` enum('1','2') NOT NULL,
  `course_type` enum('Core','Elective','General') NOT NULL DEFAULT 'Core'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `programme_courses`
--

INSERT INTO `programme_courses` (`id`, `programme_id`, `course_id`, `level`, `semester`, `course_type`) VALUES
(1, 1, 1, 100, '1', 'Core'),
(2, 1, 3, 100, '1', 'Core'),
(3, 1, 4, 100, '1', 'General'),
(4, 1, 2, 100, '2', 'Core'),
(5, 1, 5, 200, '1', 'Core'),
(6, 1, 6, 200, '1', 'Core'),
(7, 2, 1, 100, '1', 'Core'),
(8, 2, 7, 100, '1', 'Core'),
(9, 2, 9, 100, '1', 'Elective'),
(10, 2, 8, 200, '1', 'Core'),
(11, 3, 9, 100, '1', 'Core'),
(12, 3, 10, 100, '1', 'Core'),
(13, 3, 11, 100, '1', 'Core'),
(14, 3, 12, 200, '1', 'Core'),
(15, 4, 13, 100, '1', 'Core'),
(16, 4, 3, 100, '1', 'Core'),
(17, 4, 14, 100, '1', 'Core'),
(18, 4, 15, 200, '1', 'Core');

-- --------------------------------------------------------

--
-- Table structure for table `students`
--

DROP TABLE IF EXISTS `students`;
CREATE TABLE `students` (
  `id` int(11) NOT NULL,
  `user_id` int(11) NOT NULL,
  `index_number` varchar(50) NOT NULL,
  `programme_id` int(11) NOT NULL,
  `admission_session_id` int(11) NOT NULL,
  `current_level` int(11) NOT NULL DEFAULT 100,
  `expected_graduation_year` year(4) NOT NULL,
  `enrollment_status` enum('Active','Deferred','Graduated','Withdrawn','Timed Out') NOT NULL DEFAULT 'Active'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `students`
--

INSERT INTO `students` (`id`, `user_id`, `index_number`, `programme_id`, `admission_session_id`, `current_level`, `expected_graduation_year`, `enrollment_status`) VALUES
(1, 6, '20250001', 1, 1, 100, '2029', 'Active'),
(2, 7, '20250002', 1, 1, 100, '2029', 'Active'),
(3, 8, '20250003', 1, 1, 100, '2029', 'Active'),
(4, 9, '20250004', 1, 1, 100, '2029', 'Active'),
(5, 10, '20250005', 1, 1, 100, '2029', 'Active'),
(6, 11, '20240006', 1, 2, 200, '2028', 'Active'),
(7, 12, '20240007', 1, 2, 200, '2028', 'Active'),
(8, 13, '20250008', 2, 1, 100, '2029', 'Active'),
(9, 14, '20250009', 2, 1, 100, '2029', 'Active'),
(10, 15, '20250010', 2, 1, 100, '2029', 'Active'),
(11, 16, '20250011', 3, 1, 100, '2029', 'Active'),
(12, 17, '20250012', 3, 1, 100, '2029', 'Active'),
(13, 18, '20250013', 3, 1, 100, '2029', 'Active'),
(14, 19, '20250014', 4, 1, 100, '2029', 'Active'),
(15, 20, '20250015', 4, 1, 100, '2029', 'Active'),
(16, 72, '30', 1, 1, 100, '2030', 'Active'),
(17, 73, '2030002', 4, 1, 100, '2030', 'Active'),
(18, 75, '41947449', 5, 2, 400, '2029', 'Active');

-- --------------------------------------------------------

--
-- Table structure for table `student_clearances`
--

DROP TABLE IF EXISTS `student_clearances`;
CREATE TABLE `student_clearances` (
  `id` int(11) NOT NULL,
  `student_id` int(11) NOT NULL,
  `session_id` int(11) NOT NULL,
  `cleared_for_registration` tinyint(1) NOT NULL DEFAULT 0,
  `cleared_for_results` tinyint(1) NOT NULL DEFAULT 0,
  `override_reason` varchar(255) DEFAULT NULL,
  `updated_by` int(11) DEFAULT NULL,
  `updated_at` timestamp NOT NULL DEFAULT current_timestamp() ON UPDATE current_timestamp()
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `student_clearances`
--

INSERT INTO `student_clearances` (`id`, `student_id`, `session_id`, `cleared_for_registration`, `cleared_for_results`, `override_reason`, `updated_by`, `updated_at`) VALUES
(1, 18, 1, 1, 1, 'because he is awesome', 62, '2026-12-08 03:07:31');

-- --------------------------------------------------------

--
-- Table structure for table `users`
--

DROP TABLE IF EXISTS `users`;
CREATE TABLE `users` (
  `id` int(11) NOT NULL,
  `first_name` varchar(100) NOT NULL,
  `last_name` varchar(100) NOT NULL,
  `other_names` varchar(100) DEFAULT NULL,
  `email` varchar(150) NOT NULL,
  `phone` varchar(25) DEFAULT NULL,
  `password_hash` varchar(255) NOT NULL,
  `role` enum('admin','lecturer','student') NOT NULL,
  `is_active` tinyint(1) NOT NULL DEFAULT 1,
  `created_at` timestamp NULL DEFAULT current_timestamp(),
  `updated_at` timestamp NULL DEFAULT current_timestamp() ON UPDATE current_timestamp(),
  `profile_picture` varchar(255) DEFAULT 'uploads/avatars/default.png'
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `users`
--

INSERT INTO `users` (`id`, `first_name`, `last_name`, `other_names`, `email`, `phone`, `password_hash`, `role`, `is_active`, `created_at`, `updated_at`, `profile_picture`) VALUES
(1, 'Ama', 'Mensah', NULL, 'ama.mensah@example.edu', '0240000001', 'lecturer123', 'lecturer', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(2, 'Kwame', 'Boateng', NULL, 'kwame.boateng@example.edu', '0240000002', 'lecturer123', 'lecturer', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(3, 'Efua', 'Owusu', NULL, 'efua.owusu@example.edu', '0240000003', 'lecturer123', 'lecturer', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(4, 'Yaw', 'Asante', NULL, 'yaw.asante@example.edu', '0240000004', 'lecturer123', 'lecturer', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(5, 'Akosua', 'Darko', NULL, 'akosua.darko@example.edu', '0240000005', 'lecturer123', 'lecturer', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(6, 'Kofi', 'Adjei', NULL, 'kofi.adjei@example.edu', '0550000006', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(7, 'Abena', 'Ofori', NULL, 'abena.ofori@example.edu', '0550000007', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(8, 'Kojo', 'Appiah', NULL, 'kojo.appiah@example.edu', '0550000008', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(9, 'Adwoa', 'Antwi', NULL, 'adwoa.antwi@example.edu', '0550000009', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(10, 'Kwesi', 'Amoako', NULL, 'kwesi.amoako@example.edu', '0550000010', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(11, 'Esi', 'Quaye', NULL, 'esi.quaye@example.edu', '0550000011', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(12, 'Nana', 'Agyeman', NULL, 'nana.agyeman@example.edu', '0550000012', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(13, 'Yaa', 'Frimpong', NULL, 'yaa.frimpong@example.edu', '0550000013', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(14, 'Fiifi', 'Sarpong', NULL, 'fiifi.sarpong@example.edu', '0550000014', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(15, 'Akua', 'Nkansah', NULL, 'akua.nkansah@example.edu', '0550000015', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(16, 'Kobina', 'Danso', NULL, 'kobina.danso@example.edu', '0550000016', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(17, 'Afua', 'Bonsu', NULL, 'afua.bonsu@example.edu', '0550000017', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(18, 'Ekow', 'Mintah', NULL, 'ekow.mintah@example.edu', '0550000018', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(19, 'Adjoa', 'Osei', NULL, 'adjoa.osei@example.edu', '0550000019', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(20, 'Kweku', 'Badu', NULL, 'kweku.badu@example.edu', '0550000020', 'student123', 'student', 1, '2026-12-07 17:12:27', '2026-12-07 17:12:27', 'uploads/avatars/default.png'),
(41, 'Ama', 'Mensah', NULL, 'amensah@staff.example.edu', '0240000001', 'Am4x9', 'lecturer', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/ama_mensah.png'),
(42, 'Kwame', 'Boateng', NULL, 'kwame.boateng@faculty.example.edu', '0240000002', 'Kb7q2', 'lecturer', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/kwame_boateng.png'),
(43, 'Efua', 'Owusu', NULL, 'e.owusu@staff.example.edu', '0240000003', 'Eo3t8', 'lecturer', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/efua_owusu.png'),
(44, 'Yaw', 'Asante', NULL, 'yasante@business.example.edu', '0240000004', 'Ya9k1', 'lecturer', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/yaw_asante.png'),
(45, 'Akosua', 'Darko', NULL, 'akosua.darko@eng.example.edu', '0240000005', 'Ad5m6', 'lecturer', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/akosua_darko.png'),
(46, 'Kofi', 'Adjei', NULL, 'kofi.adjei@students.example.edu', '0550000006', 'Ko2f7', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/kofi_adjei.png'),
(47, 'Abena', 'Ofori', NULL, 'abena.o@mail.example.com', '0550000007', 'Ab8n3', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/abena_ofori.png'),
(48, 'Kojo', 'Appiah', NULL, 'kappiah25@students.example.edu', '0550000008', 'Kj6p4', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/kojo_appiah.png'),
(49, 'Adwoa', 'Antwi', NULL, 'adwoa.antwi@mail.example.com', '0550000009', 'Aw1z5', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/adwoa_antwi.png'),
(50, 'Kwesi', 'Amoako', NULL, 'kwesi_amoako@students.example.edu', '0550000010', 'Kw9r2', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/kwesi_amoako.png'),
(51, 'Esi', 'Quaye', NULL, 'esi.quaye24@students.example.edu', '0550000011', 'Eq4s7', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/esi_quaye.png'),
(52, 'Nana', 'Agyeman', NULL, 'nagyeman@mail.example.com', '0550000012', 'Na3g8', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/nana_agyeman.png'),
(53, 'Yaa', 'Frimpong', NULL, 'yaa.frimpong@students.example.edu', '0550000013', 'Yf7h1', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/yaa_frimpong.png'),
(54, 'Fiifi', 'Sarpong', NULL, 'fiifi.s@mail.example.com', '0550000014', 'Fs5d9', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/fiifi_sarpong.png'),
(55, 'Akua', 'Nkansah', NULL, 'akua_nkansah@students.example.edu', '0550000015', 'An2k6', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/akua_nkansah.png'),
(56, 'Kobina', 'Danso', NULL, 'kobina.danso@students.example.edu', '0550000016', 'Kd8b3', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/kobina_danso.png'),
(57, 'Afua', 'Bonsu', NULL, 'afuabonsu@mail.example.com', '0550000017', 'Af1c7', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/afua_bonsu.png'),
(58, 'Ekow', 'Mintah', NULL, 'ekow.mintah@students.example.edu', '0550000018', 'Em6t4', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/ekow_mintah.png'),
(59, 'Adjoa', 'Osei', NULL, 'adjoa.osei@mail.example.com', '0550000019', 'Ao3v9', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/adjoa_osei.png'),
(60, 'Kweku', 'Badu', NULL, 'kweku.badu25@students.example.edu', '0550000020', 'Kb4w2', 'student', 1, '2026-12-07 17:31:40', '2026-12-07 17:31:40', 'uploads/avatars/kweku_badu.png'),
(61, 'Adwoa', 'Sarpong', NULL, 'adwoa.sarpong.admin@example.edu', NULL, 'Admin@Demo01', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(62, 'Nana', 'Frimpong', NULL, 'nana.frimpong.admin@example.edu', NULL, 'Admin@Demo02', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(63, 'Esi', 'Quaye', NULL, 'esi.quaye.admin@example.edu', NULL, 'Admin@Demo03', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(64, 'Fiifi', 'Annan', NULL, 'fiifi.annan.admin@example.edu', NULL, 'Admin@Demo04', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(65, 'Amara', 'Okafor', NULL, 'amara.okafor.admin@example.edu', NULL, 'Admin@Demo05', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(66, 'Wanjiru', 'Kamau', NULL, 'wanjiru.kamau.admin@example.edu', NULL, 'Admin@Demo06', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(67, 'Tendai', 'Moyo', NULL, 'tendai.moyo.admin@example.edu', NULL, 'Admin@Demo07', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(68, 'Aline', 'Uwase', NULL, 'aline.uwase.admin@example.edu', NULL, 'Admin@Demo08', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(69, 'Kwabena', 'Antwi', NULL, 'kwabena.antwi.admin@example.edu', NULL, 'Admin@Demo09', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(70, 'Mariam', 'Diallo', NULL, 'mariam.diallo.admin@example.edu', NULL, 'Admin@Demo10', 'admin', 1, '2026-12-07 23:13:28', '2026-12-07 23:13:28', 'uploads/avatars/default.png'),
(72, 'Lois', 'Amoah', '-', 'lois.amoah@example.edu', '045678234', 'lololo', 'student', 1, '2026-12-08 01:46:02', '2026-12-08 01:46:02', 'uploads/avatars/avatar_c63002c097e34d9482df123a316b4079.jpeg'),
(73, 'Haris', 'Issah', NULL, 'h.issah@example.edu', '022299934', 'harisha', 'student', 1, '2026-12-08 02:43:58', '2026-12-08 02:43:58', 'uploads/avatars/avatar_91b0d95fb2f74337b8727a41daa51968.jpg'),
(74, 'Jamal', 'Musiala', NULL, 'jamal@example.edu', '02346931', 'lecturer123', 'lecturer', 1, '2026-12-08 03:01:25', '2026-12-08 03:05:04', 'uploads/avatars/default.png'),
(75, 'Gabriel', 'Akurang', NULL, 'akurang@example.edu', '023945823', 'student123', 'student', 1, '2026-12-08 03:02:33', '2026-12-08 03:05:51', 'uploads/avatars/default.png');

--
-- Indexes for dumped tables
--

--
-- Indexes for table `academic_sessions`
--
ALTER TABLE `academic_sessions`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_session_name` (`session_name`);

--
-- Indexes for table `admins`
--
ALTER TABLE `admins`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_admin_user` (`user_id`),
  ADD UNIQUE KEY `uk_admin_staff_id` (`staff_id`);

--
-- Indexes for table `courses`
--
ALTER TABLE `courses`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_course_code` (`course_code`);

--
-- Indexes for table `course_allocations`
--
ALTER TABLE `course_allocations`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_course_alloc` (`lecturer_id`,`course_id`,`session_id`,`semester`),
  ADD KEY `idx_ca_course` (`course_id`),
  ADD KEY `idx_ca_session` (`session_id`);

--
-- Indexes for table `course_prerequisites`
--
ALTER TABLE `course_prerequisites`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_course_prereq` (`course_id`,`prerequisite_course_id`),
  ADD KEY `idx_prereq_target` (`prerequisite_course_id`);

--
-- Indexes for table `department`
--
ALTER TABLE `department`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_department_name` (`department_name`),
  ADD KEY `idx_dept_hod` (`hod_lecturer_id`);

--
-- Indexes for table `enrollments`
--
ALTER TABLE `enrollments`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_student_course_session` (`student_id`,`course_id`,`session_id`,`semester`),
  ADD KEY `idx_enr_course` (`course_id`),
  ADD KEY `idx_enr_session` (`session_id`);

--
-- Indexes for table `fee_payments`
--
ALTER TABLE `fee_payments`
  ADD PRIMARY KEY (`id`),
  ADD KEY `idx_payment_student` (`student_id`),
  ADD KEY `idx_payment_fee_structure` (`fee_structure_id`);

--
-- Indexes for table `fee_structures`
--
ALTER TABLE `fee_structures`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_fee_structure` (`programme_id`,`session_id`,`level`),
  ADD KEY `idx_fs_session` (`session_id`);

--
-- Indexes for table `grades`
--
ALTER TABLE `grades`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_grade_enrollment` (`enrollment_id`);

--
-- Indexes for table `grading_scale`
--
ALTER TABLE `grading_scale`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_grade_letter` (`grade_letter`);

--
-- Indexes for table `graduation_requirements`
--
ALTER TABLE `graduation_requirements`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_grad_req_prog` (`programme_id`);

--
-- Indexes for table `lecturers`
--
ALTER TABLE `lecturers`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_lecturer_user` (`user_id`),
  ADD UNIQUE KEY `uk_lecturer_staff_id` (`staff_id`),
  ADD KEY `idx_lecturer_dept` (`department_id`);

--
-- Indexes for table `programmes`
--
ALTER TABLE `programmes`
  ADD PRIMARY KEY (`id`),
  ADD KEY `idx_prog_dept` (`department_id`);

--
-- Indexes for table `programme_courses`
--
ALTER TABLE `programme_courses`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_prog_course_placement` (`programme_id`,`course_id`,`level`,`semester`),
  ADD KEY `idx_pc_course` (`course_id`);

--
-- Indexes for table `students`
--
ALTER TABLE `students`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_student_user` (`user_id`),
  ADD UNIQUE KEY `uk_student_index` (`index_number`),
  ADD KEY `idx_student_prog` (`programme_id`),
  ADD KEY `idx_student_session` (`admission_session_id`);

--
-- Indexes for table `student_clearances`
--
ALTER TABLE `student_clearances`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_student_session_clearance` (`student_id`,`session_id`),
  ADD KEY `idx_sc_session` (`session_id`),
  ADD KEY `idx_sc_updater` (`updated_by`);

--
-- Indexes for table `users`
--
ALTER TABLE `users`
  ADD PRIMARY KEY (`id`),
  ADD UNIQUE KEY `uk_user_email` (`email`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `academic_sessions`
--
ALTER TABLE `academic_sessions`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=3;

--
-- AUTO_INCREMENT for table `admins`
--
ALTER TABLE `admins`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=11;

--
-- AUTO_INCREMENT for table `courses`
--
ALTER TABLE `courses`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=16;

--
-- AUTO_INCREMENT for table `course_allocations`
--
ALTER TABLE `course_allocations`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=17;

--
-- AUTO_INCREMENT for table `course_prerequisites`
--
ALTER TABLE `course_prerequisites`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `department`
--
ALTER TABLE `department`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=6;

--
-- AUTO_INCREMENT for table `enrollments`
--
ALTER TABLE `enrollments`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=32;

--
-- AUTO_INCREMENT for table `fee_payments`
--
ALTER TABLE `fee_payments`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=2;

--
-- AUTO_INCREMENT for table `fee_structures`
--
ALTER TABLE `fee_structures`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=3;

--
-- AUTO_INCREMENT for table `grades`
--
ALTER TABLE `grades`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=19;

--
-- AUTO_INCREMENT for table `grading_scale`
--
ALTER TABLE `grading_scale`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=9;

--
-- AUTO_INCREMENT for table `graduation_requirements`
--
ALTER TABLE `graduation_requirements`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT;

--
-- AUTO_INCREMENT for table `lecturers`
--
ALTER TABLE `lecturers`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=7;

--
-- AUTO_INCREMENT for table `programmes`
--
ALTER TABLE `programmes`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=6;

--
-- AUTO_INCREMENT for table `programme_courses`
--
ALTER TABLE `programme_courses`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=19;

--
-- AUTO_INCREMENT for table `students`
--
ALTER TABLE `students`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=19;

--
-- AUTO_INCREMENT for table `student_clearances`
--
ALTER TABLE `student_clearances`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=2;

--
-- AUTO_INCREMENT for table `users`
--
ALTER TABLE `users`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=76;

--
-- Constraints for dumped tables
--

--
-- Constraints for table `admins`
--
ALTER TABLE `admins`
  ADD CONSTRAINT `fk_admin_user` FOREIGN KEY (`user_id`) REFERENCES `users` (`id`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Constraints for table `course_allocations`
--
ALTER TABLE `course_allocations`
  ADD CONSTRAINT `fk_ca_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_ca_lecturer` FOREIGN KEY (`lecturer_id`) REFERENCES `lecturers` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_ca_session` FOREIGN KEY (`session_id`) REFERENCES `academic_sessions` (`id`) ON UPDATE CASCADE;

--
-- Constraints for table `course_prerequisites`
--
ALTER TABLE `course_prerequisites`
  ADD CONSTRAINT `fk_prereq_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_prereq_required` FOREIGN KEY (`prerequisite_course_id`) REFERENCES `courses` (`id`) ON UPDATE CASCADE;

--
-- Constraints for table `department`
--
ALTER TABLE `department`
  ADD CONSTRAINT `fk_dept_hod` FOREIGN KEY (`hod_lecturer_id`) REFERENCES `lecturers` (`id`) ON DELETE SET NULL ON UPDATE CASCADE;

--
-- Constraints for table `enrollments`
--
ALTER TABLE `enrollments`
  ADD CONSTRAINT `fk_enr_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_enr_session` FOREIGN KEY (`session_id`) REFERENCES `academic_sessions` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_enr_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`id`) ON UPDATE CASCADE;

--
-- Constraints for table `fee_payments`
--
ALTER TABLE `fee_payments`
  ADD CONSTRAINT `fk_payment_fee_structure` FOREIGN KEY (`fee_structure_id`) REFERENCES `fee_structures` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_payment_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`id`) ON UPDATE CASCADE;

--
-- Constraints for table `fee_structures`
--
ALTER TABLE `fee_structures`
  ADD CONSTRAINT `fk_fs_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_fs_session` FOREIGN KEY (`session_id`) REFERENCES `academic_sessions` (`id`) ON UPDATE CASCADE;

--
-- Constraints for table `grades`
--
ALTER TABLE `grades`
  ADD CONSTRAINT `fk_grade_enrollment` FOREIGN KEY (`enrollment_id`) REFERENCES `enrollments` (`id`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Constraints for table `graduation_requirements`
--
ALTER TABLE `graduation_requirements`
  ADD CONSTRAINT `fk_grad_req_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Constraints for table `lecturers`
--
ALTER TABLE `lecturers`
  ADD CONSTRAINT `fk_lecturer_dept` FOREIGN KEY (`department_id`) REFERENCES `department` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_lecturer_user` FOREIGN KEY (`user_id`) REFERENCES `users` (`id`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Constraints for table `programmes`
--
ALTER TABLE `programmes`
  ADD CONSTRAINT `fk_prog_dept` FOREIGN KEY (`department_id`) REFERENCES `department` (`id`) ON UPDATE CASCADE;

--
-- Constraints for table `programme_courses`
--
ALTER TABLE `programme_courses`
  ADD CONSTRAINT `fk_pc_course` FOREIGN KEY (`course_id`) REFERENCES `courses` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_pc_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Constraints for table `students`
--
ALTER TABLE `students`
  ADD CONSTRAINT `fk_student_prog` FOREIGN KEY (`programme_id`) REFERENCES `programmes` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_student_session` FOREIGN KEY (`admission_session_id`) REFERENCES `academic_sessions` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_student_user` FOREIGN KEY (`user_id`) REFERENCES `users` (`id`) ON DELETE CASCADE ON UPDATE CASCADE;

--
-- Constraints for table `student_clearances`
--
ALTER TABLE `student_clearances`
  ADD CONSTRAINT `fk_sc_session` FOREIGN KEY (`session_id`) REFERENCES `academic_sessions` (`id`) ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_sc_student` FOREIGN KEY (`student_id`) REFERENCES `students` (`id`) ON DELETE CASCADE ON UPDATE CASCADE,
  ADD CONSTRAINT `fk_sc_updater` FOREIGN KEY (`updated_by`) REFERENCES `users` (`id`) ON DELETE SET NULL ON UPDATE CASCADE;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
