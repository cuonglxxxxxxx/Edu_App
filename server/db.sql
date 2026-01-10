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
INSERT INTO topics (name, owner_id, is_public) VALUES 
('Kiến thức chung', 1, 1),
('Lịch sử Việt Nam', 1, 1),
('Toán học cơ bản', 1, 1),
('Vật lý đại cương', 2, 1),
('Hóa học phổ thông', 2, 1),
('Tiếng Anh giao tiếp', 1, 1),
('Địa lý Việt Nam', 1, 1),
('Sinh học cơ bản', 2, 1),
('Tin học văn phòng', 2, 1),
('Lập trình C/C++', 1, 1),
('Python cơ bản', 1, 1),
('Văn học Việt Nam', 2, 1),
('Kinh tế học đại cương', 2, 1),
('Marketing cơ bản', 1, 1),
('Quản trị doanh nghiệp', 1, 1);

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
-- Kiến thức chung (topic_id = 1)
(1, 'Trái đất có mấy lục địa?', '4', '5', '6', '7', 'C'),
(1, 'Nguyên tố hóa học có số hiệu nguyên tử 1 là gì?', 'Hidro (H)', 'Oxi (O)', 'Cacbon (C)', 'Nitơ (N)', 'A'),
(1, 'Thủ đô của Pháp là gì?', 'Berlin', 'Madrid', 'Paris', 'Rome', 'C'),
(1, 'Đại dương lớn nhất thế giới là?', 'Đại Tây Dương', 'Thái Bình Dương', 'Ấn Độ Dương', 'Bắc Băng Dương', 'B'),
(1, 'Núi cao nhất thế giới là?', 'K2', 'Everest', 'Kilimanjaro', 'Denali', 'B'),
(1, 'Quốc gia nào có dân số đông nhất thế giới?', 'Ấn Độ', 'Trung Quốc', 'Mỹ', 'Indonesia', 'A'),

-- Lịch sử Việt Nam (topic_id = 2)
(2, 'Việt Nam giành độc lập hoàn toàn vào năm nào?', '1945', '1954', '1975', '1986', 'C'),
(2, 'Ngày Quốc khánh Việt Nam là ngày nào?', '30/4', '2/9', '19/5', '27/7', 'B'),
(2, 'Chiến dịch Điện Biên Phủ diễn ra năm nào?', '1953', '1954', '1955', '1956', 'B'),
(2, 'Ai là người đọc Tuyên ngôn độc lập năm 1945?', 'Hồ Chí Minh', 'Võ Nguyên Giáp', 'Phạm Văn Đồng', 'Lê Duẩn', 'A'),
(2, 'Thủ đô đầu tiên của Việt Nam là?', 'Hà Nội', 'Huế', 'Cổ Loa', 'Thăng Long', 'C'),

-- Toán học cơ bản (topic_id = 3)
(3, '2 + 2 = ?', '3', '4', '5', '6', 'B'),
(3, 'Căn bậc hai của 144 là?', '10', '11', '12', '13', 'C'),
(3, 'Số nguyên tố đầu tiên là?', '0', '1', '2', '3', 'C'),
(3, 'Pi (π) gần bằng bao nhiêu?', '3.14', '2.71', '1.61', '4.20', 'A'),
(3, '5! (5 giai thừa) bằng bao nhiêu?', '60', '100', '120', '150', 'C'),
(3, 'Diện tích hình vuông cạnh 5cm là?', '20 cm²', '25 cm²', '30 cm²', '35 cm²', 'B'),

-- Vật lý đại cương (topic_id = 4)
(4, 'Tốc độ ánh sáng trong chân không là?', '300,000 km/s', '150,000 km/s', '450,000 km/s', '600,000 km/s', 'A'),
(4, 'Định luật Newton thứ nhất nói về?', 'Quán tính', 'Gia tốc', 'Tác dụng phản tác dụng', 'Vạn vật hấp dẫn', 'A'),
(4, 'Đơn vị đo công suất là?', 'Joule', 'Watt', 'Newton', 'Ampere', 'B'),
(4, 'Nhiệt độ sôi của nước ở áp suất tiêu chuẩn là?', '90°C', '100°C', '110°C', '120°C', 'B'),
(4, 'Lực hấp dẫn tỉ lệ thuận với?', 'Khối lượng', 'Tốc độ', 'Nhiệt độ', 'Thời gian', 'A'),

-- Hóa học phổ thông (topic_id = 5)
(5, 'Công thức hóa học của nước là?', 'H2O', 'CO2', 'O2', 'H2SO4', 'A'),
(5, 'Kim loại nào nhẹ nhất?', 'Nhôm', 'Magie', 'Lithium', 'Natri', 'C'),
(5, 'Khí nào chiếm nhiều nhất trong không khí?', 'Oxi', 'Nitơ', 'CO2', 'Argon', 'B'),
(5, 'Axit mạnh nhất trong các axit thông dụng là?', 'HCl', 'H2SO4', 'HNO3', 'CH3COOH', 'B'),
(5, 'Số Avogadro xấp xỉ bằng?', '6.02 × 10²³', '3.14 × 10²³', '9.81 × 10²³', '2.71 × 10²³', 'A'),

-- Tiếng Anh giao tiếp (topic_id = 6)
(6, '"Hello" trong tiếng Việt là gì?', 'Tạm biệt', 'Xin chào', 'Cảm ơn', 'Xin lỗi', 'B'),
(6, '"Thank you" có nghĩa là?', 'Xin lỗi', 'Tạm biệt', 'Cảm ơn', 'Không sao', 'C'),
(6, 'Cách nói "Tôi tên là John" trong tiếng Anh?', 'My name is John', 'I am John name', 'John is my', 'Name John I am', 'A'),
(6, '"Good morning" nghĩa là gì?', 'Chào buổi tối', 'Chào buổi sáng', 'Chúc ngủ ngon', 'Tạm biệt', 'B'),
(6, '"How are you?" có nghĩa là?', 'Bạn tên gì?', 'Bạn khỏe không?', 'Bạn ở đâu?', 'Bạn bao nhiêu tuổi?', 'B'),

-- Địa lý Việt Nam (topic_id = 7)
(7, 'Việt Nam có bao nhiêu tỉnh thành?', '63', '64', '65', '66', 'A'),
(7, 'Sông dài nhất Việt Nam là?', 'Sông Hồng', 'Sông Mekong', 'Sông Đồng Nai', 'Sông Đà', 'B'),
(7, 'Đỉnh núi cao nhất Việt Nam là?', 'Phan Xi Păng', 'Bà Đen', 'Bạch Mã', 'Ngọc Linh', 'A'),
(7, 'Thành phố nào là trực thuộc trung ương?', 'Hải Phòng', 'Nha Trang', 'Huế', 'Vũng Tàu', 'A'),
(7, 'Vịnh nào là di sản thiên nhiên thế giới?', 'Vịnh Cam Ranh', 'Vịnh Hạ Long', 'Vịnh Nha Trang', 'Vịnh Vân Phong', 'B'),

-- Sinh học cơ bản (topic_id = 8)
(8, 'Tế bào được phát hiện bởi ai?', 'Darwin', 'Mendel', 'Robert Hooke', 'Watson', 'C'),
(8, 'Phân tử di truyền là?', 'Protein', 'DNA', 'Lipid', 'Carbohydrate', 'B'),
(8, 'Quang hợp xảy ra ở đâu trong tế bào thực vật?', 'Nhân', 'Lục lạp', 'Ti thể', 'Ribosome', 'B'),
(8, 'Máu của người có mấy nhóm chính?', '2', '3', '4', '5', 'C'),
(8, 'Cơ quan nào lọc máu trong cơ thể?', 'Gan', 'Thận', 'Lá lách', 'Phổi', 'B'),

-- Tin học văn phòng (topic_id = 9)
(9, 'Phím tắt để sao chép văn bản là?', 'Ctrl+V', 'Ctrl+C', 'Ctrl+X', 'Ctrl+Z', 'B'),
(9, 'Microsoft Word là phần mềm gì?', 'Xử lý văn bản', 'Bảng tính', 'Trình chiếu', 'Email', 'A'),
(9, 'Định dạng file Excel là?', '.doc', '.ppt', '.xlsx', '.pdf', 'C'),
(9, 'Phím tắt để in tài liệu?', 'Ctrl+P', 'Ctrl+S', 'Ctrl+O', 'Ctrl+N', 'A'),
(9, 'RAM là viết tắt của?', 'Read Access Memory', 'Random Access Memory', 'Rapid Access Memory', 'Real Access Memory', 'B'),

-- Lập trình C/C++ (topic_id = 10)
(10, 'Hàm main() trong C++ trả về kiểu gì?', 'void', 'int', 'float', 'char', 'B'),
(10, 'Khai báo biến số nguyên trong C++?', 'int x;', 'integer x;', 'number x;', 'var x;', 'A'),
(10, 'Vòng lặp nào kiểm tra điều kiện trước khi thực hiện?', 'do-while', 'while', 'for', 'Cả B và C', 'D'),
(10, 'Toán tử nào để so sánh bằng trong C++?', '=', '==', '===', 'eq', 'B'),
(10, 'Con trỏ được khai báo bằng ký hiệu nào?', '&', '*', '#', '@', 'B'),

-- Python cơ bản (topic_id = 11)
(11, 'Python sử dụng gì để định nghĩa khối lệnh?', 'Dấu {}', 'Indentation', 'BEGIN-END', 'Dấu ;', 'B'),
(11, 'Kiểu dữ liệu nào lưu danh sách có thể thay đổi?', 'tuple', 'list', 'set', 'frozenset', 'B'),
(11, 'Hàm nào để in ra màn hình?', 'echo()', 'printf()', 'print()', 'console.log()', 'C'),
(11, 'Cách comment một dòng trong Python?', '//', '/* */', '#', '--', 'C'),
(11, 'Phương thức nào thêm phần tử vào list?', 'add()', 'append()', 'insert()', 'push()', 'B'),

-- Văn học Việt Nam (topic_id = 12)
(12, 'Tác giả của "Truyện Kiều" là ai?', 'Nguyễn Du', 'Hồ Xuân Hương', 'Nguyễn Trãi', 'Nguyễn Bỉnh Khiêm', 'A'),
(12, '"Số phận con người" là tác phẩm của ai?', 'Nam Cao', 'Ngô Tất Tố', 'Vũ Trọng Phụng', 'Tô Hoài', 'A'),
(12, 'Thơ Nôm phát triển mạnh vào thời nào?', 'Lý', 'Trần', 'Lê', 'Nguyễn', 'D'),
(12, '"Chí Phèo" là nhân vật trong tác phẩm nào?', 'Vợ nhặt', 'Tắt đèn', 'Chí Phèo', 'Lão Hạc', 'C'),
(12, 'Ai được mệnh danh là "Nữ sĩ tài hoa"?', 'Hồ Xuân Hương', 'Đoàn Thị Điểm', 'Bà Huyện Thanh Quan', 'Xuân Quỳnh', 'A'),

-- Kinh tế học đại cương (topic_id = 13)
(13, 'GDP là viết tắt của?', 'General Domestic Product', 'Gross Domestic Product', 'Global Domestic Product', 'Great Domestic Product', 'B'),
(13, 'Nguồn lực kinh tế bao gồm?', 'Đất đai, lao động, vốn', 'Chỉ có tiền', 'Chỉ có công nghệ', 'Chỉ có lao động', 'A'),
(13, 'Lạm phát là hiện tượng gì?', 'Giá cả tăng liên tục', 'Giá cả giảm', 'Không đổi', 'Biến động thất thường', 'A'),
(13, 'Thị trường hoàn hảo cạnh tranh có đặc điểm?', 'Nhiều người mua bán', 'Một người bán', 'Vài người bán', 'Không ai mua', 'A'),
(13, 'Cung và cầu gặp nhau tạo ra?', 'Giá thị trường', 'Thuế', 'Lợi nhuận', 'Thua lỗ', 'A'),

-- Marketing cơ bản (topic_id = 14)
(14, '4P trong marketing là gì?', 'Product, Price, Place, Promotion', 'People, Process, Physical, Product', 'Price, Profit, Place, People', 'Product, People, Price, Profit', 'A'),
(14, 'Phân khúc thị trường là gì?', 'Chia thị trường thành các nhóm nhỏ', 'Tăng giá sản phẩm', 'Giảm chi phí', 'Tăng doanh thu', 'A'),
(14, 'SWOT phân tích những yếu tố nào?', 'Strengths, Weaknesses, Opportunities, Threats', 'Sales, Work, Output, Target', 'Service, Warranty, Opinion, Test', 'Success, Win, Opportunity, Trust', 'A'),
(14, 'Brand là gì?', 'Thương hiệu', 'Sản phẩm', 'Giá cả', 'Phân phối', 'A'),
(14, 'Digital Marketing sử dụng kênh nào?', 'Internet và công nghệ số', 'Chỉ báo giấy', 'Chỉ tivi', 'Chỉ radio', 'A'),

-- Quản trị doanh nghiệp (topic_id = 15)
(15, 'Chức năng cơ bản của quản trị là?', 'Hoạch định, tổ chức, lãnh đạo, kiểm soát', 'Chỉ bán hàng', 'Chỉ sản xuất', 'Chỉ thuê người', 'A'),
(15, 'CEO là viết tắt của?', 'Chief Executive Officer', 'Central Executive Officer', 'Company Executive Officer', 'Corporate Executive Owner', 'A'),
(15, 'ROI là gì?', 'Return on Investment', 'Rate of Interest', 'Return on Income', 'Risk of Investment', 'A'),
(15, 'KPI dùng để đo lường?', 'Hiệu suất công việc', 'Giá cả', 'Màu sắc', 'Kích thước', 'A'),
(15, 'Mô hình tổ chức phổ biến nhất là?', 'Tổ chức theo chức năng', 'Không có cấu trúc', 'Ngẫu nhiên', 'Tự do', 'A');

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