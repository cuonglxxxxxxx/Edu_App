create schema edu_app;
use edu_app;
CREATE TABLE users (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(200) NOT NULL,
    status TINYINT DEFAULT 1
);
INSERT INTO users (username, password, status)
VALUES ('admin', 'admin123', 1);
INSERT INTO users (username, password, status)
VALUES ('cuong', '123', 1);
CREATE TABLE questions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    content TEXT NOT NULL,
    optionA VARCHAR(255) NOT NULL,
    optionB VARCHAR(255) NOT NULL,
    optionC VARCHAR(255) NOT NULL,
    optionD VARCHAR(255) NOT NULL,
    correct CHAR(1) NOT NULL,
    difficulty ENUM('easy', 'medium', 'hard') DEFAULT 'medium'
);
INSERT INTO questions (content, optionA, optionB, optionC, optionD, correct, difficulty) VALUES
('Trái đất có mấy lục địa?', '4', '5', '6', '7', 'C', 'easy'),
('Nguyên tố hóa học có số hiệu nguyên tử 1 là gì?', 'Hidro (H)', 'Oxi (O)', 'Cacbon (C)', 'Nitơ (N)', 'A', 'easy'),
('Việt Nam giành độc lập hoàn toàn vào năm nào?', '1945', '1954', '1975', '1986', 'C', 'medium'),
('Trong tin học, đơn vị lưu trữ lớn hơn GB là gì?', 'MB', 'TB', 'KB', 'PB', 'B', 'medium'),
('Thuật toán nào sau đây có độ phức tạp trung bình là O(n log n)?', 'Bubble Sort', 'Quick Sort', 'Selection Sort', 'Insertion Sort', 'B', 'hard'),
('Ai được xem là cha đẻ của ngôn ngữ C?', 'Bill Gates', 'Linus Torvalds', 'Dennis Ritchie', 'Bjarne Stroustrup', 'C', 'hard');

-- Bảng lưu thông tin phòng thi
CREATE TABLE rooms (
    id INT AUTO_INCREMENT PRIMARY KEY,
    room_code VARCHAR(20) UNIQUE NOT NULL,
    owner_id INT NOT NULL,
    is_public TINYINT DEFAULT 0,
    total_time INT NOT NULL,
    number_of_questions INT NOT NULL,
    FOREIGN KEY (owner_id) REFERENCES users(id) ON DELETE CASCADE
);

-- Bảng lưu câu hỏi của từng phòng
CREATE TABLE room_questions (
    id INT AUTO_INCREMENT PRIMARY KEY,
    room_id INT NOT NULL,
    question_id INT NOT NULL,
    question_order INT NOT NULL,
    FOREIGN KEY (room_id) REFERENCES rooms(id) ON DELETE CASCADE,
    FOREIGN KEY (question_id) REFERENCES questions(id) ON DELETE CASCADE,
    UNIQUE KEY unique_room_question (room_id, question_order)
);

-- Bảng lưu trạng thái bài thi của từng user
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

-- Bảng lưu các câu trả lời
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

