#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdbool.h>
#include <pthread.h>
#include <errno.h>
#include <time.h>
#include <mysql/mysql.h>

#define BACKLOG 6
#define BUFF_SIZE 8192
#define TRUE 1
#define FALSE 0
#define ROOM_SIZE 20
#define MAX_QUESTION 50

enum msg_type
{
  DISCONNECT,
  LOGIN,
  LOGIN_SUCCESS,
  LOGGED_IN,
  WRONG_PASSWORD,
  ACCOUNT_NOT_EXIST,
  ACCOUNT_BLOCKED,
  SIGNUP,
  ACCOUNT_EXIST,
  SIGNUP_SUCCESS,
  CHANGE_PASSWORD,
  SAME_OLD_PASSWORD,
  CHANGE_PASSWORD_SUCCESS,
  PLAY_ALONE,
  STOP_TEST,
  QUESTION,
  CHOICE_ANSWER,
  END,
  LOSE,
  DRAW,
  OVER_TIME,
  LOGOUT,
  CHANGE_QUESTION,
  NEW_ROOM,
  NEW_ROOM_SUCCESS,
  NEW_ROOM_FAILED,
  LIST_ROOM,
  ROOM_STATUS,
  CHOICE_QUESTION,
  JOIN_ROOM,
  JOIN_ROOM_SUCCESS,
  JOIN_ROOM_FAILED,
  SUBMIT_TEST,
  RESUME_TEST,
  RESUME_TEST_SUCCESS,
  RESUME_TEST_FAILED,
  TIME_REMAIN,
  CREATE_TOPIC,
  CREATE_TOPIC_SUCCESS,
  CREATE_TOPIC_FAILED,
  ADD_QUESTION,
  ADD_QUESTION_SUCCESS,
  ADD_QUESTION_FAILED,
  LIST_TOPICS,
  LIST_QUESTIONS,
  EDIT_TOPIC,
  EDIT_TOPIC_SUCCESS,
  EDIT_TOPIC_FAILED,
  DELETE_TOPIC,
  DELETE_TOPIC_SUCCESS,
  DELETE_TOPIC_FAILED,
  DELETE_QUESTION,
  DELETE_QUESTION_SUCCESS,
  DELETE_QUESTION_FAILED,
  EDIT_QUESTION,
  EDIT_QUESTION_SUCCESS,
  EDIT_QUESTION_FAILED,
  GET_ROOM_STATISTICS,
  GET_USER_HISTORY,
};

enum login_status
{
  AUTH,
  UN_AUTH
};

typedef struct _message
{
  enum msg_type type;
  char data_type[25];
  int length;
  char value[BUFF_SIZE];
} Message;

typedef struct _client
{
  char login_account[BUFF_SIZE];
  int conn_fd;
  int login_status;
  int room_id;
  struct _client *next;
} Client;
Client *head_client = NULL;

typedef struct _question
{
    int id;                      // ID trong DB
    int topic_id;                // ID cua topic
    char content[512];           // Nội dung câu hỏi
    char optionA[256];
    char optionB[256];
    char optionC[256];
    char optionD[256];
    char correct;                // A, B, C, hoặc D
} Question;

typedef struct _room
{
  int db_room_id;                        // ID trong database (rooms.id)
  char room_code[20];                    // Mã phòng để join
  int owner_id;                          // ID người tạo phòng
  bool is_public;                        // 0: private, 1: public
  int total_time;                        // Tổng thời gian thi (giây)
  int number_of_questions;               // Số câu hỏi
  int type;                              // 0: Normal, 1: Practice
  char open_time[25];                    // Thời gian mở phòng
  char close_time[25];                   // Thời gian đóng phòng
} Room;

pthread_mutex_t mutex;

MYSQL *conn;

/*------------ Function Declare ----------------*/
int connect_to_database();
int execute_query(char *query);
int is_number(const char *s);

Client *new_client();
void catch_ctrl_c_and_exit(int sig);
void add_client(int conn_fd);
void delete_client(int conn_fd);
Client *find_client(int conn_fd);

Question get_question_by_room_and_order(int room_id, int question_order);

char* generate_room_code();
int create_room_in_db(int owner_id, bool is_public, int total_time, int num_questions, char *room_code, char *open_time, char *close_time, int type);
int save_room_questions_to_db(int room_id, int *question_ids, int num_questions);
int* get_random_question_ids_from_topics(char *topic_selection, int *total_count);
Room get_room_from_db(int room_id);
Room get_room_by_code(char *room_code);
int can_user_join_room(int room_id, int user_id);
int get_user_id_by_username(char *username);
char get_user_answer_for_question(int session_id, int question_order);

int create_test_session(int room_id, int user_id, int total_time);
int update_test_session(int session_id, int time_remaining);
int get_test_session(int room_id, int user_id);
int get_total_answered_questions(int session_id);
int save_user_answer(int session_id, int question_id, char user_answer, int is_correct);
int delete_user_answers(int session_id);
int get_time_remaining(int session_id);
int is_test_completed(int room_id, int user_id);


int handle_new_room_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_join_room_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_list_room_request(int conn_fd);
int handle_list_topics_request(int conn_fd);
int handle_list_questions_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_create_topic_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_add_question_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_edit_topic_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_delete_topic_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_delete_question_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_edit_question_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_room_status_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_time_remain_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_room_statistics_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_user_history_request(int conn_fd);
int save_completed_test(int room_id, int user_id, int score, int total_questions);
int handle_test_request(int conn_fd, char msg_data[BUFF_SIZE],int isResume);
int handle_do_test(Message msg, int conn_fd, Question *question, int id, int total_questions, int session_id, int ques_order, int room_id);
int get_point(int session_id);


int login(int conn_fd, char msg_data[BUFF_SIZE]);
int signup(char username[BUFF_SIZE], char password[BUFF_SIZE]);

void *thread_start(void *client_fd);
int connect_to_database()
{
  char server[50], username[50], password[50], database[50];
  int port;

  FILE *f = fopen("config", "r");
  if (f == NULL)
  {
    printf("Error opening file!\n");
    exit(1);
  }

  fscanf(f, "DB_HOST=%s\nDB_PORT=%d\nDB_DATABASE=%s\nDB_USERNAME=%s\nDB_PASSWORD=%s", server, &port, database, username, password);
  fclose(f);

  conn = mysql_init(NULL);
  if (!mysql_real_connect(conn, server, username, password, database, port, NULL, 0)) {
    fprintf(stderr, "%s\n", mysql_error(conn));
    exit(1);
  }
  return 1;
}

int execute_query(char *query)
{
  if (mysql_query(conn, query)) {
    fprintf(stderr, "%s\n", mysql_error(conn));
    exit(1);
  }
  return 1;
}

Client *new_client()
{
  Client *new = (Client *)malloc(sizeof(Client));
  new->login_status = UN_AUTH;
  new->room_id = 0;
  new->next = NULL;
  return new;
}

void catch_ctrl_c_and_exit(int sig)
{
  char mesg[] = "\nServer is closing...\n";
  while (head_client != NULL)
  {
    if (send(head_client->conn_fd, mesg, strlen(mesg), 0) < 0)
    {
      perror("Send error");
      delete_client(head_client->conn_fd);
    }
    printf("\nClose socketfd: %d\n", head_client->conn_fd);
    delete_client(head_client->conn_fd);
  }
  printf("\nBye\n");
  exit(0);
}

void add_client(int conn_fd)
{
  Client *new = new_client();
  new->conn_fd = conn_fd;
  if (head_client == NULL)
    head_client = new;
  else
  {
    Client *tmp = head_client;
    while (tmp->next != NULL)
      tmp = tmp->next;
    tmp->next = new;
  }
}

void delete_client(int conn_fd)
{
  Client *tmp = head_client;
  Client *prev = NULL;
  while (tmp != NULL)
  {
    if (tmp->conn_fd == conn_fd)
    {
      if (prev == NULL)
        head_client = tmp->next;
      else
        prev->next = tmp->next;
      free(tmp);
      break;
    }
    prev = tmp;
    tmp = tmp->next;
  }
}

Client *find_client(int conn_fd)
{
  Client *tmp = head_client;
  while (tmp != NULL)
  {
    if (tmp->conn_fd == conn_fd)
      return tmp;
    tmp = tmp->next;
  }
  return NULL;
}

Question get_question_by_room_and_order(int room_id, int question_order)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    Question q;
    char query[512];
    
    memset(&q, 0, sizeof(Question));
    
    sprintf(query,
        "SELECT q.id, q.content, q.optionA, q.optionB, q.optionC, q.optionD, q.correct, q.topic_id "
        "FROM questions q "
        "JOIN room_questions rq ON q.id = rq.question_id "
        "WHERE rq.room_id = %d AND rq.question_order = %d",
        room_id, question_order);
    
    execute_query(query);
    res = mysql_store_result(conn);
    
    if (res && (row = mysql_fetch_row(res)) != NULL)
    {
        q.id = atoi(row[0]);
        strncpy(q.content, row[1], sizeof(q.content) - 1);
        strncpy(q.optionA, row[2], sizeof(q.optionA) - 1);
        strncpy(q.optionB, row[3], sizeof(q.optionB) - 1);
        strncpy(q.optionC, row[4], sizeof(q.optionC) - 1);
        strncpy(q.optionD, row[5], sizeof(q.optionD) - 1);
        q.correct = row[6][0];
        q.topic_id = atoi(row[7]);
    }
    
    if (res) mysql_free_result(res);
    return q;
}

char* generate_room_code()
{
    static char code[9];
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    srand(time(NULL) + rand());
    
    for (int i = 0; i < 8; i++) {
        code[i] = charset[rand() % (sizeof(charset) - 1)];
    }
    code[8] = '\0';
    return code;
}

int create_room_in_db(int owner_id, bool is_public, int total_time, int num_questions, char *room_code, char *open_time, char *close_time, int type)
{
    char query[1024];
    sprintf(query,
        "INSERT INTO rooms (room_code, owner_id, is_public, total_time, number_of_questions, open_time, close_time, type) "
        "VALUES ('%s', %d, %d, %d, %d, '%s', '%s', %d)",
        room_code, owner_id, is_public ? 1 : 0, total_time, num_questions, open_time, close_time, type);
    
    execute_query(query);
    return mysql_insert_id(conn);
}

int save_room_questions_to_db(int room_id, int *question_ids, int num_questions)
{
    char query[256];
    for (int i = 0; i < num_questions; i++)
    {
        sprintf(query,
            "INSERT INTO room_questions (room_id, question_id, question_order) "
            "VALUES (%d, %d, %d)",
            room_id, question_ids[i], i + 1);
        execute_query(query);
    }
    return 1;
}

int* get_random_question_ids_from_topics(char *topic_selection, int *total_count)
{
    // Format: "topic_id:R:count" OR "topic_id:M:id1-id2-id3"
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[1024];
    int *all_ids = malloc(MAX_QUESTION * sizeof(int));
    *total_count = 0;

    char *temp_selection = strdup(topic_selection);
    char *saveptr1; // Cho vòng lặp ngoài (,)
    char *token = strtok_r(temp_selection, ",", &saveptr1);
    
    while (token != NULL && *total_count < MAX_QUESTION)
    {
        int topic_id;
        char type;
        char data[256];

        if (sscanf(token, "%d:%c:%s", &topic_id, &type, data) == 3) {
            if (type == 'R') {
                int count = atoi(data);
                sprintf(query, "SELECT id FROM questions WHERE topic_id = %d ORDER BY RAND() LIMIT %d", topic_id, count);
                execute_query(query);
                res = mysql_store_result(conn);
                while ((row = mysql_fetch_row(res)) != NULL && *total_count < MAX_QUESTION) {
                    all_ids[(*total_count)++] = atoi(row[0]);
                }
                mysql_free_result(res);
            } else if (type == 'M') {
                char *saveptr2; // Cho vòng lặp trong (-)
                char *id_token = strtok_r(data, "-", &saveptr2);
                while (id_token != NULL && *total_count < MAX_QUESTION) {
                    all_ids[(*total_count)++] = atoi(id_token);
                    id_token = strtok_r(NULL, "-", &saveptr2);
                }
            }
        } 
        else {
            // Fallback cũ: ID:Count
            int count;
            if (sscanf(token, "%d:%d", &topic_id, &count) == 2) {
                sprintf(query, "SELECT id FROM questions WHERE topic_id = %d ORDER BY RAND() LIMIT %d", topic_id, count);
                execute_query(query);
                res = mysql_store_result(conn);
                while ((row = mysql_fetch_row(res)) != NULL && *total_count < MAX_QUESTION) {
                    all_ids[(*total_count)++] = atoi(row[0]);
                }
                mysql_free_result(res);
            }
        }
        token = strtok_r(NULL, ",", &saveptr1);
    }
    free(temp_selection);
    return all_ids;
}

Room get_room_from_db(int room_id)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    Room room;
    char query[512];
    
    sprintf(query, "SELECT id, room_code, owner_id, is_public, total_time, number_of_questions, open_time, close_time, type "
                   "FROM rooms WHERE id = %d", room_id);
    execute_query(query);
    res = mysql_store_result(conn);
    
    if ((row = mysql_fetch_row(res)) != NULL)
    {
        room.db_room_id = atoi(row[0]);
        strcpy(room.room_code, row[1]);
        room.owner_id = atoi(row[2]);
        room.is_public = atoi(row[3]);
        room.total_time = atoi(row[4]);
        room.number_of_questions = atoi(row[5]);
        strncpy(room.open_time, row[6] ? row[6] : "", sizeof(room.open_time) - 1);
        strncpy(room.close_time, row[7] ? row[7] : "", sizeof(room.close_time) - 1);
        room.type = row[8] ? atoi(row[8]) : 0;
    }
    else
    {
        room.db_room_id = 0;
    }
    
    mysql_free_result(res);
    return room;
}

Room get_room_by_code(char *room_code)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    Room room;
    char query[512];
    
    sprintf(query, "SELECT id, room_code, owner_id, is_public, total_time, number_of_questions, open_time, close_time, type "
                   "FROM rooms WHERE room_code = '%s'", room_code);
    execute_query(query);
    res = mysql_store_result(conn);
    
    if ((row = mysql_fetch_row(res)) != NULL)
    {
        room.db_room_id = atoi(row[0]);
        strcpy(room.room_code, row[1]);
        room.owner_id = atoi(row[2]);
        room.is_public = atoi(row[3]);
        room.total_time = atoi(row[4]);
        room.number_of_questions = atoi(row[5]);
        strncpy(room.open_time, row[6] ? row[6] : "", sizeof(room.open_time) - 1);
        strncpy(room.close_time, row[7] ? row[7] : "", sizeof(room.close_time) - 1);
        room.type = row[8] ? atoi(row[8]) : 0;
    }
    else
    {
        room.db_room_id = 0;
    }
    
    mysql_free_result(res);
    return room;
}

int can_user_join_room(int room_id, int user_id)
{
    Room room = get_room_from_db(room_id);
    if (room.db_room_id == 0)
        return 0;
    
    // Owner luôn được join
    if (room.owner_id == user_id)
        return 1;
    
    // Public room ai cũng join được
    if (room.is_public)
        return 1;
    
    return 0;
}

int get_user_id_by_username(char *username)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[256];
    int user_id = 0;
    
    sprintf(query, "SELECT id FROM users WHERE username = '%s'", username);
    execute_query(query);
    res = mysql_store_result(conn);
    
    if ((row = mysql_fetch_row(res)) != NULL)
    {
        user_id = atoi(row[0]);
    }
    
    mysql_free_result(res);
    return user_id;
}

int create_test_session(int room_id, int user_id, int total_time)
{
    char query[512];
    sprintf(query,
        "INSERT INTO test_sessions (room_id, user_id, time_remaining) "
        "VALUES (%d, %d, %d) "
        "ON DUPLICATE KEY UPDATE time_remaining=%d, started_at=CURRENT_TIMESTAMP",
        room_id, user_id, total_time, total_time);
    
    execute_query(query);
    return mysql_insert_id(conn);
}

int update_test_session(int session_id, int time_remaining)
{
    char query[512];
    sprintf(query,
        "UPDATE test_sessions SET time_remaining=%d WHERE id=%d",
        time_remaining, session_id);
    
    execute_query(query);
    return 1;
}

int get_test_session(int room_id, int user_id)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[256];
    int session_id = 0;
    
    sprintf(query,
        "SELECT id FROM test_sessions "
        "WHERE room_id = %d AND user_id = %d ORDER BY id DESC LIMIT 1",
        room_id, user_id);
    
    execute_query(query);
    res = mysql_store_result(conn);
    
    if ((row = mysql_fetch_row(res)) != NULL)
    {
        session_id = atoi(row[0]);
        mysql_free_result(res);
        return session_id;
    }
    
    mysql_free_result(res);
    return 0;
}
int save_user_answer(int session_id, int question_order, char user_answer, int is_correct)
{
    char query[512];
    sprintf(query,
        "INSERT INTO user_answers (session_id, question_order, user_answer, is_correct) "
        "VALUES (%d, %d, '%c', %d) "
        "ON DUPLICATE KEY UPDATE user_answer='%c', is_correct=%d, answered_at=CURRENT_TIMESTAMP",
        session_id, question_order, user_answer, is_correct,
        user_answer, is_correct);
    execute_query(query);
    return 1;
}

int is_test_completed(int room_id, int user_id)
{
    MYSQL_RES *res;
    char query[256];
    int completed = 0;
    
    sprintf(query, "SELECT id FROM completed_tests WHERE room_id = %d AND user_id = %d", room_id, user_id);
    execute_query(query);
    res = mysql_store_result(conn);
    
    if (res && mysql_num_rows(res) > 0)
    {
        completed = 1;
    }
    
    if (res) mysql_free_result(res);
    return completed;
}

int handle_new_room_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    // Protocol: is_public|total_time_minute|topic_selection|open_time|close_time|type
    Message msg;
    char *saveptr;
    char *token_pub = strtok_r(msg_data, "|", &saveptr);
    char *token_time = strtok_r(NULL, "|", &saveptr);
    char *topic_selection = strtok_r(NULL, "|", &saveptr);
    char *open_time = strtok_r(NULL, "|", &saveptr);
    char *close_time = strtok_r(NULL, "|", &saveptr);
    char *token_type = strtok_r(NULL, "|", &saveptr);

    if (!token_pub || !token_time || !topic_selection || !open_time || !close_time) {
        msg.type = NEW_ROOM_FAILED;
        strcpy(msg.value, "INVALID_FORMAT");
        send(conn_fd, &msg, sizeof(msg), 0);
        return NEW_ROOM_FAILED;
    }

    bool is_public = atoi(token_pub);
    int total_time = atoi(token_time) * 60;
    int type = token_type ? atoi(token_type) : 0; // Default 0 (Normal)

    // Thay thế '_' ngược lại thành ' ' để MySQL hiểu đúng định dạng DATETIME
    for(int i = 0; open_time[i]; i++) if(open_time[i] == '_') open_time[i] = ' ';
    for(int i = 0; close_time[i]; i++) if(close_time[i] == '_') close_time[i] = ' ';
    
    Client *cli = find_client(conn_fd);
    if (cli == NULL || cli->login_status != AUTH)
    {
        msg.type = NEW_ROOM_FAILED;
        strcpy(msg.value, "NOT_AUTHENTICATED");
        send(conn_fd, &msg, sizeof(msg), 0);
        return NEW_ROOM_FAILED;
    }
    
    pthread_mutex_lock(&mutex);
    
    int user_id = get_user_id_by_username(cli->login_account);
    
    // Nếu là phòng Practice (type=1), xóa phòng Practice cũ của user này
    if (type == 1) {
        char del_query[256];
        sprintf(del_query, "DELETE FROM rooms WHERE owner_id = %d AND type = 1", user_id);
        execute_query(del_query);
    }
    
    int total_questions = 0;
    int *question_ids = get_random_question_ids_from_topics(topic_selection, &total_questions);
    
    if (total_questions == 0) {
        pthread_mutex_unlock(&mutex);
        free(question_ids);
        msg.type = NEW_ROOM_FAILED;
        strcpy(msg.value, "NO_QUESTIONS_FOUND");
        send(conn_fd, &msg, sizeof(msg), 0);
        return NEW_ROOM_FAILED;
    }

    char *room_code = generate_room_code();
    int room_id = create_room_in_db(user_id, is_public, total_time, total_questions, room_code, open_time, close_time, type);
    
    save_room_questions_to_db(room_id, question_ids, total_questions);
    free(question_ids);
    
    cli->room_id = room_id;
    
    pthread_mutex_unlock(&mutex);
    
    msg.type = NEW_ROOM_SUCCESS;
    sprintf(msg.data_type, "string");
    sprintf(msg.value, "%d|%s|%d", room_id, room_code, total_questions);
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    return NEW_ROOM_SUCCESS;
}

int handle_join_room_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    Message msg;
    char room_code[20];
    strcpy(room_code, msg_data);
    
    Client *cli = find_client(conn_fd);
    if (cli == NULL || cli->login_status != AUTH)
    {
        msg.type = JOIN_ROOM_FAILED;
        strcpy(msg.value, "NOT_AUTHENTICATED");
        send(conn_fd, &msg, sizeof(msg), 0);
        return JOIN_ROOM_FAILED;
    }
    
    pthread_mutex_lock(&mutex);
    
    int user_id = get_user_id_by_username(cli->login_account);
    Room room = get_room_by_code(room_code);
    
    if (room.db_room_id == 0)
    {
        pthread_mutex_unlock(&mutex);
        msg.type = JOIN_ROOM_FAILED;
        strcpy(msg.value, "ROOM_NOT_FOUND");
        send(conn_fd, &msg, sizeof(msg), 0);
        return JOIN_ROOM_FAILED;
    }
    
    // Bỏ qua kiểm tra quyền sở hữu/public vì người dùng đã có Code
    /*
    if (!can_user_join_room(room.db_room_id, user_id))
    {
        pthread_mutex_unlock(&mutex);
        msg.type = JOIN_ROOM_FAILED;
        strcpy(msg.value, "NO_PERMISSION");
        send(conn_fd, &msg, sizeof(msg), 0);
        return JOIN_ROOM_FAILED;
    }
    */
    
    cli->room_id = room.db_room_id;
    pthread_mutex_unlock(&mutex);
    
    msg.type = JOIN_ROOM_SUCCESS;
    sprintf(msg.value, "%d", room.db_room_id);
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    
    printf("[%d]: Joined room %d\n", conn_fd, room.db_room_id);
    return JOIN_ROOM_SUCCESS;
}

int handle_list_room_request(int conn_fd)
{
    Message msg;
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[1024];
    int offset = 0;
    
    Client *cli = find_client(conn_fd);
    if (cli == NULL || cli->login_status != AUTH)
    {
        msg.type = LIST_ROOM;
        strcpy(msg.value, "0\n");
        msg.length = strlen(msg.value);
        send(conn_fd, &msg, sizeof(Message), 0);
        return LIST_ROOM;
    }
    
    pthread_mutex_lock(&mutex);
    
    int user_id = get_user_id_by_username(cli->login_account);
    memset(msg.value, 0, sizeof(msg.value));
    
    sprintf(query, 
        "SELECT r.id, r.room_code, r.is_public, r.number_of_questions, r.owner_id, "
        "r.open_time, r.close_time, "
        "CASE "
        "  WHEN NOW() < r.open_time THEN 0 "
        "  WHEN NOW() BETWEEN r.open_time AND r.close_time THEN 1 "
        "  ELSE 2 "
        "END as calculated_status, NOW() "
        "FROM rooms r "
        "LEFT JOIN test_sessions ts ON r.id = ts.room_id AND ts.user_id = %d "
        "WHERE (r.is_public = 1 "
        "OR r.owner_id = %d "
        "OR ts.user_id IS NOT NULL) "
        "AND r.type = 0 "
        "GROUP BY r.id", 
        user_id, user_id);
    execute_query(query);
    res = mysql_store_result(conn);
    
    int total_rooms = mysql_num_rows(res);
    
    offset = snprintf(msg.value, BUFF_SIZE, "%d\n", total_rooms);
    if (offset < 0 || offset >= BUFF_SIZE)
        offset = BUFF_SIZE - 1;
    
    while ((row = mysql_fetch_row(res)) != NULL && offset < BUFF_SIZE - 1)
    {
        int is_owner = (atoi(row[4]) == user_id) ? 1 : 0;
        printf("[DEBUG] Room %s Status: %s Now: %s Open: %s Close: %s\n", row[1], row[7], row[8], row[5], row[6]);
        
        char open_str[30] = {0};
        char close_str[30] = {0};
        if (row[5]) { strcpy(open_str, row[5]); for(int i=0; open_str[i]; i++) if(open_str[i]==' ') open_str[i]='_'; }
        if (row[6]) { strcpy(close_str, row[6]); for(int i=0; close_str[i]; i++) if(close_str[i]==' ') close_str[i]='_'; }

        // row[0]:id, row[1]:code, row[2]:public, row[3]:num_questions, row[4]:owner_id, row[5]:open_time, row[6]:close_time, row[7]:status
        int written = snprintf(
            msg.value + offset,
            BUFF_SIZE - offset,
            "id:%s code:%s public:%s status:%s questions:%s owner:%d open:%s close:%s\n",
            row[0], row[1], row[2], row[7], row[3], is_owner, open_str, close_str);
        
        if (written < 0 || written >= BUFF_SIZE - offset)
            break;
        
        offset += written;
    }
    
    mysql_free_result(res);
    pthread_mutex_unlock(&mutex);
    
    msg.type = LIST_ROOM;
    sprintf(msg.data_type, "string");
    msg.length = strlen(msg.value);
    
    send(conn_fd, &msg, sizeof(Message), 0);
    printf("[%d]: Listed rooms\n", conn_fd);
    return LIST_ROOM;
}

int get_total_answered_questions(int session_id)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[256];
    int count = 0;
    
    sprintf(query, "SELECT COUNT(*) FROM user_answers WHERE session_id = %d", session_id);
    execute_query(query);
    res = mysql_store_result(conn);
    
    if (res && (row = mysql_fetch_row(res)) != NULL)
    {
        count = atoi(row[0]);
    }
    
    if (res) mysql_free_result(res);
    return count;
}

int get_time_remaining(int session_id)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[256];
    int time_remaining = 0;
    
    sprintf(query, "SELECT time_remaining FROM test_sessions WHERE id = %d", session_id);
    execute_query(query);
    res = mysql_store_result(conn);
    
    if (res && (row = mysql_fetch_row(res)) != NULL)
    {
        time_remaining = atoi(row[0]);
    }
    
    if (res) mysql_free_result(res);
    return time_remaining;
}

int handle_room_status_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    Message msg;
    memset(&msg, 0, sizeof(Message));
    msg.type = ROOM_STATUS;
    sprintf(msg.data_type, "string");
    
    pthread_mutex_lock(&mutex);
    

    int requested_room = atoi(msg_data); 
    Room room = get_room_from_db(requested_room);
    int user_id = get_user_id_by_username(find_client(conn_fd)->login_account);
    int isStoped = 0;
    int time_remain = 0;
    int session_id = get_test_session(requested_room, user_id);
    
    // Tính toán status thực tế từ DB
    char query[512];
    sprintf(query, "SELECT CASE "
                   "  WHEN NOW() < open_time THEN 0 "
                   "  WHEN NOW() BETWEEN open_time AND close_time THEN 1 "
                   "  ELSE 2 "
                   "END as status FROM rooms WHERE id = %d", requested_room);
    execute_query(query);
    MYSQL_RES *res = mysql_store_result(conn);
    int current_status = 2; // Default to closed
    if (res) {
        MYSQL_ROW row = mysql_fetch_row(res);
        if (row) current_status = atoi(row[0]);
        mysql_free_result(res);
    }

    if(session_id != 0){ 
        int time_rem = get_time_remaining(session_id);
        if (time_rem > 0) {
            isStoped = 1;
        } else {
            isStoped = 0;
        }
    } else {
        isStoped = 0;
    }
    
    if(isStoped){
      time_remain = get_time_remaining(session_id);
    }else{
      time_remain = room.total_time;
      
      // Logic mới: Kiểm tra nếu chưa thi nhưng sắp đến giờ đóng cửa
      // Tính thời gian từ NOW() đến close_time
      char query_time[256];
      sprintf(query_time, "SELECT TIMESTAMPDIFF(SECOND, NOW(), close_time) FROM rooms WHERE id=%d", requested_room);
      execute_query(query_time);
      MYSQL_RES *res = mysql_store_result(conn);
      if (res) {
          MYSQL_ROW row = mysql_fetch_row(res);
          if (row && row[0]) {
              int seconds_to_close = atoi(row[0]);
              printf("[DEBUG RoomStatus] ID: %d, Total: %d, SecsToClose: %d\n", requested_room, time_remain, seconds_to_close);
              // Nếu thời gian đóng cửa < thời gian quy định -> Cập nhật time_remain
              if (seconds_to_close < time_remain && seconds_to_close > 0) {
                  time_remain = seconds_to_close;
              }
          }
          mysql_free_result(res);
      }
    }
    
    // Nếu đang thi mà phòng bị đóng (quá close_time), time_remain phải bị giới hạn
    if (current_status == 1) {
        // Có thể tính toán chính xác hơn time_remain nếu muốn
    }
    
    // Format lại chuỗi thời gian (Space -> Underscore)
    for(int i=0; room.open_time[i]; i++) if(room.open_time[i]==' ') room.open_time[i]='_';
    for(int i=0; room.close_time[i]; i++) if(room.close_time[i]==' ') room.close_time[i]='_';

    int status = current_status;
    int completed = is_test_completed(requested_room, user_id);

    // Parsing theo format Server mới:
    // "total_time:%d questions:%d isStoped:%d time_remain:%d code:%s public:%d owner:%d status:%d open:%s close:%s completed:%d"
    sprintf(msg.value, "total_time:%d questions:%d isStoped:%d time_remain:%d code:%s public:%d owner:%d status:%d open:%s close:%s completed:%d", 
            room.total_time, room.number_of_questions, isStoped, time_remain, room.room_code, room.is_public, (room.owner_id == user_id), status, room.open_time, room.close_time, completed);
    
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(Message), 0);
    pthread_mutex_unlock(&mutex);
    return ROOM_STATUS;
}

int handle_time_remain_request(int conn_fd, char msg_data[BUFF_SIZE]){
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = TIME_REMAIN;
  sprintf(msg.data_type, "string");

  pthread_mutex_lock(&mutex);

  int room_id = atoi(msg_data);
  int user_id = get_user_id_by_username(find_client(conn_fd)->login_account);
  int session_id = get_test_session(room_id, user_id);
  int time_remaining = get_time_remaining(session_id);
  if(time_remaining == 0){
    time_remaining = get_room_from_db(room_id).total_time;
  }
  snprintf(msg.value, BUFF_SIZE,
      "%d",
      time_remaining);
  printf("[LOG]: Time remaining: %s\n", msg.value);
  pthread_mutex_unlock(&mutex);

  msg.length = strlen(msg.value);
  send(conn_fd, &msg, sizeof(Message), 0);

  return TIME_REMAIN;
}

int delete_user_answers(int session_id){
  char query[256];
  sprintf(query, "DELETE FROM user_answers WHERE session_id = %d", session_id);
  execute_query(query);
  return 1;
}
  
int handle_test_request(int conn_fd, char msg_data[BUFF_SIZE],int isResume){
  Message msg;
  char str[100];
  int room_id = atoi(msg_data);
  int point = 0;

  pthread_mutex_lock(&mutex);
  Room room = get_room_from_db(room_id);
  
  // Tính thời gian thực tế cho phép (MIN của total_time và thời gian đến lúc đóng cửa)
  int actual_time = room.total_time;
  
  char query_time[256];
  sprintf(query_time, "SELECT TIMESTAMPDIFF(SECOND, NOW(), close_time) FROM rooms WHERE id=%d", room_id);
  execute_query(query_time);
  MYSQL_RES *res = mysql_store_result(conn);
  if (res) {
      MYSQL_ROW row = mysql_fetch_row(res);
      if (row && row[0]) {
          int seconds_to_close = atoi(row[0]);
          // Nếu có close_time và thời gian đóng cửa < thời gian làm bài -> Giới hạn lại
          if (seconds_to_close < actual_time) {
              actual_time = seconds_to_close;
          }
      }
      mysql_free_result(res);
  }
  
  pthread_mutex_unlock(&mutex);
  
  // Nếu đã quá giờ (actual_time <= 0) -> chặn luôn
  if (actual_time <= 0) {
      msg.type = END; 
      strcpy(msg.value, "0"); // 0 điểm
      send(conn_fd, &msg, sizeof(msg), 0);
      return 0;
  }

  int total_time = actual_time;
  int user_id = get_user_id_by_username(find_client(conn_fd)->login_account);
  
  // Chặn thi lại nếu là phòng Normal (type=0) và đã hoàn thành
  if (room.type == 0 && is_test_completed(room_id, user_id)) {
      msg.type = NEW_ROOM_FAILED; // Hoặc một type lỗi phù hợp
      strcpy(msg.value, "Bạn đã hoàn thành bài thi này và không thể thi lại.");
      send(conn_fd, &msg, sizeof(msg), 0);
      return 0;
  }

  create_test_session(room_id, user_id, total_time);
  if(!isResume){
    delete_user_answers(get_test_session(room_id, user_id));
  }
  int session_id = get_test_session(room_id, user_id);
  int number_of_questions = room.number_of_questions;
  int re;
  int ques_id = 0 ;

  while (1)
  {
initQuestion:
    msg.type = QUESTION;
    sprintf(str, "%d", ques_id + 1);
    Question questions = get_question_by_room_and_order(room_id, ques_id + 1);
    char user_answer = get_user_answer_for_question(session_id, ques_id + 1);
    strcpy(msg.value, str);
    strcat(msg.value, "|");
    strcat(msg.value, questions.content);
    strcat(msg.value, "|");
    strcat(msg.value, questions.optionA);
    strcat(msg.value, "|");
    strcat(msg.value, questions.optionB);
    strcat(msg.value, "|");
    strcat(msg.value, questions.optionC);
    strcat(msg.value, "|");
    strcat(msg.value, questions.optionD);
    strcat(msg.value, "|");
    str[0] = user_answer;
    str[1] = '\0';
    strcat(msg.value, str);
    send(conn_fd, &msg, sizeof(msg), 0);

recvLabel:
    recv(conn_fd, &msg, sizeof(msg), 0);

    switch (msg.type)
    {
    case OVER_TIME:
    case CHOICE_ANSWER:
      re = handle_do_test(msg, conn_fd, &questions, ques_id, number_of_questions, session_id, ques_id + 1, room_id);
      if(re == 0) continue;
      return 0;
    case CHANGE_QUESTION:
      handle_do_test(msg, conn_fd, &questions, ques_id, number_of_questions, session_id, ques_id + 1, room_id);
      ques_id--;
      goto initQuestion;
    case CHOICE_QUESTION:
      {
        int chosen_question = atoi(msg.value);
        if(chosen_question < 1 || chosen_question > number_of_questions){
          goto recvLabel;
        }else{
          ques_id = chosen_question - 1;
          goto initQuestion;
        }
      }
    case END:
      handle_do_test(msg, conn_fd, &questions, ques_id, number_of_questions, session_id, ques_id + 1, room_id);
      return 0;
    case STOP_TEST:
      handle_do_test(msg, conn_fd, &questions, ques_id, number_of_questions, session_id, ques_id + 1, room_id);
      return 0;
    default:
      break;
    }
  }
  return 1;
}

char get_user_answer_for_question(int session_id, int question_order){
  MYSQL_RES *res;
  MYSQL_ROW row;
  char query[256];
  char answer = 0;

  sprintf(query, "SELECT user_answer FROM user_answers "
                 "WHERE session_id = %d AND question_order = %d",
                 session_id, question_order);
  execute_query(query);
  res = mysql_store_result(conn);

  if ((row = mysql_fetch_row(res)) != NULL)
  {
    answer = row[0][0];
  }

  mysql_free_result(res);
  printf("[LOG]:answer=%c session_id=%d question_order=%d\n", answer, session_id, question_order);
  return answer;
}

int get_point(int session_id){
  printf("[LOG]:Start get_point()\n");
  MYSQL_RES *res;
  MYSQL_ROW row;
  char query[256];
  int point = 0;

  sprintf(query, "SELECT SUM(is_correct) FROM user_answers WHERE session_id = %d", session_id);
  execute_query(query);
  res = mysql_store_result(conn);

  if ((row = mysql_fetch_row(res)) != NULL)
  {
    if (row[0] != NULL) {
        point = atoi(row[0]);
    } else {
        point = 0;
    }
  }

  mysql_free_result(res);
  printf("[LOG]:End get_point() with point=%d\n", point);
  return point;
}

int handle_do_test(Message msg, int conn_fd, Question *question, int id, int total_questions, int session_id, int ques_order, int room_id){
  char str[100];
  char answer;

  switch (msg.type)
  {
  case OVER_TIME:
    printf("[%d]: Time over for user in room %d\n", conn_fd, room_id);
    break;
  case END:
    {
      msg.type = END;
      int point=get_point(session_id);
      
      // Lưu kết quả vào bảng completed_tests
      Client *cli = find_client(conn_fd);
      if (cli != NULL) {
          int user_id = get_user_id_by_username(cli->login_account);
          save_completed_test(room_id, user_id, point, total_questions);
      }
      
      delete_user_answers(session_id);
      update_test_session(session_id, 0); // Đánh dấu đã xong bằng cách set time=0
      sprintf(str,"%d",point);
      strcpy(msg.value,str);
      send(conn_fd, &msg, sizeof(msg), 0);
      printf("[%d]: User submit test, score: %d/%d\n", conn_fd, point, total_questions);
    }
    break;
  case CHOICE_ANSWER:
    {
      answer = toupper(msg.value[0]);
      char correct = toupper(question->correct);
      if (isdigit((unsigned char)correct))
        correct = 'A' + (correct - '1');
      save_user_answer(session_id,ques_order, answer, (answer == correct) ? 1 : 0);
        return 0;
    }
    break;
  case CHANGE_QUESTION:
    break;
  case STOP_TEST:
    char val[100];
    strcpy(val, msg.value);
    int time_remaining = atoi(strtok(val, " "));
    printf("[LOG]:time_remaining=%d\n", time_remaining);
    update_test_session(session_id, time_remaining); 
    msg.type = STOP_TEST;
    send(conn_fd, &msg, sizeof(msg), 0);
    break;
  default:
    break;
  }
  return 1;
}

int handle_list_topics_request(int conn_fd)
{
    Message msg;
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[1024];
    int offset = 0;
    
    Client *cli = find_client(conn_fd);
    if (cli == NULL || cli->login_status != AUTH)
    {
        msg.type = LIST_TOPICS;
        strcpy(msg.value, "0\n");
        msg.length = strlen(msg.value);
        send(conn_fd, &msg, sizeof(Message), 0);
        return LIST_TOPICS;
    }
    
    pthread_mutex_lock(&mutex);
    
    int user_id = get_user_id_by_username(cli->login_account);
    memset(msg.value, 0, sizeof(msg.value));
    
    sprintf(query, 
        "SELECT t.id, t.name, t.owner_id, t.is_public, COUNT(q.id) as question_count, u.username "
        "FROM topics t "
        "LEFT JOIN questions q ON t.id = q.topic_id "
        "JOIN users u ON t.owner_id = u.id "
        "WHERE t.is_public = 1 OR t.owner_id = %d "
        "GROUP BY t.id, t.name, t.owner_id, t.is_public, u.username", 
        user_id);
        
    execute_query(query);
    res = mysql_store_result(conn);
    
    int total_topics = mysql_num_rows(res);
    
    offset = snprintf(msg.value, BUFF_SIZE, "%d\n", total_topics);
    
    while ((row = mysql_fetch_row(res)) != NULL && offset < BUFF_SIZE - 1)
    {
        int is_owner = (atoi(row[2]) == user_id) ? 1 : 0;
        int written = snprintf(
            msg.value + offset,
            BUFF_SIZE - offset,
            "%s|%s|%d|%s|%s|%s\n", // id|name|is_owner|is_public|count|owner_name
            row[0], row[1], is_owner, row[3], row[4], row[5]);
        
        if (written < 0 || written >= BUFF_SIZE - offset)
            break;
        
        offset += written;
    }
    
    mysql_free_result(res);
    pthread_mutex_unlock(&mutex);
    
    msg.type = LIST_TOPICS;
    sprintf(msg.data_type, "string");
    msg.length = strlen(msg.value);
    
    send(conn_fd, &msg, sizeof(Message), 0);
    printf("[%d]: Listed topics\n", conn_fd);
    return LIST_TOPICS;
}

int handle_list_questions_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    Message msg;
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[2048]; // Tăng buffer cho nội dung câu hỏi
    int offset = 0;
    int topic_id = atoi(msg_data);
    
    Client *cli = find_client(conn_fd);
    if (cli == NULL || cli->login_status != AUTH)
    {
        msg.type = LIST_QUESTIONS;
        strcpy(msg.value, "0\n");
        msg.length = strlen(msg.value);
        send(conn_fd, &msg, sizeof(Message), 0);
        return LIST_QUESTIONS;
    }
    
    pthread_mutex_lock(&mutex);
    
    memset(msg.value, 0, sizeof(msg.value));
    
    sprintf(query, 
        "SELECT id, content, optionA, optionB, optionC, optionD, correct "
        "FROM questions WHERE topic_id = %d", 
        topic_id);
        
    execute_query(query);
    res = mysql_store_result(conn);
    
    int total_questions = mysql_num_rows(res);
    
    offset = snprintf(msg.value, BUFF_SIZE, "%d\n", total_questions);
    
    while ((row = mysql_fetch_row(res)) != NULL && offset < BUFF_SIZE - 1)
    {
        int written = snprintf(
            msg.value + offset,
            BUFF_SIZE - offset,
            "%s|%s|%s|%s|%s|%s|%s\n", // id|content|A|B|C|D|Correct
            row[0], row[1], row[2], row[3], row[4], row[5], row[6]);
        
        if (written < 0 || written >= BUFF_SIZE - offset)
            break;
        
        offset += written;
    }
    
    mysql_free_result(res);
    pthread_mutex_unlock(&mutex);
    
    msg.type = LIST_QUESTIONS;
    sprintf(msg.data_type, "string");
    msg.length = strlen(msg.value);
    
    send(conn_fd, &msg, sizeof(Message), 0);
    printf("[%d]: Listed questions for topic %d\n", conn_fd, topic_id);
    return LIST_QUESTIONS;
}

int handle_create_topic_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    // Format: TopicName|IsPublic (1 or 0)
    Message msg;
    char *saveptr;
    char *name = strtok_r(msg_data, "|", &saveptr);
    char *is_public_str = strtok_r(NULL, "|", &saveptr);
    
    if (!name || !is_public_str) {
        msg.type = CREATE_TOPIC_FAILED;
        strcpy(msg.value, "INVALID_FORMAT");
        send(conn_fd, &msg, sizeof(msg), 0);
        return CREATE_TOPIC_FAILED;
    }
    
    int is_public = atoi(is_public_str);
    Client *cli = find_client(conn_fd);
    
    pthread_mutex_lock(&mutex);
    int user_id = get_user_id_by_username(cli->login_account);
    
    char query[512];
    sprintf(query, "INSERT INTO topics (name, owner_id, is_public) VALUES ('%s', %d, %d)", 
            name, user_id, is_public);
            
    if (mysql_query(conn, query)) {
        pthread_mutex_unlock(&mutex);
        msg.type = CREATE_TOPIC_FAILED;
        strcpy(msg.value, "DB_ERROR");
        send(conn_fd, &msg, sizeof(msg), 0);
        return CREATE_TOPIC_FAILED;
    }
    
    int new_topic_id = mysql_insert_id(conn);
    pthread_mutex_unlock(&mutex);
    
    msg.type = CREATE_TOPIC_SUCCESS;
    sprintf(msg.value, "%d", new_topic_id); // Return the new Topic ID
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    
    printf("[%d]: Created topic '%s' (ID: %d)\n", conn_fd, name, new_topic_id);
    return CREATE_TOPIC_SUCCESS;
}

int handle_add_question_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    // Format: TopicID|Content|OptA|OptB|OptC|OptD|Correct
    Message msg;
    char *saveptr;
    
    char *topic_id_str = strtok_r(msg_data, "|", &saveptr);
    char *content = strtok_r(NULL, "|", &saveptr);
    char *optA = strtok_r(NULL, "|", &saveptr);
    char *optB = strtok_r(NULL, "|", &saveptr);
    char *optC = strtok_r(NULL, "|", &saveptr);
    char *optD = strtok_r(NULL, "|", &saveptr);
    char *correct = strtok_r(NULL, "|", &saveptr);
    
    if (!topic_id_str || !content || !optA || !optB || !optC || !optD || !correct) {
        msg.type = ADD_QUESTION_FAILED;
        strcpy(msg.value, "INVALID_FORMAT");
        send(conn_fd, &msg, sizeof(msg), 0);
        return ADD_QUESTION_FAILED;
    }

    Client *cli = find_client(conn_fd);
    
    pthread_mutex_lock(&mutex);
    
    // Verify ownership
    int user_id = get_user_id_by_username(cli->login_account);
    int topic_id = atoi(topic_id_str);
    
    // Check if user owns the topic
    char query_check[256];
    sprintf(query_check, "SELECT id FROM topics WHERE id=%d AND owner_id=%d", topic_id, user_id);
    execute_query(query_check);
    MYSQL_RES *res = mysql_store_result(conn);
    if (mysql_num_rows(res) == 0) {
        mysql_free_result(res);
        pthread_mutex_unlock(&mutex);
        msg.type = ADD_QUESTION_FAILED;
        strcpy(msg.value, "NOT_OWNER");
        send(conn_fd, &msg, sizeof(msg), 0);
        return ADD_QUESTION_FAILED;
    }
    mysql_free_result(res);

    char query[2048]; // Increase buffer for content
    sprintf(query, 
        "INSERT INTO questions (topic_id, content, optionA, optionB, optionC, optionD, correct) "
        "VALUES (%d, '%s', '%s', '%s', '%s', '%s', '%s')",
        topic_id, content, optA, optB, optC, optD, correct);
            
    if (mysql_query(conn, query)) {
        pthread_mutex_unlock(&mutex);
        msg.type = ADD_QUESTION_FAILED;
        strcpy(msg.value, "DB_ERROR");
        send(conn_fd, &msg, sizeof(msg), 0);
        return ADD_QUESTION_FAILED;
    }
    
    pthread_mutex_unlock(&mutex);
    
    msg.type = ADD_QUESTION_SUCCESS;
    strcpy(msg.value, "OK");
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    
    return ADD_QUESTION_SUCCESS;
}

int handle_edit_topic_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    // Format: TopicID|NewName|IsPublic
    Message msg;
    char *saveptr;
    char *id_str = strtok_r(msg_data, "|", &saveptr);
    char *name = strtok_r(NULL, "|", &saveptr);
    char *is_public_str = strtok_r(NULL, "|", &saveptr);

    if (!id_str || !name || !is_public_str) {
        msg.type = EDIT_TOPIC_FAILED;
        strcpy(msg.value, "INVALID_FORMAT");
        send(conn_fd, &msg, sizeof(msg), 0);
        return EDIT_TOPIC_FAILED;
    }

    int topic_id = atoi(id_str);
    int is_public = atoi(is_public_str);
    Client *cli = find_client(conn_fd);
    
    pthread_mutex_lock(&mutex);
    int user_id = get_user_id_by_username(cli->login_account);

    // Check ownership
    char query_check[256];
    sprintf(query_check, "SELECT id FROM topics WHERE id=%d AND owner_id=%d", topic_id, user_id);
    execute_query(query_check);
    MYSQL_RES *res = mysql_store_result(conn);
    if (mysql_num_rows(res) == 0) {
        mysql_free_result(res);
        pthread_mutex_unlock(&mutex);
        msg.type = EDIT_TOPIC_FAILED;
        strcpy(msg.value, "NOT_OWNER");
        send(conn_fd, &msg, sizeof(msg), 0);
        return EDIT_TOPIC_FAILED;
    }
    mysql_free_result(res);

    char query[512];
    sprintf(query, "UPDATE topics SET name='%s', is_public=%d WHERE id=%d", name, is_public, topic_id);
    if (mysql_query(conn, query)) {
        pthread_mutex_unlock(&mutex);
        msg.type = EDIT_TOPIC_FAILED;
        strcpy(msg.value, "DB_ERROR");
        send(conn_fd, &msg, sizeof(msg), 0);
        return EDIT_TOPIC_FAILED;
    }
    pthread_mutex_unlock(&mutex);

    msg.type = EDIT_TOPIC_SUCCESS;
    strcpy(msg.value, "OK");
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    return EDIT_TOPIC_SUCCESS;
}

int handle_delete_topic_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    // Format: TopicID
    Message msg;
    int topic_id = atoi(msg_data);
    Client *cli = find_client(conn_fd);

    pthread_mutex_lock(&mutex);
    int user_id = get_user_id_by_username(cli->login_account);

    // Check ownership
    char query_check[256];
    sprintf(query_check, "SELECT id FROM topics WHERE id=%d AND owner_id=%d", topic_id, user_id);
    execute_query(query_check);
    MYSQL_RES *res = mysql_store_result(conn);
    if (mysql_num_rows(res) == 0) {
        mysql_free_result(res);
        pthread_mutex_unlock(&mutex);
        msg.type = DELETE_TOPIC_FAILED;
        strcpy(msg.value, "NOT_OWNER");
        send(conn_fd, &msg, sizeof(msg), 0);
        return DELETE_TOPIC_FAILED;
    }
    mysql_free_result(res);

    // Delete topic
    char query[256];
    sprintf(query, "DELETE FROM topics WHERE id=%d", topic_id);
    if (mysql_query(conn, query)) {
        pthread_mutex_unlock(&mutex);
        msg.type = DELETE_TOPIC_FAILED;
        strcpy(msg.value, "DB_ERROR");
        send(conn_fd, &msg, sizeof(msg), 0);
        return DELETE_TOPIC_FAILED;
    }
    pthread_mutex_unlock(&mutex);

    msg.type = DELETE_TOPIC_SUCCESS;
    strcpy(msg.value, "OK");
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    return DELETE_TOPIC_SUCCESS;
}

int handle_delete_question_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    // Format: QuestionID
    Message msg;
    int question_id = atoi(msg_data);
    Client *cli = find_client(conn_fd);

    pthread_mutex_lock(&mutex);
    int user_id = get_user_id_by_username(cli->login_account);

    // Check ownership (via Topic)
    char query_check[512];
    sprintf(query_check, 
        "SELECT q.id FROM questions q "
        "JOIN topics t ON q.topic_id = t.id "
        "WHERE q.id=%d AND t.owner_id=%d", question_id, user_id);
    execute_query(query_check);
    MYSQL_RES *res = mysql_store_result(conn);
    if (mysql_num_rows(res) == 0) {
        mysql_free_result(res);
        pthread_mutex_unlock(&mutex);
        msg.type = DELETE_QUESTION_FAILED;
        strcpy(msg.value, "NOT_OWNER");
        send(conn_fd, &msg, sizeof(msg), 0);
        return DELETE_QUESTION_FAILED;
    }
    mysql_free_result(res);

    char query[256];
    sprintf(query, "DELETE FROM questions WHERE id=%d", question_id);
    if (mysql_query(conn, query)) {
        pthread_mutex_unlock(&mutex);
        msg.type = DELETE_QUESTION_FAILED;
        strcpy(msg.value, "DB_ERROR");
        send(conn_fd, &msg, sizeof(msg), 0);
        return DELETE_QUESTION_FAILED;
    }
    pthread_mutex_unlock(&mutex);

    msg.type = DELETE_QUESTION_SUCCESS;
    strcpy(msg.value, "OK");
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    return DELETE_QUESTION_SUCCESS;
}

int handle_edit_question_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    // Format: QuestionID|Content|A|B|C|D|Correct
    Message msg;
    char *saveptr;
    char *id_str = strtok_r(msg_data, "|", &saveptr);
    char *content = strtok_r(NULL, "|", &saveptr);
    char *optA = strtok_r(NULL, "|", &saveptr);
    char *optB = strtok_r(NULL, "|", &saveptr);
    char *optC = strtok_r(NULL, "|", &saveptr);
    char *optD = strtok_r(NULL, "|", &saveptr);
    char *correct = strtok_r(NULL, "|", &saveptr);

    if (!id_str || !content || !optA || !optB || !optC || !optD || !correct) {
        msg.type = EDIT_QUESTION_FAILED;
        strcpy(msg.value, "INVALID_FORMAT");
        send(conn_fd, &msg, sizeof(msg), 0);
        return EDIT_QUESTION_FAILED;
    }

    int q_id = atoi(id_str);
    Client *cli = find_client(conn_fd);

    pthread_mutex_lock(&mutex);
    int user_id = get_user_id_by_username(cli->login_account);

    // Check ownership
    char query_check[512];
    sprintf(query_check, 
        "SELECT q.id FROM questions q "
        "JOIN topics t ON q.topic_id = t.id "
        "WHERE q.id=%d AND t.owner_id=%d", q_id, user_id);
    execute_query(query_check);
    MYSQL_RES *res = mysql_store_result(conn);
    if (mysql_num_rows(res) == 0) {
        mysql_free_result(res);
        pthread_mutex_unlock(&mutex);
        msg.type = EDIT_QUESTION_FAILED;
        strcpy(msg.value, "NOT_OWNER");
        send(conn_fd, &msg, sizeof(msg), 0);
        return EDIT_QUESTION_FAILED;
    }
    mysql_free_result(res);

    char query[2048];
    sprintf(query, 
        "UPDATE questions SET content='%s', optionA='%s', optionB='%s', optionC='%s', optionD='%s', correct='%s' "
        "WHERE id=%d",
        content, optA, optB, optC, optD, correct, q_id);
    
    if (mysql_query(conn, query)) {
        pthread_mutex_unlock(&mutex);
        msg.type = EDIT_QUESTION_FAILED;
        strcpy(msg.value, "DB_ERROR");
        send(conn_fd, &msg, sizeof(msg), 0);
        return EDIT_QUESTION_FAILED;
    }
    pthread_mutex_unlock(&mutex);

    msg.type = EDIT_QUESTION_SUCCESS;
    strcpy(msg.value, "OK");
    msg.length = strlen(msg.value);
    send(conn_fd, &msg, sizeof(msg), 0);
    return EDIT_QUESTION_SUCCESS;
}

int is_number(const char *s)
{
  while (*s != '\0')
  {
    if (!isdigit((unsigned char)*s))
      return 0; // string is not number
    s++;
  }
  return 1; // string is number
}

int login(int conn_fd, char msg_data[BUFF_SIZE])
{
  MYSQL_RES *res;
  MYSQL_ROW row;

  Client *cli = head_client, *tmp = head_client;
  char username[50], password[50];
  char query[100];
  int re = -1;

  strcpy(username, strtok(msg_data, " "));
  strcpy(password, strtok(NULL, " "));

  while (cli->conn_fd != conn_fd && cli != NULL)
    cli = cli->next;
  sprintf(query, "SELECT * FROM users WHERE username = '%s'", username);
  execute_query(query);
  res = mysql_use_result(conn);
  if ((row = mysql_fetch_row(res)) == NULL)
  {
    re = ACCOUNT_NOT_EXIST;
  }
  else
  {
    if (strcmp(row[2], password) == 0){
      if (strcmp(row[3], "1") == 0){
        while (tmp != NULL)
        {
          if (strcmp(tmp->login_account, username) == 0 && tmp->login_status == AUTH)
          {
            re = LOGGED_IN;
            break;
          }
          tmp = tmp->next;
        }
        if (re != LOGGED_IN)
        {
          strcpy(cli->login_account, username);
          cli->login_status = AUTH;
          re = LOGIN_SUCCESS;
        }
      }
      else
        re = ACCOUNT_BLOCKED;
    }
    else
      re = WRONG_PASSWORD;
  }

  mysql_free_result(res);
  return re;
}

int signup(char username[], char password[])
{
  MYSQL_RES *res;
  MYSQL_ROW row;

  char query[100];
  int re;

  sprintf(query, "SELECT * FROM users WHERE username = '%s'", username);
  execute_query(query);
  res = mysql_use_result(conn);
  if ((row = mysql_fetch_row(res)) == NULL)
  {
    mysql_free_result(res);
    sprintf(query, "INSERT INTO users(username, password, status) VALUES('%s', '%s', 1)", username, password);
    execute_query(query);
    res = mysql_use_result(conn);
    re = SIGNUP_SUCCESS;
  }
  else
    re = ACCOUNT_EXIST;

  mysql_free_result(res);
  return re;
}

// Lưu kết quả bài thi hoàn thành
int save_completed_test(int room_id, int user_id, int score, int total_questions)
{
    char query[512];
    sprintf(query,
        "INSERT INTO completed_tests (room_id, user_id, score, total_questions) "
        "VALUES (%d, %d, %d, %d)",
        room_id, user_id, score, total_questions);
    execute_query(query);
    return mysql_insert_id(conn);
}

// Handler lấy thống kê điểm của phòng thi (cho người tạo phòng)
int handle_room_statistics_request(int conn_fd, char msg_data[BUFF_SIZE])
{
    Message msg;
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[1024];
    int offset = 0;
    int room_id = atoi(msg_data);
    
    Client *cli = find_client(conn_fd);
    if (cli == NULL || cli->login_status != AUTH)
    {
        msg.type = GET_ROOM_STATISTICS;
        strcpy(msg.value, "0\n");
        msg.length = strlen(msg.value);
        send(conn_fd, &msg, sizeof(Message), 0);
        return GET_ROOM_STATISTICS;
    }
    
    pthread_mutex_lock(&mutex);
    
    int user_id = get_user_id_by_username(cli->login_account);
    Room room = get_room_from_db(room_id);
    
    // Kiểm tra quyền: chỉ owner mới xem được
    if (room.owner_id != user_id) {
        pthread_mutex_unlock(&mutex);
        msg.type = GET_ROOM_STATISTICS;
        strcpy(msg.value, "-1\nNOT_OWNER");
        msg.length = strlen(msg.value);
        send(conn_fd, &msg, sizeof(Message), 0);
        return GET_ROOM_STATISTICS;
    }
    
    memset(msg.value, 0, sizeof(msg.value));
    
    // Lấy tất cả kết quả bài thi của phòng này
    sprintf(query, 
        "SELECT ct.id, u.username, ct.score, ct.total_questions, ct.completed_at "
        "FROM completed_tests ct "
        "JOIN users u ON ct.user_id = u.id "
        "WHERE ct.room_id = %d "
        "ORDER BY ct.completed_at DESC",
        room_id);
    
    execute_query(query);
    res = mysql_store_result(conn);
    
    int total_records = mysql_num_rows(res);
    
    offset = snprintf(msg.value, BUFF_SIZE, "%d\n", total_records);
    
    while ((row = mysql_fetch_row(res)) != NULL && offset < BUFF_SIZE - 1)
    {
        // Format: id|username|score|total|completed_at
        int written = snprintf(
            msg.value + offset,
            BUFF_SIZE - offset,
            "%s|%s|%s|%s|%s\n",
            row[0], row[1], row[2], row[3], row[4]);
        
        if (written < 0 || written >= BUFF_SIZE - offset)
            break;
        
        offset += written;
    }
    
    mysql_free_result(res);
    pthread_mutex_unlock(&mutex);
    
    msg.type = GET_ROOM_STATISTICS;
    sprintf(msg.data_type, "string");
    msg.length = strlen(msg.value);
    
    send(conn_fd, &msg, sizeof(Message), 0);
    printf("[%d]: Room statistics requested for room %d\n", conn_fd, room_id);
    return GET_ROOM_STATISTICS;
}

// Handler lấy lịch sử thi của user
int handle_user_history_request(int conn_fd)
{
    Message msg;
    MYSQL_RES *res;
    MYSQL_ROW row;
    char query[1024];
    int offset = 0;
    
    Client *cli = find_client(conn_fd);
    if (cli == NULL || cli->login_status != AUTH)
    {
        msg.type = GET_USER_HISTORY;
        strcpy(msg.value, "0\n");
        msg.length = strlen(msg.value);
        send(conn_fd, &msg, sizeof(Message), 0);
        return GET_USER_HISTORY;
    }
    
    pthread_mutex_lock(&mutex);
    
    int user_id = get_user_id_by_username(cli->login_account);
    memset(msg.value, 0, sizeof(msg.value));
    
    // Lấy lịch sử thi của user
    sprintf(query, 
        "SELECT ct.id, r.room_code, ct.score, ct.total_questions, ct.completed_at "
        "FROM completed_tests ct "
        "JOIN rooms r ON ct.room_id = r.id "
        "WHERE ct.user_id = %d "
        "ORDER BY ct.completed_at DESC",
        user_id);
    
    execute_query(query);
    res = mysql_store_result(conn);
    
    int total_records = mysql_num_rows(res);
    
    offset = snprintf(msg.value, BUFF_SIZE, "%d\n", total_records);
    
    while ((row = mysql_fetch_row(res)) != NULL && offset < BUFF_SIZE - 1)
    {
        // Format: id|room_code|score|total|completed_at
        int written = snprintf(
            msg.value + offset,
            BUFF_SIZE - offset,
            "%s|%s|%s|%s|%s\n",
            row[0], row[1], row[2], row[3], row[4]);
        
        if (written < 0 || written >= BUFF_SIZE - offset)
            break;
        
        offset += written;
    }
    
    mysql_free_result(res);
    pthread_mutex_unlock(&mutex);
    
    msg.type = GET_USER_HISTORY;
    sprintf(msg.data_type, "string");
    msg.length = strlen(msg.value);
    
    send(conn_fd, &msg, sizeof(Message), 0);
    printf("[%d]: User history requested\n", conn_fd);
    return GET_USER_HISTORY;
}

void *thread_start(void *client_fd)
{
  pthread_detach(pthread_self());
  
  int recvBytes, sendBytes, re;
  Message msg;
  int conn_fd = *((int *)client_fd);
  Client *cli = head_client;
  
  while (cli->conn_fd != conn_fd && cli != NULL)
  cli = cli->next;

  while ((recvBytes = recv(conn_fd, &msg, sizeof(msg), 0)) > 0)
  {
    if (msg.type == DISCONNECT)
    {
      recvBytes = 0;
      break;
    }

    switch (cli->login_status)
    {
    case AUTH:
      switch (msg.type)
      {
      case CHANGE_PASSWORD:
        break;
      case PLAY_ALONE:
        printf("[%d]: %s start test (play alone)\n", conn_fd, cli->login_account);
        handle_test_request(conn_fd, msg.value,0);
        break;
      case RESUME_TEST:
        printf("[%d]: %s resume test\n", conn_fd, cli->login_account);
        handle_test_request(conn_fd, msg.value,1);
        break;
      case NEW_ROOM:
        printf("[%d]: %s request to create new room\n", conn_fd, cli->login_account);
        re = handle_new_room_request(conn_fd, msg.value);;
        if(re == NEW_ROOM_SUCCESS)
        {
          msg.type = NEW_ROOM_SUCCESS;
          printf("[%d]: Created new room successfully!\n", conn_fd);
          send(conn_fd, &msg, sizeof(msg), 0);
        }
        else if(re == NEW_ROOM_FAILED)
        {
          msg.type = NEW_ROOM_FAILED;
          printf("[%d]: Failed to create new room!\n", conn_fd);
          send(conn_fd, &msg, sizeof(msg), 0);
        }
        break;
      case JOIN_ROOM:
        printf("[%d]: %s request to join room\n", conn_fd, cli->login_account);
        handle_join_room_request(conn_fd, msg.value);
        break;
      case LIST_ROOM:
        printf("[%d]: %s request to list rooms\n", conn_fd, cli->login_account);
        handle_list_room_request(conn_fd);
        break;
      case LIST_TOPICS:
        printf("[%d]: %s request to list topics\n", conn_fd, cli->login_account);
        handle_list_topics_request(conn_fd);
        break;
      case LIST_QUESTIONS:
        printf("[%d]: %s request to list questions\n", conn_fd, cli->login_account);
        handle_list_questions_request(conn_fd, msg.value);
        break;
      case CREATE_TOPIC:
        printf("[%d]: %s request to create topic\n", conn_fd, cli->login_account);
        handle_create_topic_request(conn_fd, msg.value);
        break;
      case ADD_QUESTION:
        printf("[%d]: %s request to add question\n", conn_fd, cli->login_account);
        handle_add_question_request(conn_fd, msg.value);
        break;
      case EDIT_TOPIC:
        printf("[%d]: %s request to edit topic\n", conn_fd, cli->login_account);
        handle_edit_topic_request(conn_fd, msg.value);
        break;
      case DELETE_TOPIC:
        printf("[%d]: %s request to delete topic\n", conn_fd, cli->login_account);
        handle_delete_topic_request(conn_fd, msg.value);
        break;
      case DELETE_QUESTION:
        printf("[%d]: %s request to delete question\n", conn_fd, cli->login_account);
        handle_delete_question_request(conn_fd, msg.value);
        break;
      case EDIT_QUESTION:
        printf("[%d]: %s request to edit question\n", conn_fd, cli->login_account);
        handle_edit_question_request(conn_fd, msg.value);
        break;
      case ROOM_STATUS:
        printf("[%d]: %s request room status\n", conn_fd, cli->login_account);
        handle_room_status_request(conn_fd, msg.value);
        break;
      case TIME_REMAIN:
        printf("[%d]: %s request time remaining\n", conn_fd, cli->login_account);
        handle_time_remain_request(conn_fd, msg.value);
        break;
      case GET_ROOM_STATISTICS:
        printf("[%d]: %s request room statistics\n", conn_fd, cli->login_account);
        handle_room_statistics_request(conn_fd, msg.value);
        break;
      case GET_USER_HISTORY:
        printf("[%d]: %s request user history\n", conn_fd, cli->login_account);
        handle_user_history_request(conn_fd);
        break;
      case LOGOUT:
        cli->login_status = UN_AUTH;
        cli->room_id = 0;
        printf("[%d]: %s logged out\n", conn_fd, cli->login_account);
        msg.type = LOGOUT;
        strcpy(msg.data_type, "none");
        msg.length = 0;
        send(conn_fd, &msg, sizeof(Message), 0);
        break;
      }
      break;
    case UN_AUTH:
      switch (msg.type)
      {
      case LOGIN:
        re = login(conn_fd, msg.value);
        if (re == LOGIN_SUCCESS)
        {
          msg.type = LOGIN_SUCCESS;
          printf("[%d]: Login success!\n", conn_fd);
          send(conn_fd, &msg, sizeof(msg), 0);
        }
        else if (re == LOGGED_IN)
        {
          msg.type = LOGGED_IN;
          printf("[%d] Account is logged in\n", conn_fd);
          send(conn_fd, &msg, sizeof(msg), 0);
        }
        else if (re == ACCOUNT_BLOCKED)
        {
          msg.type = ACCOUNT_BLOCKED;
          printf("[%d] Account is blocked\n", conn_fd);
          send(conn_fd, &msg, sizeof(msg), 0);
        }
        else if (re == ACCOUNT_NOT_EXIST)
        {
          msg.type = ACCOUNT_NOT_EXIST;
          printf("[%d] Account not exist\n", conn_fd);
          send(conn_fd, &msg, sizeof(msg), 0);
        }
        else if (re == WRONG_PASSWORD)
        {
          msg.type = WRONG_PASSWORD;
          printf("[%d] Wrong password\n", conn_fd);
          send(conn_fd, &msg, sizeof(msg), 0);
        }
        break;
      case SIGNUP:
        {
          char username[BUFF_SIZE];
          char password[BUFF_SIZE];
          sprintf(username, "%s", strtok(msg.value, " "));
          sprintf(password, "%s", strtok(NULL, " "));
          
          re = signup(username, password);

          if (re == SIGNUP_SUCCESS)
          {
            msg.type = SIGNUP_SUCCESS;
            printf("[%d]: Signup success!\n", conn_fd);
            send(conn_fd, &msg, sizeof(msg), 0);
          }
          else if (re == ACCOUNT_EXIST)
          {
            msg.type = ACCOUNT_EXIST;
            printf("[%d] Account exist\n", conn_fd);
            send(conn_fd, &msg, sizeof(msg), 0);
          }
        }
      }
      break;
    }
  }
  if (recvBytes <= 0)
  {
    printf("[%d]: Client disconnected!\n", conn_fd);
    close(conn_fd);
    delete_client(conn_fd);
  }

  pthread_exit(NULL);
}
