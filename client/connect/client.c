#include "client.h"

int choice,choice1, choice2, choice3, sockfd, show1, show2, show3;
int recvBytes, sendBytes;
char sendBuff[MAX_LINE] = {0}, recvBuff[MAX_LINE];
struct sockaddr_in server, client;
Account acc;

int connect_to_server(char serverIP[], int serverPort)
{
  if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
  {
    printf("\n Socket creation error \n");
    return 0;
  }
  printf("Server Address: %s", serverIP);

  memset(&server, 0, sizeof(server));
  server.sin_family = AF_INET;
  server.sin_addr.s_addr = inet_addr(serverIP);
  inet_aton(serverIP, &server.sin_addr);
  server.sin_port = htons(serverPort);

  printf("\n************************************\n\nConnecting....\n\n");
  if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0)
  {
    printf("\nConnection Failed \n");
    return 0;
  }
  printf("Connected!\n");
  return 1;
}

int disconnect_to_server()
{
  printf("Disconnect...\n");
  close(sockfd);
  return 1;
}

int login(char username[], char password[])
{
  printf("[LOG]:Start login\n");
  Message msg;
  msg.type = LOGIN;
  strcpy(msg.data_type, "string");
  strcpy(msg.value, username);
  strcat(msg.value, " ");
  strcat(msg.value, password);
  msg.length = strlen(msg.value);
  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed");
  }

  /* Nhận tới khi có phản hồi đăng nhập hợp lệ */
  while (1)
  {
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
    {
      printf("Receive failed");
      break;
    }
    if (msg.type == LOGIN_SUCCESS || msg.type == LOGGED_IN ||
        msg.type == ACCOUNT_BLOCKED || msg.type == ACCOUNT_NOT_EXIST ||
        msg.type == WRONG_PASSWORD)
    {
      break;
    }
    /* bỏ qua gói lạc nếu có */
  }

  return msg.type;
}

int signup(char username[], char password[])
{
  Message msg;
  msg.type = SIGNUP;
  strcpy(msg.data_type, "string");
  strcpy(msg.value, username);
  strcat(msg.value, " ");
  strcat(msg.value, password);
  msg.length = strlen(msg.value);
  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed");
  }

  if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Receive failed");
  }

  return msg.type;
}

int logout(){
  Message msg;
  msg.type = LOGOUT;
  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed");
  }
  return msg.type;
}

int change_password(char password[]){
  Message msg;
  msg.type = CHANGE_PASSWORD;
  strcpy(msg.data_type, "string");
  strcat(msg.value, password);
  msg.length = strlen(msg.value);
  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed");
  }

  if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Receive failed");
  }

  return msg.type;
}
int new_room(int number_of_questions, int total_time){
  printf("[LOG]:Start new_room()\n");
  Message msg;
  msg.type = NEW_ROOM;
  strcpy(msg.data_type, "bool int int");
  strcpy(msg.value, "1 ");
  char num_q_str[10];
  sprintf(num_q_str, "%d ", number_of_questions);
  strcat(msg.value, num_q_str);
  char total_time_str[10];
  sprintf(total_time_str, "%d", total_time);
  strcat(msg.value, total_time_str);
  msg.length = strlen(msg.value);
  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed");
  }
  
  printf("[LOG]\n"); 
  if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Receive failed");
  }
  
  printf("[LOG]:End new_room()\n");
  return msg.type;
}

int list_room(){
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = LIST_ROOM;
  strcpy(msg.data_type, "none");
  msg.length = 0;

  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed\n");
    return -1;
  }

  if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Receive failed\n");
    return -1;
  }

  /* Bỏ qua các gói thừa cho đến khi nhận được LIST_ROOM */
  while (msg.type != LIST_ROOM)
  {
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
    {
      printf("Receive failed\n");
      return -1;
    }
  }

  int total_rooms = atoi(msg.value);
  char *details = strchr(msg.value, '\n');

  printf("Total rooms: %d\n", total_rooms);
  if (total_rooms == 0)
  {
    printf("Dont have any room.\n");
  }
  else if (details != NULL && *(details + 1) != '\0')
  {
    printf("List of rooms:\n%s\n", details + 1);
  }
  else
  {
    printf("bad response.\n");
  }
  return msg.type;
}

int room_status(int room_id){
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = ROOM_STATUS;
  strcpy(msg.data_type, "int");
  sprintf(msg.value, "%d", room_id);
  msg.length = strlen(msg.value);

  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed\n");
    return -1;
  }

  /* Nhận cho đến khi gặp ROOM_STATUS */
  do
  {
    if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
    {
      printf("Receive failed\n");
      return -1;
    }
  } while (msg.type != ROOM_STATUS);

  if (strncmp(msg.value, "LEFT_ROOM", 9) == 0)
  {
    printf("Da thoat khoi phong.\n");
  }
  else if (strncmp(msg.value, "NOT_IN_ROOM", 11) == 0)
  {
    printf("Ban khong o trong phong nao.\n");
  }
  else if (strncmp(msg.value, "ROOM_NOT_FOUND", 14) == 0)
  {
    printf("Khong tim thay phong.\n");
  }
  else if (strncmp(msg.value, "CLIENT_NOT_FOUND", 16) == 0)
  {
    printf("Khong tim thay thong tin client.\n");
  }
  else
  {
    int total_time = 0;
    int number_of_questions = 0;
    if (sscanf(msg.value, "total_time:%d questions:%d", &total_time, &number_of_questions) == 2)
    {
      printf("Tong thoi gian: %d\n", total_time);
      printf("So cau hoi: %d\n", number_of_questions);
    }
    else
    {
      printf("Khong the doc thong tin phong: %s\n", msg.value);
    }
  }

  return msg.type;
}

int start_test(int room_id){
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = PLAY_ALONE;
  strcpy(msg.data_type, "int");
  sprintf(msg.value, "%d", room_id);
  msg.length = strlen(msg.value);

  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed\n");
    return -1;
  }

  while (1)
  {
    if (recv(sockfd, &msg, sizeof(msg), 0) <= 0)
    {
      printf("Receive failed or connection closed\n");
      return -1;
    }

    if (msg.type == QUESTION)
    {
      char buffer[BUFF_SIZE];
      strcpy(buffer, msg.value);

      char *idx = strtok(buffer, "|");
      char *q = strtok(NULL, "|");
      char *a = strtok(NULL, "|");
      char *b = strtok(NULL, "|");
      char *c = strtok(NULL, "|");
      char *d = strtok(NULL, "|");

      printf("\nCau %s: %s\n", idx ? idx : "?", q ? q : "");
      if (a) printf("A. %s\n", a);
      if (b) printf("B. %s\n", b);
      if (c) printf("C. %s\n", c);
      if (d) printf("D. %s\n", d);

      char answer[10];
      printf("Enter answer (A/B/C/D, Q to quit): ");
      scanf("%s", answer);

      Message ans;
      memset(&ans, 0, sizeof(Message));
      if (toupper(answer[0]) == 'Q')
      {
        ans.type = STOP_TEST;
      }
      else
      {
        ans.type = CHOICE_ANSWER;
        ans.value[0] = toupper(answer[0]);
        ans.value[1] = '\0';
        strcpy(ans.data_type, "char");
        ans.length = 1;
      }
      send(sockfd, &ans, sizeof(ans), 0);
      continue;
    }

    if (msg.type == END)
    {
      printf("\nTest ended. %s\n", msg.value);
      break;
    }
    
    if (msg.type == STOP_TEST)
    {
      printf("\nTest stopped. Score: %s\n", msg.value);
      break;
    }
  }
  return msg.type;
}

int join_room(char *room_code)
{
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = JOIN_ROOM;
  strcpy(msg.data_type, "string");
  strcpy(msg.value, room_code);
  msg.length = strlen(msg.value);
  
  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed\n");
    return -1;
  }
  
  if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Receive failed\n");
    return -1;
  }
  
  if (msg.type == JOIN_ROOM_SUCCESS)
  {
    printf("Joined room successfully! Room ID: %s\n", msg.value);
  }
  else if (msg.type == JOIN_ROOM_FAILED)
  {
    printf("Failed to join room: %s\n", msg.value);
  }
  
  return msg.type;
}

int resume_test(int room_id)
{
  Message msg;
  memset(&msg, 0, sizeof(Message));
  msg.type = RESUME_TEST;
  strcpy(msg.data_type, "int");
  sprintf(msg.value, "%d", room_id);
  msg.length = strlen(msg.value);
  
  if (send(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Send failed\n");
    return -1;
  }
  
  if (recv(sockfd, &msg, sizeof(Message), 0) < 0)
  {
    printf("Receive failed\n");
    return -1;
  }
  
  if (msg.type == RESUME_TEST_SUCCESS)
  {
    printf("Resuming test...\n");
    // Tiếp tục xử lý như start_test
    while (1)
    {
      if (recv(sockfd, &msg, sizeof(msg), 0) <= 0)
      {
        printf("Connection closed\n");
        break;
      }
      
      if (msg.type == QUESTION)
      {
        char buffer[BUFF_SIZE];
        strcpy(buffer, msg.value);
        
        char *idx = strtok(buffer, "|");
        char *q = strtok(NULL, "|");
        char *a = strtok(NULL, "|");
        char *b = strtok(NULL, "|");
        char *c = strtok(NULL, "|");
        char *d = strtok(NULL, "|");
        
        printf("\nCau %s: %s\n", idx ? idx : "?", q ? q : "");
        if (a) printf("A. %s\n", a);
        if (b) printf("B. %s\n", b);
        if (c) printf("C. %s\n", c);
        if (d) printf("D. %s\n", d);
        
        char answer[10];
        printf("Enter answer (A/B/C/D, Q to quit, S to submit): ");
        scanf("%s", answer);
        
        Message ans;
        memset(&ans, 0, sizeof(Message));
        if (toupper(answer[0]) == 'Q')
        {
          ans.type = STOP_TEST;
        }
        else if (toupper(answer[0]) == 'S')
        {
          ans.type = SUBMIT_TEST;
        }
        else
        {
          ans.type = CHOICE_ANSWER;
          ans.value[0] = toupper(answer[0]);
          ans.value[1] = '\0';
        }
        send(sockfd, &ans, sizeof(ans), 0);
        continue;
      }
      
      if (msg.type == END || msg.type == STOP_TEST)
      {
        printf("\nTest result: %s\n", msg.value);
        break;
      }
    }
  }
  else if (msg.type == RESUME_TEST_FAILED)
  {
    printf("Cannot resume test: %s\n", msg.value);
  }
  
  return msg.type;
}

int main(int argc, char *argv[]){
    if(argc != 3){
        printf("Usage: ./client SERVER_IP SERVER_PORT\n");
        return 0;
    }
    
    if(!connect_to_server(argv[1], atoi(argv[2]))){
        printf("Could not connect to server\n");
        return 0;
    }
    int is_logged_in = 0;
    Message msg;
    // Further client operations can be added here
    while (1){
        printf("Menu and operations would go here...\n");
        printf("[1] Login\n");
        printf("[2] Signup\n");
        printf("[3] Exit\n");
        scanf("%d", &choice);
        switch(choice){
            case 1:
                // Handle login
                char username[MAX_LINE], password[MAX_LINE];
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                int login_result = login(username, password);
                if(login_result == LOGIN_SUCCESS){
                    is_logged_in = 1;
                    printf("Login successful!\n");
                    while (is_logged_in)
                    {
                        /* code */
                        printf("\n=== MENU ===\n");
                        printf("[1] My room\n");
                        printf("[2] Logout\n");
                        printf("[3] Create new room\n");
                        printf("[4] List rooms\n");
                        printf("[5] Join room by code\n");
                        printf("[6] Resume stopped test\n");
                        printf("Choice: ");
                        scanf("%d", &choice1);
                        switch (choice1)
                        {
                        case 1:
                            printf("My room feature - TODO\n");
                            break;
                        case 2:
                            logout();
                            is_logged_in = 0;
                            printf("Logged out successfully!\n");
                            break;
                        case 3:
                            {
                                printf("Enter number of questions: ");
                                int num_questions;
                                scanf("%d", &num_questions);
                                printf("Enter total time (seconds): ");
                                int total_time;
                                scanf("%d", &total_time);
                                int new_room_result = new_room(num_questions, total_time);
                                if (new_room_result == NEW_ROOM_SUCCESS)
                                {
                                    printf("Room created! You can share the room code with others.\n");
                                }
                                else
                                {
                                    printf("Failed to create room!\n");
                                }
                            }
                            break;
                        case 5:
                            {
                                char room_code[20];
                                printf("Enter room code: ");
                                scanf("%s", room_code);
                                join_room(room_code);
                            }
                            break;
                        case 6:
                            {
                                printf("Enter room ID to resume: ");
                                int resume_room_id;
                                scanf("%d", &resume_room_id);
                                resume_test(resume_room_id);
                            }
                            break;
                        case 4:
                            //TODO
                            printf("Listing rooms...\n");
                            list_room();
                            printf("Enter id of room to see details or 0 to cancel: ");
                            int room_id;
                            scanf("%d", &room_id);
                            if(room_id != 0){
                                room_status(room_id);
                                printf("[1] Start test\n");
                                printf("[2] Back\n");
                                scanf("%d", &choice2);
                                switch (choice2)
                                {
                                case 1:
                                  printf("Starting test...\n");
                                  start_test(room_id);
                                  break;
                                case 2:
                                  break;
                                }
                            }
                            break;
                        default:
                            printf("Invalid choice\n");
                            break;
                        }
                    }
                } else if(login_result == WRONG_PASSWORD){
                    printf("Wrong password!\n");
                } else if(login_result == ACCOUNT_NOT_EXIST){
                    printf("Account does not exist!\n");
                } else if(login_result == ACCOUNT_BLOCKED){
                    printf("Account is blocked!\n");
                } else if(login_result == LOGGED_IN){
                    printf("Account is already logged in!\n");
                    
                }
                break;
            case 2:
                // Handle signup
                char su_username[MAX_LINE], su_password[MAX_LINE];
                printf("Enter desired username: ");
                scanf("%s", su_username);
                printf("Enter desired password: ");
                scanf("%s", su_password);
                int signup_result = signup(su_username, su_password);
                if(signup_result == SIGNUP_SUCCESS){
                    printf("Signup successful!\n");
                } else if(signup_result == ACCOUNT_EXIST){
                    printf("Account already exists!\n");
                }
                break;
            case 3:
                printf("Exiting...\n");
                disconnect_to_server();
                return 0;
            default:
                printf("Invalid choice\n");
                break;
            }
    }
    return 0;
}
