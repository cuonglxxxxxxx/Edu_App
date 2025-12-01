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
#define BUFF_SIZE 1024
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
  STOP,
  QUESTION,
  CHOICE_ANSWER,
  CORRECT_ANSWER,
  WRONG_ANSWER,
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
  int login_status; // [0: not login yet] & [1: logged in]
  int room_id;      // 0: in offline mode, 1: in room 1, 2: in room 2, 3: in room 3
  struct _client *next;
} Client;
Client *head_client = NULL;

typedef struct _question
{
    int number_of_question;  // do người dùng nhập
    char **question;
    char **a;
    char **b;
    char **c;
    char **d;
    char *answer;
    int *difficulty;
} Question;

typedef struct _room
{
  int room_id;
  int client_fd[ROOM_SIZE];              // set default all = 0
  int status;                    // 0: no player enter, 1: waiting, 2: playing, 3: end
  int total_time;
  int play_status[ROOM_SIZE];            // 0: playing, 1: out of room, 2: lose, 3: win, 4: draw
  Question questions;
  int seconds[ROOM_SIZE];                // set default all = 0
  struct _room *next;
  bool is_public;
  int allowed_clients[ROOM_SIZE];
  int allowed_count;
  // int number_of_questions;
} Room;
Room *head_room = NULL;
int current_id_room = 0;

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

Question get_questions(int number_of_questions);

Room *new_room(bool is_public, int total_time);
Room *add_room(Room *new);
void delete_room(int room_id);
int add_client_to_room(int conn_fd, Room *room);
Room *room_status(int room_id);
int handle_new_room_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_list_room_request(int conn_fd);
int handle_room_status_request(int conn_fd, char msg_data[BUFF_SIZE]);

int handle_start_test_request(int conn_fd, char msg_data[BUFF_SIZE]);
int handle_do_test(Message msg, int conn_fd, Question *question, int id, int *point, int total_questions);


int login(int conn_fd, char msg_data[BUFF_SIZE]);
int signup(char username[BUFF_SIZE], char password[BUFF_SIZE]);

void *thread_start(void *client_fd);
/*---------------- Utilities -------------------*/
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
    head_client = new; // if linked list is empty
  else
  {
    Client *tmp = head_client; // assign head to p
    while (tmp->next != NULL)
      tmp = tmp->next; // traverse the list until the last node
    tmp->next = new;   // Point the previous last node to the new node created.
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

Question get_questions(int number_of_questions)
{
    MYSQL_RES *res;
    MYSQL_ROW row;
    Question q;
    char query[128];

    q.number_of_question = number_of_questions;

    q.question   = malloc(number_of_questions * sizeof(char *));
    q.a          = malloc(number_of_questions * sizeof(char *));
    q.b          = malloc(number_of_questions * sizeof(char *));
    q.c          = malloc(number_of_questions * sizeof(char *));
    q.d          = malloc(number_of_questions * sizeof(char *));
    q.answer     = malloc(number_of_questions * sizeof(char));
    q.difficulty = malloc(number_of_questions * sizeof(int));

    sprintf(query,
        "SELECT * FROM questions ORDER BY RAND() LIMIT %d",
        number_of_questions
    );

    execute_query(query);
    res = mysql_store_result(conn); // dùng store_result an toàn hơn
    if (!res) {
        perror("mysql_store_result failed");
        return q;
    }

    int i = 0;
    while ((row = mysql_fetch_row(res)) != NULL && i < number_of_questions)
    {
        q.question[i] = strdup(row[1]);
        q.a[i]        = strdup(row[2]);
        q.b[i]        = strdup(row[3]);
        q.c[i]        = strdup(row[4]);
        q.d[i]        = strdup(row[5]);

        q.answer[i] = row[6][0];

        if (strcmp(row[7], "easy") == 0)
            q.difficulty[i] = 0;
        else if (strcmp(row[7], "medium") == 0)
            q.difficulty[i] = 1;
        else
            q.difficulty[i] = 2;

        i++;
    }

    mysql_free_result(res);
    return q;
}

Room *new_room(bool is_public, int total_time)
{
  Room *new = (Room *)malloc(sizeof(Room));
  // new->number_of_questions = number_of_questions;
  new->room_id = ++current_id_room;
  new->status = 0;
  new->is_public = is_public;
  new->total_time = total_time;
  new->next = NULL;
  for (int i = 0; i < ROOM_SIZE; i++)
  {
      new->client_fd[i] = 0;
      new->play_status[i] = -1;
      new->seconds[i] = total_time;
      new->allowed_clients[i] = 0;
  }
  return new;
}

Room *add_room(Room *new)
{
  if (head_room == NULL)
    head_room = new; // if linked list is empty
  else
  {
    Room *tmp = head_room; // assign head to p
    while (tmp->next != NULL)
      tmp = tmp->next; // traverse the list until the last node
    tmp->next = new;   // Point the previous last node to the new node created.
  }

  return new;
}

void delete_room(int room_id)
{
  Room *tmp = head_room;
  Room *prev = NULL;
  while (tmp != NULL)
  {
    if (tmp->room_id == room_id)
    {
      if (prev == NULL)
        head_room = tmp->next;
      else
        prev->next = tmp->next;
      free(tmp);
      return;
    }
    prev = tmp;
    tmp = tmp->next;
  }
}

Room *room_status(int room_id)
{
  Room *tmp = head_room;
  while (tmp != NULL)
  {
    if (tmp->room_id == room_id)
      return tmp;
    tmp = tmp->next;
  }
  return NULL;
}

int add_client_to_room(int conn_fd, Room *room)
{
  if (room->client_fd[0] == 0)
  {
    room->client_fd[0] = conn_fd;
    room->status = 1;
    return 0;
  }
  else if (room->client_fd[1] == 0)
  {
    room->client_fd[1] = conn_fd;
    room->status = 2;
    return 1;
  }
  return -1;
}
// message: "ispublic number_of_questions total_time"
int handle_new_room_request(int conn_fd, char msg_data[BUFF_SIZE])
{
  printf("[LOG]:Start handle_new_room_request()\n");
  Message msg;
  bool is_public = atoi(strtok(msg_data, " "));
  int number_of_questions = atoi(strtok(NULL, " "));
  int total_time = atoi(strtok(NULL, " "));

  pthread_mutex_lock(&mutex);

  Room *new = new_room(is_public, total_time);
  Room *room = add_room(new);
  int index = add_client_to_room(conn_fd, room);
  room->questions = get_questions(number_of_questions);

  if (index != -1)
  {
    Client *cli = find_client(conn_fd);
    if (cli != NULL)
      cli->room_id = room->room_id;
  }

  pthread_mutex_unlock(&mutex);

  if (index != -1)
  {
      msg.type = NEW_ROOM_SUCCESS;
      sprintf(msg.data_type, "int");
      sprintf(msg.value, "%d", room->room_id);
      msg.length = strlen(msg.value);

      send(conn_fd, &msg, sizeof(msg), 0);

      printf("[%d]: Created and joined room %d successfully\n", conn_fd, room->room_id);

      return NEW_ROOM_SUCCESS;
  }
  else
  {
      msg.type = NEW_ROOM_FAILED;
      send(conn_fd, &msg, sizeof(msg), 0);
      printf("[%d]: Failed to create/join room\n", conn_fd);
      return NEW_ROOM_FAILED;
  }
  printf("[LOG]:End handle_new_room_request()\n");
}

int handle_list_room_request(int conn_fd)
{
  Message msg;
  int total_rooms = 0;
  int offset = 0;

  pthread_mutex_lock(&mutex);

  Room *tmp = head_room;
  memset(msg.value, 0, sizeof(msg.value));

  /* Đếm tổng số phòng */
  while (tmp != NULL)
  {
    total_rooms++;
    tmp = tmp->next;
  }

  /* Ghi tổng số phòng ở đầu buffer */
  offset = snprintf(msg.value, BUFF_SIZE, "%d\n", total_rooms);
  if (offset < 0 || offset >= BUFF_SIZE)
    offset = BUFF_SIZE - 1;

  /* Ghi thông tin từng phòng nếu còn chỗ */
  tmp = head_room;
  while (tmp != NULL && offset < BUFF_SIZE - 1)
  {
    int players = 0;
    for (int i = 0; i < ROOM_SIZE; i++)
    {
      if (tmp->client_fd[i] != 0)
        players++;
    }

    int written = snprintf(
        msg.value + offset,
        BUFF_SIZE - offset,
        "id:%d status:%d public:%d players:%d\n",
        tmp->room_id,
        tmp->status,
        tmp->is_public ? 1 : 0,
        players);

    if (written < 0 || written >= BUFF_SIZE - offset)
      break;

    offset += written;
    tmp = tmp->next;
  }

  pthread_mutex_unlock(&mutex);

  msg.type = LIST_ROOM;
  sprintf(msg.data_type, "string");
  msg.length = strlen(msg.value);

  if (send(conn_fd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed");
  }

  printf("[%d]: Listed rooms\n", conn_fd);
  return LIST_ROOM;
}

int handle_room_status_request(int conn_fd, char msg_data[BUFF_SIZE]){
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = ROOM_STATUS;
  sprintf(msg.data_type, "string");

  pthread_mutex_lock(&mutex);

  Client *cli = find_client(conn_fd);
  if (cli == NULL)
  {
    strcpy(msg.value, "CLIENT_NOT_FOUND");
  }
  else
  {
    int requested_room = atoi(msg_data);
    if (requested_room == 0)
    {
      cli->room_id = 0;
      strcpy(msg.value, "LEFT_ROOM");
    }
    else
    {
      int target_room_id = requested_room > 0 ? requested_room : cli->room_id;

      if (target_room_id == 0)
      {
        strcpy(msg.value, "NOT_IN_ROOM");
      }
      else
      {
        Room *room = room_status(target_room_id);
        if (room == NULL)
        {
          strcpy(msg.value, "ROOM_NOT_FOUND");
        }
        else
        {
          snprintf(
              msg.value,
              BUFF_SIZE,
              "total_time:%d questions:%d",
              room->total_time,
              room->questions.number_of_question);
        }
      }
    }
  }

  pthread_mutex_unlock(&mutex);

  msg.length = strlen(msg.value);

  if (send(conn_fd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed");
  }

  printf("[%d]: Room status requested\n", conn_fd);
  return ROOM_STATUS;
}
  
int handle_start_test_request(int conn_fd, char msg_data[BUFF_SIZE]){
  Message msg;
  char str[100];
  int room_id = atoi(msg_data);
  int point = 0;

  pthread_mutex_lock(&mutex);
  Room *room = room_status(room_id);
  pthread_mutex_unlock(&mutex);

  Question questions = room->questions;
  int number_of_questions = questions.number_of_question;
  int re;
  int ques_id = 0 ;

  while(ques_id<number_of_questions){

initQuestion:
    msg.type = QUESTION;
    sprintf(str, "%d", ques_id + 1);
    strcpy(msg.value, str);
    strcat(msg.value, "|");
    strcat(msg.value, questions.question[ques_id]);
    strcat(msg.value, "|");
    strcat(msg.value, questions.a[ques_id]);
    strcat(msg.value, "|");
    strcat(msg.value, questions.b[ques_id]);
    strcat(msg.value, "|");
    strcat(msg.value, questions.c[ques_id]);
    strcat(msg.value, "|");
    strcat(msg.value, questions.d[ques_id]);
    send(conn_fd, &msg, sizeof(msg), 0);
    ques_id++;

recvLabel:
    recv(conn_fd, &msg, sizeof(msg), 0);
    switch (msg.type)
    {
    case OVER_TIME:
      msg.type = END;
      sprintf(str, "SCORE:%d/%d", point, number_of_questions);
      strcpy(msg.value, str);
      send(conn_fd, &msg, sizeof(msg), 0);
      return 0;
    case STOP:
      msg.type = END;
      sprintf(str, "SCORE:%d/%d", point, number_of_questions);
      strcpy(msg.value, str);
      send(conn_fd, &msg, sizeof(msg), 0);
      return 0;
    case CHOICE_ANSWER:
      re = handle_do_test(msg, conn_fd, &questions, ques_id, &point, number_of_questions);
      if(re == 0) continue;
      return 0;
    case CHANGE_QUESTION:
      /* code */
      break;
    }
  }
  /* hết vòng lặp mà chưa gửi END (ví dụ dừng giữa chừng) thì gửi điểm hiện tại */
  msg.type = END;
  sprintf(str,"SCORE:%d/%d",point, number_of_questions);
  strcpy(msg.value,str);
  send(conn_fd, &msg, sizeof(msg), 0);
  return 1;
}

int handle_do_test(Message msg, int conn_fd, Question *question, int id, int *point, int total_questions){
  char str[100];
  char answer;

  switch (msg.type)
  {
  case OVER_TIME:
    /* code */
    break;
  case STOP:
    /* code */
    break;
  case CHOICE_ANSWER:
    /* code */
    {
      answer = toupper(msg.value[0]);
      char correct = toupper(question->answer[id -1]);
      if (isdigit((unsigned char)correct))
        correct = 'A' + (correct - '1'); // nếu DB lưu 1-4 thì chuyển sang A-D
      printf("[%d]: User answer %c, correct %c\n", conn_fd, answer, correct);
      if(answer == correct){
        (*point)++;
      }
      if(id == total_questions){
        msg.type = END;
        sprintf(str,"SCORE:%d/%d",*point, total_questions);
        strcpy(msg.value,str);
        send(conn_fd, &msg, sizeof(msg), 0);
        printf("[%d]:Finish test\n", conn_fd);
      }else{
        return 0;
      }
    }
    break;
  case CHANGE_QUESTION:
    /* code */
    break;
  default:
    break;
  }
  return 1;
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
        handle_start_test_request(conn_fd, msg.value);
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
      case LIST_ROOM:
        printf("[%d]: %s request to list rooms\n", conn_fd, cli->login_account);
        handle_list_room_request(conn_fd);
        break;
      case ROOM_STATUS:
        printf("[%d]: %s request room status\n", conn_fd, cli->login_account);
        handle_room_status_request(conn_fd, msg.value);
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
