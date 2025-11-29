use edu_app;
CREATE TABLE users (
    id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(200) NOT NULL,
    status TINYINT DEFAULT 1
);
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

INSERT INTO users (username, password, status)
VALUES ('admin', 'admin123', 0);
INSERT INTO users (username, password, status)
VALUES ('cuong', '123', 0);

USE online_exam;

INSERT INTO questions (content, optionA, optionB, optionC, optionD, correct, difficulty) VALUES
('Trái đất có mấy lục địa?', '4', '5', '6', '7', 'C', 'easy'),
('Nguyên tố hóa học có số hiệu nguyên tử 1 là gì?', 'Hidro (H)', 'Oxi (O)', 'Cacbon (C)', 'Nitơ (N)', 'A', 'easy'),
('Việt Nam giành độc lập hoàn toàn vào năm nào?', '1945', '1954', '1975', '1986', 'C', 'medium'),
('Trong tin học, đơn vị lưu trữ lớn hơn GB là gì?', 'MB', 'TB', 'KB', 'PB', 'B', 'medium'),
('Thuật toán nào sau đây có độ phức tạp trung bình là O(n log n)?', 'Bubble Sort', 'Quick Sort', 'Selection Sort', 'Insertion Sort', 'B', 'hard'),
('Ai được xem là cha đẻ của ngôn ngữ C?', 'Bill Gates', 'Linus Torvalds', 'Dennis Ritchie', 'Bjarne Stroustrup', 'C', 'hard');
