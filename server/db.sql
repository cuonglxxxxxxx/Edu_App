DROP SCHEMA IF EXISTS edu_app;
CREATE SCHEMA edu_app;
USE edu_app;

-- 1. Bảng Users
CREATE TABLE users (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(200) NOT NULL,
    status TINYINT DEFAULT 1
);

INSERT INTO users (username, password, status) VALUES ('admin', 'admin123', 1);
INSERT INTO users (username, password, status) VALUES ('cuong', '123', 1);

-- 2. Bảng Topics (Mới)
CREATE TABLE topics (
    id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    owner_id INT NOT NULL,
    is_public TINYINT DEFAULT 0, -- 0: Private, 1: Public
    FOREIGN KEY (owner_id) REFERENCES users(id) ON DELETE CASCADE
);

-- Dữ liệu mẫu cho Topics
INSERT INTO topics (name, owner_id, is_public) VALUES ('Kiến thức chung', 1, 1);
INSERT INTO topics (name, owner_id, is_public) VALUES ('Lịch sử Việt Nam', 1, 1);
INSERT INTO topics (name, owner_id, is_public) VALUES ('Toán học', 1, 0);

-- 3. Bảng Questions (Bỏ difficulty, thêm topic_id)
CREATE TABLE questions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    topic_id INT NOT NULL,
    content TEXT NOT NULL,
    optionA VARCHAR(255) NOT NULL,
    optionB VARCHAR(255) NOT NULL,
    optionC VARCHAR(255) NOT NULL,
    optionD VARCHAR(255) NOT NULL,
    correct CHAR(1) NOT NULL,
    FOREIGN KEY (topic_id) REFERENCES topics(id) ON DELETE CASCADE
);

-- Dữ liệu mẫu cho Questions
INSERT INTO questions (topic_id, content, optionA, optionB, optionC, optionD, correct) VALUES
(1, 'Trái đất có mấy lục địa?', '4', '5', '6', '7', 'C'),
(1, 'Nguyên tố hóa học có số hiệu nguyên tử 1 là gì?', 'Hidro (H)', 'Oxi (O)', 'Cacbon (C)', 'Nitơ (N)', 'A'),
(2, 'Việt Nam giành độc lập hoàn toàn vào năm nào?', '1945', '1954', '1975', '1986', 'C');

-- 4. Bảng Rooms
CREATE TABLE rooms (
    id INT AUTO_INCREMENT PRIMARY KEY,
    room_code VARCHAR(20) UNIQUE NOT NULL,
    owner_id INT NOT NULL,
    is_public TINYINT DEFAULT 0,
    total_time INT NOT NULL,
    number_of_questions INT NOT NULL,
    type TINYINT DEFAULT 0, -- 0: Normal, 1: Practice
    open_time DATETIME DEFAULT NULL,
    close_time DATETIME DEFAULT NULL,
    FOREIGN KEY (owner_id) REFERENCES users(id) ON DELETE CASCADE
);

-- 5. Bảng Room Questions
CREATE TABLE room_questions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    room_id INT NOT NULL,
    question_id INT NOT NULL,
    question_order INT NOT NULL,
    FOREIGN KEY (room_id) REFERENCES rooms(id) ON DELETE CASCADE,
    FOREIGN KEY (question_id) REFERENCES questions(id) ON DELETE CASCADE,
    UNIQUE KEY unique_room_question (room_id, question_order)
);

-- 6. Bảng Test Sessions
CREATE TABLE test_sessions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    room_id INT NOT NULL,
    user_id INT NOT NULL,
    time_remaining INT,
    started_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (room_id) REFERENCES rooms(id) ON DELETE CASCADE,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE,
    UNIQUE KEY unique_session (room_id, user_id)
);

-- 7. Bảng User Answers
CREATE TABLE user_answers (
    id INT AUTO_INCREMENT PRIMARY KEY,
    session_id INT NOT NULL,
    question_order INT NOT NULL,
    user_answer CHAR(1),
    is_correct TINYINT DEFAULT 0,
    answered_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (session_id) REFERENCES test_sessions(id) ON DELETE CASCADE,
    FOREIGN KEY (question_order) REFERENCES questions(id) ON DELETE CASCADE,
    UNIQUE KEY unique_answer (session_id, question_order)
);

-- 8. Bảng Completed Tests (Lưu kết quả các bài thi đã hoàn thành)
CREATE TABLE completed_tests (
    id INT AUTO_INCREMENT PRIMARY KEY,
    room_id INT NOT NULL,
    user_id INT NOT NULL,
    score INT NOT NULL DEFAULT 0,
    total_questions INT NOT NULL,
    completed_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (room_id) REFERENCES rooms(id) ON DELETE CASCADE,
    FOREIGN KEY (user_id) REFERENCES users(id) ON DELETE CASCADE
);