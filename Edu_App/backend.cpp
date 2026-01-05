#include "backend.h"
#include <QGuiApplication>
#include <QClipboard>
extern "C"
{
    #include "client.h"
}

extern "C" int sockfd;

std::string BackEnd::server_ip = "127.0.0.1";
int BackEnd::server_port = 8080;

void *thread_recv(void *arg)
{
    pthread_detach(pthread_self());

    Message msg;
    int recvBytes;
    int incorrect_answer[2];
    int i = 0;
    int numQuestion = 0;

    while (1)
    {
        recvBytes = recv(sockfd, &msg, sizeof(msg), 0);
        if (recvBytes < 0)
        {
            perror("Server da ngat ket noi dot ngot\n");
            exit(0);
            return NULL;
        }
        else
        {
            switch (msg.type)
            {
            case CHANGE_QUESTION:
            case QUESTION:
                printf("[LOG]:msg.value=%s\n", msg.value);
                char *saveptr; // Con trỏ lưu trạng thái cho strtok_r
                numQuestion = atoi(strtok_r(msg.value, "|", &saveptr));
                BackEnd::instance->question = strtok_r(NULL, "|", &saveptr);
                BackEnd::instance->a = strtok_r(NULL, "|", &saveptr);
                BackEnd::instance->b = strtok_r(NULL, "|", &saveptr);
                BackEnd::instance->c = strtok_r(NULL, "|", &saveptr);
                BackEnd::instance->d = strtok_r(NULL, "|", &saveptr);
                BackEnd::instance->userAnswer = strtok_r(NULL, "|", &saveptr);
            // if (i == 0||numQuestion != incorrect_answer[0]){
                BackEnd::instance->questionChanged();
                BackEnd::instance->aChanged();
                BackEnd::instance->bChanged();
                BackEnd::instance->cChanged();
                BackEnd::instance->dChanged();
                BackEnd::instance->userAnswerChanged();
                // i++;
            // }
            break;
            case END:
            {
                printf("[LOG] Received END message from server\n");
                
                // Kiểm tra instance trước khi truy cập
                if (BackEnd::instance == nullptr) {
                    printf("[ERROR] BackEnd instance is null!\n");
                    return NULL;
                }
                
                // Thử tách token (dù server gửi "10" hay "10|" đều chạy được)
                char* p = strtok(msg.value, "|");

                if (p != NULL) {
                    BackEnd::instance->point = QString::fromUtf8(p);
                    printf("[LOG] Score received: %s\n", p);
                } else {
                    // Nếu tách lỗi, gán mặc định "0" để không bị crash
                    BackEnd::instance->point = "0";
                    printf("[LOG] Score parsing failed, defaulting to 0\n");
                }

                emit BackEnd::instance->pointChanged();
                
                // Update room_detail to hide Continue button
                QVariantMap detail = BackEnd::instance->room_detail.toMap();
                detail["isStoped"] = 0;
                BackEnd::instance->room_detail = detail;
                emit BackEnd::instance->roomDetailChanged();
                
                printf("[LOG] END message processed successfully\n");
                return NULL;
            }
            // ------------------------------
            break;
            case STOP_TEST:
                printf("Receive stop confirmation from server\n");
                {
                    QVariantMap detail = BackEnd::instance->room_detail.toMap();
                    detail["isStoped"] = 1;
                    BackEnd::instance->room_detail = detail;
                    emit BackEnd::instance->roomDetailChanged();
                }
                return NULL;
            case OVER_TIME:
                return NULL;
            }
        }
    }

    pthread_exit(NULL);
}

BackEnd *BackEnd::instance = nullptr;

BackEnd::BackEnd(QObject *parent) : QObject(parent)
{
    user_name = "";
    question = "";
    a = "";
    b = "";
    c = "";
    d = "";
    // time_remaining = 0;
    if (instance == nullptr)
    {
        instance = this;
    }
}

BackEnd::~BackEnd()
{
    delete instance;
}

QString BackEnd::getUserName() const
{
    return user_name;
}

QVariantList BackEnd::getRoomList() const
{
    return room_list;
}

QVariantList BackEnd::getTopicList() const
{
    return topic_list;
}

QVariantList BackEnd::getQuestionList() const
{
    return question_list;
}

QVariantList BackEnd::getRoomStatistics() const
{
    return room_statistics;
}

QVariantList BackEnd::getUserHistory() const
{
    return user_history;
}

QVariant BackEnd::getRoomDetail() const
{
    return room_detail;
}

QString BackEnd::getQuestion()
{
    return question;
}

QString BackEnd::getA()
{
    return a;
}

QString BackEnd::getB()
{
    return b;
}

QString BackEnd::getC()
{
    return c;
}

QString BackEnd::getD()
{
    return d;
}

QString BackEnd::getUserAnswer()
{
    return userAnswer;
}

QString BackEnd::getPoint()
{
    return point;
}

QString BackEnd::getNumberOfQuestions()
{
    return number_of_questions;
}

// int BackEnd::getTimeRemaining()
// {
//     return time_remaining;
// }

void BackEnd::setUserName(const QString &value)
{
    user_name = value;
}

// void BackEnd::setTimeRemaining(int value)
// {
//     time_remaining = value;
// }


void BackEnd::connectToServer()
{
    char ip[16];
    strcpy(ip, this->server_ip.c_str());
    if (connect_to_server(ip, this->server_port))
    {
        emit connectSuccess();
    }
    else
    {
        emit connectFail();
    }
    // printf("%s %d\n", BackEnd::server_ip, BackEnd::server_port);
}

void BackEnd::disconnectToServer()
{
    disconnect_to_server();
}

void BackEnd::signIn(QString username, QString password)
{
    char user[100];
    char pass[100];
    strcpy(user, username.toStdString().c_str());
    strcpy(pass, password.toStdString().c_str());
    int loginStatus = login(user, pass);
    if (loginStatus == LOGIN_SUCCESS)
    {
        user_name = username;
        emit loginSuccess();
    }
    else if (loginStatus == LOGGED_IN)
    {
        emit loggedIn();
    }
    else if (loginStatus == ACCOUNT_BLOCKED)
    {
        emit accountBlocked();
    }
    else if (loginStatus == ACCOUNT_NOT_EXIST)
    {
        emit accountNotExist();
    }
    else if (loginStatus == WRONG_PASSWORD)
    {
        emit wrongPassword();
    }
}

void BackEnd::signUp(QString username, QString password)
{
    char user_name[100];
    char pass_word[100];
    strcpy(user_name, username.toStdString().c_str());
    strcpy(pass_word, password.toStdString().c_str());
    int registerStatus = signup(user_name, pass_word);
    if (registerStatus == SIGNUP_SUCCESS)
    {
        emit signupSuccess();
    }
    else if (registerStatus == ACCOUNT_EXIST)
    {
        emit accountExist();
    }
}

void BackEnd::logOut()
{
    logout();
}

void BackEnd::new_room(QString isPublic, QString topicSelection, int total_time, QString openTime, QString closeTime, int type)
{
    Message msg;
    int sendBytes;
    memset(&msg, 0, sizeof(Message));

    msg.type = NEW_ROOM;
    strcpy(msg.data_type, "string");
    // Format: isPublic|total_time|topic_selection|open_time|close_time|type
    snprintf(msg.value, sizeof(msg.value), "%s|%d|%s|%s|%s|%d",
             isPublic.toStdString().c_str(),
             total_time,
             topicSelection.toStdString().c_str(),
             openTime.toStdString().c_str(),
             closeTime.toStdString().c_str(),
             type);
    msg.length = strlen(msg.value);

    sendBytes = send(sockfd, &msg, sizeof(Message), 0);
    if (sendBytes < 0)
    {
        perror("Server da ngat ket noi dot ngot");
        exit(0);
        return;
    }

    if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
    {
        printf("Nhan du lieu that bai\n");
        return;
    }
    room_detail.clear();
    int id_val;
    char code[50];
    int num_questions = 0;
    
    // Format mới từ server: id|code|questions
    int parsed = sscanf(msg.value, "%d|%[^|]|%d", &id_val, code, &num_questions);

    if (parsed >= 2)
    {
        QVariantMap roomInfo;
        roomInfo["id"] = QString::number(id_val);
        roomInfo["code"] = QString(code);
        roomInfo["total_time"] = total_time; // Lưu lại total_time vào detail
        if (parsed >= 3) {
            roomInfo["number_of_questions"] = num_questions;
        }
        room_detail = QVariant::fromValue(roomInfo);
    }
    else
    {
        printf("Khong the doc thong tin phong: %s\n", msg.value);
    }
    emit roomDetailChanged();
}

void BackEnd::list_topics()
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = LIST_TOPICS;
    strcpy(msg.data_type, "none");
    msg.length = 0;

    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;

    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;

    while (msg.type != LIST_TOPICS)
    {
        if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    }

    int total_topics = atoi(msg.value);
    char *details = strchr(msg.value, '\n');

    topic_list.clear();
    if (total_topics > 0 && details != NULL)
    {
        details++;
        QString data = QString::fromUtf8(details);
        QStringList lines = data.split('\n', Qt::SkipEmptyParts);
        
        for (const QString &line : lines) {
            QStringList parts = line.split('|');
            if (parts.size() >= 5) {
                QVariantMap topicInfo;
                topicInfo["id"] = parts[0];
                topicInfo["name"] = parts[1];
                topicInfo["isOwner"] = parts[2].toInt();
                topicInfo["isPublic"] = parts[3].toInt();
                topicInfo["questionCount"] = parts[4].toInt();
                
                if (parts.size() >= 6) {
                    topicInfo["ownerName"] = parts[5];
                } else {
                    topicInfo["ownerName"] = "Unknown";
                }
                
                topic_list.append(topicInfo);
            } else {
                printf("[ERROR] Line has incorrect format (parts=%d)\n", parts.size());
            }
        }
    }
    emit topicListChanged();
}

void BackEnd::list_questions(QString topicId)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = LIST_QUESTIONS;
    sprintf(msg.value, "%s", topicId.toStdString().c_str());
    msg.length = strlen(msg.value);

    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;

    while (msg.type != LIST_QUESTIONS)
    {
        if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    }

    int total_questions = atoi(msg.value);
    char *details = strchr(msg.value, '\n');

    question_list.clear();
    if (total_questions > 0 && details != NULL)
    {
        details++;
        for (int i = 0; i < total_questions && details != NULL; i++)
        {
            QVariantMap questionInfo;
            char id[20], content[512], a[256], b[256], c[256], d[256], correct[5];
            
            if (sscanf(details, "%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]|%[^\n]", 
                       id, content, a, b, c, d, correct) == 7)
            {
                questionInfo["id"] = QString(id);
                questionInfo["content"] = QString(content);
                questionInfo["a"] = QString(a);
                questionInfo["b"] = QString(b);
                questionInfo["c"] = QString(c);
                questionInfo["d"] = QString(d);
                questionInfo["correct"] = QString(correct);
                question_list.append(questionInfo);
            }
            details = strchr(details, '\n');
            if (details) details++;
        }
    }
    emit questionListChanged();
}

void BackEnd::create_topic(QString name, int isPublic)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = CREATE_TOPIC;
    sprintf(msg.value, "%s|%d", name.toStdString().c_str(), isPublic);
    msg.length = strlen(msg.value);
    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    list_topics(); // Refresh list
}

void BackEnd::edit_topic(QString id, QString name, int isPublic)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = EDIT_TOPIC;
    sprintf(msg.value, "%s|%s|%d", id.toStdString().c_str(), name.toStdString().c_str(), isPublic);
    msg.length = strlen(msg.value);
    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    list_topics(); // Refresh list
}

void BackEnd::delete_topic(QString id)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = DELETE_TOPIC;
    sprintf(msg.value, "%s", id.toStdString().c_str());
    msg.length = strlen(msg.value);
    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    list_topics(); // Refresh list
}

void BackEnd::add_question(QString topicId, QString content, QString a, QString b, QString c, QString d, QString correct)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = ADD_QUESTION;
    sprintf(msg.value, "%s|%s|%s|%s|%s|%s|%s", 
            topicId.toStdString().c_str(), content.toStdString().c_str(),
            a.toStdString().c_str(), b.toStdString().c_str(),
            c.toStdString().c_str(), d.toStdString().c_str(),
            correct.toStdString().c_str());
    msg.length = strlen(msg.value);
    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
}

void BackEnd::create_topic_with_questions(QString name, int isPublic, QString questionsStr)
{
    // 1. Create Topic
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = CREATE_TOPIC;
    sprintf(msg.value, "%s|%d", name.toStdString().c_str(), isPublic);
    msg.length = strlen(msg.value);
    
    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    
    // Server returns new Topic ID in msg.value
    QString newTopicId = QString(msg.value);
    
    // 2. Add Questions
    if (questionsStr.isEmpty()) {
        list_topics();
        return;
    }

    QStringList questions = questionsStr.split("###");
    for (const QString &qStr : questions) {
        QStringList parts = qStr.split("|");
        if (parts.size() == 6) {
            add_question(newTopicId, parts[0], parts[1], parts[2], parts[3], parts[4], parts[5]);
        }
    }
    list_topics();
}

void BackEnd::delete_question(QString id)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = DELETE_QUESTION;
    sprintf(msg.value, "%s", id.toStdString().c_str());
    msg.length = strlen(msg.value);
    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
}

void BackEnd::edit_question(QString id, QString content, QString a, QString b, QString c, QString d, QString correct)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = EDIT_QUESTION;
    sprintf(msg.value, "%s|%s|%s|%s|%s|%s|%s", 
            id.toStdString().c_str(), content.toStdString().c_str(),
            a.toStdString().c_str(), b.toStdString().c_str(),
            c.toStdString().c_str(), d.toStdString().c_str(),
            correct.toStdString().c_str());
    msg.length = strlen(msg.value);
    if (send(sockfd, &msg, sizeof(Message), 0) < 0) return;
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
}

void BackEnd::joinRoomByCode(QString roomCode)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = JOIN_ROOM;
    sprintf(msg.value, "%s", roomCode.toStdString().c_str());
    msg.length = strlen(msg.value);

    if (send(sockfd, &msg, sizeof(Message), 0) < 0) {
        emit joinRoomFailed("Lỗi kết nối");
        return;
    }

    int bytesReceived = recv(sockfd, &msg, sizeof(Message), 0);
    if (bytesReceived <= 0) {
        emit joinRoomFailed("Mất kết nối máy chủ");
        return;
    }

    printf("[DEBUG] joinRoomByCode recv: type=%d, value=%s\n", msg.type, msg.value);

    if (msg.type == JOIN_ROOM_SUCCESS) {
        QString roomId = QString(msg.value);
        emit joinRoomSuccess(roomId);
    } else {
        emit joinRoomFailed(QString(msg.value));
    }
}

void BackEnd::list_room()
{
    Message msg;
    int sendBytes;
    memset(&msg, 0, sizeof(Message));
    msg.type = LIST_ROOM;
    strcpy(msg.data_type, "none");
    msg.length = 0;

    // 1. Gửi yêu cầu
    if( (sendBytes = send(sockfd, &msg, sizeof(Message), 0)) < 0)
    {
        printf("Send failed\n");
        return;
    }

    // 2. Nhận phản hồi
    if( recv(sockfd, &msg, sizeof(Message), 0) < 0)
    {
        printf("Receive failed\n");
        return;
    }

    // 3. Bỏ qua các gói tin rác cho đến khi gặp LIST_ROOM
    while (msg.type != LIST_ROOM)
    {
        if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
        {
            printf("Receive failed\n");
            return;
        }
    }

    // 4. Xử lý dữ liệu
    int total_rooms = atoi(msg.value);
    char *details = strchr(msg.value, '\n');

    // Trường hợp không có phòng hoặc lỗi
    if (total_rooms == 0)
    {
        room_list.clear();
        emit roomListChanged();
        return;
    }
    else if (details != NULL && *(details + 1) != '\0')
    {
        room_list.clear();
        details++; // Bỏ qua ký tự xuống dòng đầu tiên để vào dữ liệu

        for (int i = 0; i < total_rooms && details != NULL; i++) {
            QVariantMap roomInfo;

            // Khai báo biến tạm để hứng dữ liệu từ server
            char id[20];
            char code[50];
            char isPublic[10];
            char status[20];
            char questions[10];
            int is_owner = 0;
            char open_time[30] = {0};
            char close_time[30] = {0};

            // Parsing theo đúng định dạng Server mới:
            // "id:%s code:%s public:%s status:%s questions:%s owner:%d open:%s close:%s"
            if (sscanf(details, "id:%19s code:%49s public:%9s status:%19s questions:%9s owner:%d open:%29s close:%29s",
                       id, code, isPublic, status, questions, &is_owner, open_time, close_time) >= 5)
            {
                roomInfo["id"] = QString(id);
                roomInfo["code"] = QString(code);
                roomInfo["isPublic"] = QString(isPublic);
                roomInfo["status"] = QString(status);
                roomInfo["questions"] = QString(questions);
                roomInfo["isOwner"] = is_owner;
                roomInfo["open"] = QString(open_time).replace("_", " ");
                roomInfo["close"] = QString(close_time).replace("_", " ");

                room_list.append(roomInfo);
            }

            // Tìm dòng tiếp theo
            details = strchr(details, '\n');
            if (details != NULL) {
                details++;
            }
        }
        emit roomListChanged();
    }
    else
    {
        printf("bad response.\n");
        room_list.clear();
        emit roomListChanged();
    }
}

void BackEnd::room_details(QString room_id)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = ROOM_STATUS;
    strcpy(msg.data_type, "int");
    sprintf(msg.value, "%s", room_id.toStdString().c_str());
    msg.length = strlen(msg.value);

    if (send(sockfd, &msg, sizeof(Message), 0) < 0)
    {
        printf("Send failed\n");
        return;
    }

    // Đọc đến khi gặp đúng gói ROOM_STATUS (có thể có gói thừa từ lệnh trước)
    msg.type = DISCONNECT; // giá trị khác để chắc chắn đi vào vòng lặp
    while (msg.type != ROOM_STATUS)
    {
        if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
        {
            printf("Receive failed\n");
            return;
        }
    }
    int total_time = 0;
    int number_of_questions = 0;
    int isStoped = 0;
    int time_remain = 0;
    char room_code[50] = {0};
    int is_public = 0;
    int is_owner = 0;
    int status = 0;
    char open_time[30] = {0};
    char close_time[30] = {0};
    int completed = 0;

    // Parsing theo format Server mới:
    // "total_time:%d questions:%d isStoped:%d time_remain:%d code:%s public:%d owner:%d status:%d open:%s close:%s completed:%d"
    int parsed = sscanf(msg.value, "total_time:%d questions:%d isStoped:%d time_remain:%d code:%s public:%d owner:%d status:%d open:%s close:%s completed:%d", 
               &total_time, &number_of_questions, &isStoped, &time_remain, room_code, &is_public, &is_owner, &status, open_time, close_time, &completed);

    if (parsed >= 4)
    {
      if(isStoped!=0) isStoped = 1;
    }
    else
    {
      printf("Khong the doc thong tin phong: %s\n", msg.value);
    }
    QVariantMap roomDetailMap;
    roomDetailMap["total_time"] = total_time;
    roomDetailMap["number_of_questions"] = number_of_questions;
    roomDetailMap["isStoped"] = isStoped;
    roomDetailMap["time_remain"] = time_remain;
    roomDetailMap["room_code"] = QString(room_code);
    roomDetailMap["is_public"] = is_public;
    roomDetailMap["is_owner"] = is_owner;
    roomDetailMap["status"] = status;
    roomDetailMap["open"] = QString(open_time).replace("_", " ");
    roomDetailMap["close"] = QString(close_time).replace("_", " ");
    roomDetailMap["completed"] = completed;
    
    room_detail = QVariant::fromValue(roomDetailMap);
    emit roomDetailChanged();
}

void BackEnd::copyToClipboard(QString text)
{
    QClipboard *clipboard = QGuiApplication::clipboard();
    clipboard->setText(text);
}

void BackEnd::start_test(int room_id){
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = PLAY_ALONE;
  strcpy(msg.data_type, "int");
  sprintf(msg.value, "%d", room_id);
  msg.length = strlen(msg.value);

  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    perror("The server terminated prematurely");
    exit(0);
    return;
  }
  pthread_t tid;
  pthread_create(&tid, NULL, thread_recv, NULL);
}

void BackEnd::choiceAnswer(QString answer)
{
  Message msg;
  int sendBytes;
  char str[100];

  msg.type = CHOICE_ANSWER;
  sprintf(str, "%s",answer.toStdString().c_str());
  strcpy(msg.value, str);
  sendBytes = send(sockfd, &msg, sizeof(msg), 0);
  if (sendBytes < 0)
  {
    perror("The server terminated prematurely");
    exit(0);
    return;
  }
}

void BackEnd::choiceQuestion(QString question_id)
{
  Message msg;
  int sendBytes;
  char str[100];

  msg.type = CHOICE_QUESTION;
  sprintf(str, "%s", question_id.toStdString().c_str());
  strcpy(msg.value, str);
  sendBytes = send(sockfd, &msg, sizeof(msg), 0);
  if (sendBytes < 0)
  {
    perror("The server terminated prematurely");
    exit(0);
    return;
  }
}

void BackEnd::endTest()
{
    Message msg;
    int sendBytes;

    msg.type = END;
    sendBytes = send(sockfd, &msg, sizeof(msg), 0);
    if (sendBytes < 0)
    {
        perror("The server terminated prematurely");
        exit(0);
        return;
    }

    // Update local state immediately
    QVariantMap detail = room_detail.toMap();
    detail["isStoped"] = 0;
    room_detail = detail;
    emit roomDetailChanged();
}

void BackEnd::stopTest(int times)
{
    Message msg;
    int sendBytes;
    msg.type = STOP_TEST;
    strcpy(msg.data_type, "int");
    sprintf(msg.value, "%d", times);
    sendBytes = send(sockfd, &msg, sizeof(msg), 0);
    if (sendBytes < 0)
    {
        perror("The server terminated prematurely");
        exit(0);
        return;
    }

    // Update local state
    QVariantMap detail = room_detail.toMap();
    detail["isStoped"] = 1;
    detail["time_remain"] = times;
    room_detail = detail;
    emit roomDetailChanged();
}

void BackEnd::resume_test(int room_id){
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = RESUME_TEST;
    strcpy(msg.data_type, "int");
    sprintf(msg.value, "%d", room_id);
    msg.length = strlen(msg.value);

    if (send(sockfd, &msg, sizeof(Message), 0) < 0)
    {
        perror("The server terminated prematurely");
        exit(0);
        return;
    }

    // Update local state
    QVariantMap detail = room_detail.toMap();
    detail["isStoped"] = 0;
    room_detail = detail;
    emit roomDetailChanged();

    pthread_t tid;
    pthread_create(&tid, NULL, thread_recv, NULL);
}

void BackEnd::getRoomStatisticsData(QString roomId)
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = GET_ROOM_STATISTICS;
    strcpy(msg.data_type, "int");
    sprintf(msg.value, "%s", roomId.toStdString().c_str());
    msg.length = strlen(msg.value);

    if (send(sockfd, &msg, sizeof(Message), 0) < 0) {
        printf("Send failed\n");
        return;
    }

    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) {
        printf("Receive failed\n");
        return;
    }

    while (msg.type != GET_ROOM_STATISTICS) {
        if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    }

    int total_records = atoi(msg.value);
    char *details = strchr(msg.value, '\n');

    room_statistics.clear();
    
    if (total_records > 0 && details != NULL) {
        details++;
        QString data = QString::fromUtf8(details);
        QStringList lines = data.split('\n', Qt::SkipEmptyParts);
        
        for (const QString &line : lines) {
            QStringList parts = line.split('|');
            if (parts.size() >= 5) {
                QVariantMap record;
                record["id"] = parts[0];
                record["username"] = parts[1];
                record["score"] = parts[2].toInt();
                record["total"] = parts[3].toInt();
                record["completed_at"] = parts[4];
                room_statistics.append(record);
            }
        }
    }
    emit roomStatisticsChanged();
}

void BackEnd::getUserHistoryData()
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = GET_USER_HISTORY;
    strcpy(msg.data_type, "none");
    msg.length = 0;

    if (send(sockfd, &msg, sizeof(Message), 0) < 0) {
        printf("Send failed\n");
        return;
    }

    if (recv(sockfd, &msg, sizeof(Message), 0) < 0) {
        printf("Receive failed\n");
        return;
    }

    while (msg.type != GET_USER_HISTORY) {
        if (recv(sockfd, &msg, sizeof(Message), 0) < 0) return;
    }

    int total_records = atoi(msg.value);
    char *details = strchr(msg.value, '\n');

    user_history.clear();
    
    if (total_records > 0 && details != NULL) {
        details++;
        QString data = QString::fromUtf8(details);
        QStringList lines = data.split('\n', Qt::SkipEmptyParts);
        
        for (const QString &line : lines) {
            QStringList parts = line.split('|');
            if (parts.size() >= 5) {
                QVariantMap record;
                record["id"] = parts[0];
                record["room_code"] = parts[1];
                record["score"] = parts[2].toInt();
                record["total"] = parts[3].toInt();
                record["completed_at"] = parts[4];
                user_history.append(record);
            }
        }
    }
    emit userHistoryChanged();
}

// void BackEnd::getTimeRemain(int room_id)
// {
//     Message msg;
//     int sendBytes;
//     msg.type = TIME_REMAIN;
//     strcpy(msg.data_type, "int");
//     sprintf(msg.value, "%d", room_id);
//     sendBytes = send(sockfd, &msg, sizeof(Message), 0);
//     if (sendBytes < 0)
//     {
//         perror("The server terminated prematurely");
//         exit(0);
//         return;
//     }

//     msg.type = DISCONNECT; // giá trị khác để chắc chắn đi vào vòng lặp
//     while (msg.type != TIME_REMAIN)
//     {
//         if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
//         {
//             printf("Receive failed\n");
//             return;
//         }
//     }
//     time_remaining = atoi(msg.value);
//     emit timeRemainChanged();
// }
// huy 
