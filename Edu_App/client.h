#ifndef CLIENT_H
#define CLIENT_H
#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE 1024
#define BUFF_SIZE 8192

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

typedef struct _message
{
    enum msg_type type;
    char data_type[25];
    int length;
    char value[BUFF_SIZE];
} Message;

typedef struct _account
{
    char username[MAX_LINE];
    int login_status; // 0: not login; 1: logged in
} Account;

int connect_to_server(char ip[], int port);
int disconnect_to_server();
int login(char username[], char password[]);
int signup(char username[], char password[]);
int logout();
int change_password(char password[]);

#endif /* CLIENT_H_ */
