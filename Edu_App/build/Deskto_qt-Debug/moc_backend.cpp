/****************************************************************************
** Meta object code from reading C++ file 'backend.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include <memory>
#include "../../backend.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'backend.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.15.3. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_BackEnd_t {
<<<<<<< HEAD
    QByteArrayData data[59];
    char stringdata0[640];
=======
    QByteArrayData data[75];
    char stringdata0[858];
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_BackEnd_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_BackEnd_t qt_meta_stringdata_BackEnd = {
    {
QT_MOC_LITERAL(0, 0, 7), // "BackEnd"
QT_MOC_LITERAL(1, 8, 15), // "userNameChanged"
QT_MOC_LITERAL(2, 24, 0), // ""
QT_MOC_LITERAL(3, 25, 14), // "connectSuccess"
QT_MOC_LITERAL(4, 40, 11), // "connectFail"
QT_MOC_LITERAL(5, 52, 12), // "loginSuccess"
QT_MOC_LITERAL(6, 65, 8), // "loggedIn"
QT_MOC_LITERAL(7, 74, 14), // "accountBlocked"
QT_MOC_LITERAL(8, 89, 15), // "accountNotExist"
QT_MOC_LITERAL(9, 105, 13), // "wrongPassword"
QT_MOC_LITERAL(10, 119, 13), // "signupSuccess"
QT_MOC_LITERAL(11, 133, 12), // "accountExist"
QT_MOC_LITERAL(12, 146, 15), // "roomListChanged"
<<<<<<< HEAD
QT_MOC_LITERAL(13, 162, 17), // "roomDetailChanged"
QT_MOC_LITERAL(14, 180, 15), // "questionChanged"
QT_MOC_LITERAL(15, 196, 8), // "aChanged"
QT_MOC_LITERAL(16, 205, 8), // "bChanged"
QT_MOC_LITERAL(17, 214, 8), // "cChanged"
QT_MOC_LITERAL(18, 223, 8), // "dChanged"
QT_MOC_LITERAL(19, 232, 17), // "userAnswerChanged"
QT_MOC_LITERAL(20, 250, 12), // "pointChanged"
QT_MOC_LITERAL(21, 263, 24), // "numberOfQuestionsChanged"
QT_MOC_LITERAL(22, 288, 15), // "connectToServer"
QT_MOC_LITERAL(23, 304, 18), // "disconnectToServer"
QT_MOC_LITERAL(24, 323, 6), // "signIn"
QT_MOC_LITERAL(25, 330, 8), // "username"
QT_MOC_LITERAL(26, 339, 8), // "password"
QT_MOC_LITERAL(27, 348, 6), // "signUp"
QT_MOC_LITERAL(28, 355, 6), // "logOut"
QT_MOC_LITERAL(29, 362, 8), // "new_room"
QT_MOC_LITERAL(30, 371, 8), // "isPublic"
QT_MOC_LITERAL(31, 380, 19), // "number_of_questions"
QT_MOC_LITERAL(32, 400, 10), // "total_time"
QT_MOC_LITERAL(33, 411, 9), // "list_room"
QT_MOC_LITERAL(34, 421, 12), // "room_details"
QT_MOC_LITERAL(35, 434, 7), // "room_id"
QT_MOC_LITERAL(36, 442, 10), // "start_test"
QT_MOC_LITERAL(37, 453, 11), // "resume_test"
QT_MOC_LITERAL(38, 465, 12), // "choiceAnswer"
QT_MOC_LITERAL(39, 478, 6), // "answer"
QT_MOC_LITERAL(40, 485, 14), // "choiceQuestion"
QT_MOC_LITERAL(41, 500, 11), // "question_id"
QT_MOC_LITERAL(42, 512, 7), // "endTest"
QT_MOC_LITERAL(43, 520, 8), // "stopTest"
QT_MOC_LITERAL(44, 529, 5), // "times"
QT_MOC_LITERAL(45, 535, 13), // "checkRoomCode"
QT_MOC_LITERAL(46, 549, 4), // "code"
QT_MOC_LITERAL(47, 554, 12), // "joinRoomById"
QT_MOC_LITERAL(48, 567, 6), // "roomId"
QT_MOC_LITERAL(49, 574, 9), // "user_name"
QT_MOC_LITERAL(50, 584, 9), // "room_list"
QT_MOC_LITERAL(51, 594, 11), // "room_detail"
QT_MOC_LITERAL(52, 606, 8), // "question"
QT_MOC_LITERAL(53, 615, 1), // "a"
QT_MOC_LITERAL(54, 617, 1), // "b"
QT_MOC_LITERAL(55, 619, 1), // "c"
QT_MOC_LITERAL(56, 621, 1), // "d"
QT_MOC_LITERAL(57, 623, 10), // "userAnswer"
QT_MOC_LITERAL(58, 634, 5) // "point"
=======
QT_MOC_LITERAL(13, 162, 16), // "topicListChanged"
QT_MOC_LITERAL(14, 179, 19), // "questionListChanged"
QT_MOC_LITERAL(15, 199, 17), // "roomDetailChanged"
QT_MOC_LITERAL(16, 217, 15), // "questionChanged"
QT_MOC_LITERAL(17, 233, 8), // "aChanged"
QT_MOC_LITERAL(18, 242, 8), // "bChanged"
QT_MOC_LITERAL(19, 251, 8), // "cChanged"
QT_MOC_LITERAL(20, 260, 8), // "dChanged"
QT_MOC_LITERAL(21, 269, 17), // "userAnswerChanged"
QT_MOC_LITERAL(22, 287, 12), // "pointChanged"
QT_MOC_LITERAL(23, 300, 24), // "numberOfQuestionsChanged"
QT_MOC_LITERAL(24, 325, 15), // "connectToServer"
QT_MOC_LITERAL(25, 341, 18), // "disconnectToServer"
QT_MOC_LITERAL(26, 360, 6), // "signIn"
QT_MOC_LITERAL(27, 367, 8), // "username"
QT_MOC_LITERAL(28, 376, 8), // "password"
QT_MOC_LITERAL(29, 385, 6), // "signUp"
QT_MOC_LITERAL(30, 392, 6), // "logOut"
QT_MOC_LITERAL(31, 399, 8), // "new_room"
QT_MOC_LITERAL(32, 408, 8), // "isPublic"
QT_MOC_LITERAL(33, 417, 14), // "topicSelection"
QT_MOC_LITERAL(34, 432, 10), // "total_time"
QT_MOC_LITERAL(35, 443, 9), // "list_room"
QT_MOC_LITERAL(36, 453, 11), // "list_topics"
QT_MOC_LITERAL(37, 465, 14), // "list_questions"
QT_MOC_LITERAL(38, 480, 7), // "topicId"
QT_MOC_LITERAL(39, 488, 12), // "create_topic"
QT_MOC_LITERAL(40, 501, 4), // "name"
QT_MOC_LITERAL(41, 506, 10), // "edit_topic"
QT_MOC_LITERAL(42, 517, 2), // "id"
QT_MOC_LITERAL(43, 520, 12), // "delete_topic"
QT_MOC_LITERAL(44, 533, 12), // "add_question"
QT_MOC_LITERAL(45, 546, 7), // "content"
QT_MOC_LITERAL(46, 554, 1), // "a"
QT_MOC_LITERAL(47, 556, 1), // "b"
QT_MOC_LITERAL(48, 558, 1), // "c"
QT_MOC_LITERAL(49, 560, 1), // "d"
QT_MOC_LITERAL(50, 562, 7), // "correct"
QT_MOC_LITERAL(51, 570, 27), // "create_topic_with_questions"
QT_MOC_LITERAL(52, 598, 12), // "questionsStr"
QT_MOC_LITERAL(53, 611, 15), // "delete_question"
QT_MOC_LITERAL(54, 627, 13), // "edit_question"
QT_MOC_LITERAL(55, 641, 12), // "room_details"
QT_MOC_LITERAL(56, 654, 7), // "room_id"
QT_MOC_LITERAL(57, 662, 10), // "start_test"
QT_MOC_LITERAL(58, 673, 11), // "resume_test"
QT_MOC_LITERAL(59, 685, 12), // "choiceAnswer"
QT_MOC_LITERAL(60, 698, 6), // "answer"
QT_MOC_LITERAL(61, 705, 14), // "choiceQuestion"
QT_MOC_LITERAL(62, 720, 11), // "question_id"
QT_MOC_LITERAL(63, 732, 7), // "endTest"
QT_MOC_LITERAL(64, 740, 8), // "stopTest"
QT_MOC_LITERAL(65, 749, 5), // "times"
QT_MOC_LITERAL(66, 755, 9), // "user_name"
QT_MOC_LITERAL(67, 765, 9), // "room_list"
QT_MOC_LITERAL(68, 775, 10), // "topic_list"
QT_MOC_LITERAL(69, 786, 13), // "question_list"
QT_MOC_LITERAL(70, 800, 11), // "room_detail"
QT_MOC_LITERAL(71, 812, 8), // "question"
QT_MOC_LITERAL(72, 821, 10), // "userAnswer"
QT_MOC_LITERAL(73, 832, 5), // "point"
QT_MOC_LITERAL(74, 838, 19) // "number_of_questions"
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d

    },
    "BackEnd\0userNameChanged\0\0connectSuccess\0"
    "connectFail\0loginSuccess\0loggedIn\0"
    "accountBlocked\0accountNotExist\0"
    "wrongPassword\0signupSuccess\0accountExist\0"
    "roomListChanged\0topicListChanged\0"
    "questionListChanged\0roomDetailChanged\0"
    "questionChanged\0aChanged\0bChanged\0"
    "cChanged\0dChanged\0userAnswerChanged\0"
    "pointChanged\0numberOfQuestionsChanged\0"
    "connectToServer\0disconnectToServer\0"
    "signIn\0username\0password\0signUp\0logOut\0"
<<<<<<< HEAD
    "new_room\0isPublic\0number_of_questions\0"
    "total_time\0list_room\0room_details\0"
    "room_id\0start_test\0resume_test\0"
    "choiceAnswer\0answer\0choiceQuestion\0"
    "question_id\0endTest\0stopTest\0times\0"
    "checkRoomCode\0code\0joinRoomById\0roomId\0"
    "user_name\0room_list\0room_detail\0"
    "question\0a\0b\0c\0d\0userAnswer\0point"
=======
    "new_room\0isPublic\0topicSelection\0"
    "total_time\0list_room\0list_topics\0"
    "list_questions\0topicId\0create_topic\0"
    "name\0edit_topic\0id\0delete_topic\0"
    "add_question\0content\0a\0b\0c\0d\0correct\0"
    "create_topic_with_questions\0questionsStr\0"
    "delete_question\0edit_question\0"
    "room_details\0room_id\0start_test\0"
    "resume_test\0choiceAnswer\0answer\0"
    "choiceQuestion\0question_id\0endTest\0"
    "stopTest\0times\0user_name\0room_list\0"
    "topic_list\0question_list\0room_detail\0"
    "question\0userAnswer\0point\0number_of_questions"
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_BackEnd[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
<<<<<<< HEAD
      36,   14, // methods
      11,  260, // properties
=======
      45,   14, // methods
      13,  360, // properties
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      22,       // signalCount

 // signals: name, argc, parameters, tag, flags
<<<<<<< HEAD
       1,    0,  194,    2, 0x06 /* Public */,
       3,    0,  195,    2, 0x06 /* Public */,
       4,    0,  196,    2, 0x06 /* Public */,
       5,    0,  197,    2, 0x06 /* Public */,
       6,    0,  198,    2, 0x06 /* Public */,
       7,    0,  199,    2, 0x06 /* Public */,
       8,    0,  200,    2, 0x06 /* Public */,
       9,    0,  201,    2, 0x06 /* Public */,
      10,    0,  202,    2, 0x06 /* Public */,
      11,    0,  203,    2, 0x06 /* Public */,
      12,    0,  204,    2, 0x06 /* Public */,
      13,    0,  205,    2, 0x06 /* Public */,
      14,    0,  206,    2, 0x06 /* Public */,
      15,    0,  207,    2, 0x06 /* Public */,
      16,    0,  208,    2, 0x06 /* Public */,
      17,    0,  209,    2, 0x06 /* Public */,
      18,    0,  210,    2, 0x06 /* Public */,
      19,    0,  211,    2, 0x06 /* Public */,
      20,    0,  212,    2, 0x06 /* Public */,
      21,    0,  213,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
      22,    0,  214,    2, 0x02 /* Public */,
      23,    0,  215,    2, 0x02 /* Public */,
      24,    2,  216,    2, 0x02 /* Public */,
      27,    2,  221,    2, 0x02 /* Public */,
      28,    0,  226,    2, 0x02 /* Public */,
      29,    3,  227,    2, 0x02 /* Public */,
      33,    0,  234,    2, 0x02 /* Public */,
      34,    1,  235,    2, 0x02 /* Public */,
      36,    1,  238,    2, 0x02 /* Public */,
      37,    1,  241,    2, 0x02 /* Public */,
      38,    1,  244,    2, 0x02 /* Public */,
      40,    1,  247,    2, 0x02 /* Public */,
      42,    0,  250,    2, 0x02 /* Public */,
      43,    1,  251,    2, 0x02 /* Public */,
      45,    1,  254,    2, 0x02 /* Public */,
      47,    1,  257,    2, 0x02 /* Public */,
=======
       1,    0,  239,    2, 0x06 /* Public */,
       3,    0,  240,    2, 0x06 /* Public */,
       4,    0,  241,    2, 0x06 /* Public */,
       5,    0,  242,    2, 0x06 /* Public */,
       6,    0,  243,    2, 0x06 /* Public */,
       7,    0,  244,    2, 0x06 /* Public */,
       8,    0,  245,    2, 0x06 /* Public */,
       9,    0,  246,    2, 0x06 /* Public */,
      10,    0,  247,    2, 0x06 /* Public */,
      11,    0,  248,    2, 0x06 /* Public */,
      12,    0,  249,    2, 0x06 /* Public */,
      13,    0,  250,    2, 0x06 /* Public */,
      14,    0,  251,    2, 0x06 /* Public */,
      15,    0,  252,    2, 0x06 /* Public */,
      16,    0,  253,    2, 0x06 /* Public */,
      17,    0,  254,    2, 0x06 /* Public */,
      18,    0,  255,    2, 0x06 /* Public */,
      19,    0,  256,    2, 0x06 /* Public */,
      20,    0,  257,    2, 0x06 /* Public */,
      21,    0,  258,    2, 0x06 /* Public */,
      22,    0,  259,    2, 0x06 /* Public */,
      23,    0,  260,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
      24,    0,  261,    2, 0x02 /* Public */,
      25,    0,  262,    2, 0x02 /* Public */,
      26,    2,  263,    2, 0x02 /* Public */,
      29,    2,  268,    2, 0x02 /* Public */,
      30,    0,  273,    2, 0x02 /* Public */,
      31,    3,  274,    2, 0x02 /* Public */,
      35,    0,  281,    2, 0x02 /* Public */,
      36,    0,  282,    2, 0x02 /* Public */,
      37,    1,  283,    2, 0x02 /* Public */,
      39,    2,  286,    2, 0x02 /* Public */,
      41,    3,  291,    2, 0x02 /* Public */,
      43,    1,  298,    2, 0x02 /* Public */,
      44,    7,  301,    2, 0x02 /* Public */,
      51,    3,  316,    2, 0x02 /* Public */,
      53,    1,  323,    2, 0x02 /* Public */,
      54,    7,  326,    2, 0x02 /* Public */,
      55,    1,  341,    2, 0x02 /* Public */,
      57,    1,  344,    2, 0x02 /* Public */,
      58,    1,  347,    2, 0x02 /* Public */,
      59,    1,  350,    2, 0x02 /* Public */,
      61,    1,  353,    2, 0x02 /* Public */,
      63,    0,  356,    2, 0x02 /* Public */,
      64,    1,  357,    2, 0x02 /* Public */,
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

 // methods: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   27,   28,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   27,   28,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Int,   32,   33,   34,
    QMetaType::Void,
    QMetaType::Void,
<<<<<<< HEAD
    QMetaType::Void, QMetaType::Int,   44,
    QMetaType::QString, QMetaType::QString,   46,
    QMetaType::Bool, QMetaType::QString,   48,

 // properties: name, type, flags
      49, QMetaType::QString, 0x00495003,
      50, QMetaType::QVariantList, 0x00495001,
      51, QMetaType::QVariant, 0x00495001,
      52, QMetaType::QString, 0x00495001,
      53, QMetaType::QString, 0x00495001,
      54, QMetaType::QString, 0x00495001,
      55, QMetaType::QString, 0x00495001,
      56, QMetaType::QString, 0x00495001,
      57, QMetaType::QString, 0x00495001,
      58, QMetaType::QString, 0x00495001,
      31, QMetaType::QString, 0x00495001,
=======
    QMetaType::Void, QMetaType::QString,   38,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,   40,   32,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Int,   42,   40,   32,
    QMetaType::Void, QMetaType::QString,   42,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   38,   45,   46,   47,   48,   49,   50,
    QMetaType::Void, QMetaType::QString, QMetaType::Int, QMetaType::QString,   40,   32,   52,
    QMetaType::Void, QMetaType::QString,   42,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   42,   45,   46,   47,   48,   49,   50,
    QMetaType::Void, QMetaType::QString,   56,
    QMetaType::Void, QMetaType::Int,   56,
    QMetaType::Void, QMetaType::Int,   56,
    QMetaType::Void, QMetaType::QString,   60,
    QMetaType::Void, QMetaType::QString,   62,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   65,

 // properties: name, type, flags
      66, QMetaType::QString, 0x00495003,
      67, QMetaType::QVariantList, 0x00495001,
      68, QMetaType::QVariantList, 0x00495001,
      69, QMetaType::QVariantList, 0x00495001,
      70, QMetaType::QVariant, 0x00495001,
      71, QMetaType::QString, 0x00495001,
      46, QMetaType::QString, 0x00495001,
      47, QMetaType::QString, 0x00495001,
      48, QMetaType::QString, 0x00495001,
      49, QMetaType::QString, 0x00495001,
      72, QMetaType::QString, 0x00495001,
      73, QMetaType::QString, 0x00495001,
      74, QMetaType::QString, 0x00495001,
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d

 // properties: notify_signal_id
       0,
      10,
      11,
      12,
      13,
      14,
      15,
      16,
      17,
      18,
      19,
      20,
      21,

       0        // eod
};

void BackEnd::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<BackEnd *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->userNameChanged(); break;
        case 1: _t->connectSuccess(); break;
        case 2: _t->connectFail(); break;
        case 3: _t->loginSuccess(); break;
        case 4: _t->loggedIn(); break;
        case 5: _t->accountBlocked(); break;
        case 6: _t->accountNotExist(); break;
        case 7: _t->wrongPassword(); break;
        case 8: _t->signupSuccess(); break;
        case 9: _t->accountExist(); break;
        case 10: _t->roomListChanged(); break;
<<<<<<< HEAD
        case 11: _t->roomDetailChanged(); break;
        case 12: _t->questionChanged(); break;
        case 13: _t->aChanged(); break;
        case 14: _t->bChanged(); break;
        case 15: _t->cChanged(); break;
        case 16: _t->dChanged(); break;
        case 17: _t->userAnswerChanged(); break;
        case 18: _t->pointChanged(); break;
        case 19: _t->numberOfQuestionsChanged(); break;
        case 20: _t->connectToServer(); break;
        case 21: _t->disconnectToServer(); break;
        case 22: _t->signIn((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 23: _t->signUp((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 24: _t->logOut(); break;
        case 25: _t->new_room((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 26: _t->list_room(); break;
        case 27: _t->room_details((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 28: _t->start_test((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 29: _t->resume_test((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 30: _t->choiceAnswer((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 31: _t->choiceQuestion((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 32: _t->endTest(); break;
        case 33: _t->stopTest((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 34: { QString _r = _t->checkRoomCode((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< QString*>(_a[0]) = std::move(_r); }  break;
        case 35: { bool _r = _t->joinRoomById((*reinterpret_cast< QString(*)>(_a[1])));
            if (_a[0]) *reinterpret_cast< bool*>(_a[0]) = std::move(_r); }  break;
=======
        case 11: _t->topicListChanged(); break;
        case 12: _t->questionListChanged(); break;
        case 13: _t->roomDetailChanged(); break;
        case 14: _t->questionChanged(); break;
        case 15: _t->aChanged(); break;
        case 16: _t->bChanged(); break;
        case 17: _t->cChanged(); break;
        case 18: _t->dChanged(); break;
        case 19: _t->userAnswerChanged(); break;
        case 20: _t->pointChanged(); break;
        case 21: _t->numberOfQuestionsChanged(); break;
        case 22: _t->connectToServer(); break;
        case 23: _t->disconnectToServer(); break;
        case 24: _t->signIn((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 25: _t->signUp((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 26: _t->logOut(); break;
        case 27: _t->new_room((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 28: _t->list_room(); break;
        case 29: _t->list_topics(); break;
        case 30: _t->list_questions((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 31: _t->create_topic((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 32: _t->edit_topic((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 33: _t->delete_topic((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 34: _t->add_question((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4])),(*reinterpret_cast< QString(*)>(_a[5])),(*reinterpret_cast< QString(*)>(_a[6])),(*reinterpret_cast< QString(*)>(_a[7]))); break;
        case 35: _t->create_topic_with_questions((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 36: _t->delete_question((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 37: _t->edit_question((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4])),(*reinterpret_cast< QString(*)>(_a[5])),(*reinterpret_cast< QString(*)>(_a[6])),(*reinterpret_cast< QString(*)>(_a[7]))); break;
        case 38: _t->room_details((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 39: _t->start_test((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 40: _t->resume_test((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 41: _t->choiceAnswer((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 42: _t->choiceQuestion((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 43: _t->endTest(); break;
        case 44: _t->stopTest((*reinterpret_cast< int(*)>(_a[1]))); break;
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::userNameChanged)) {
                *result = 0;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::connectSuccess)) {
                *result = 1;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::connectFail)) {
                *result = 2;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::loginSuccess)) {
                *result = 3;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::loggedIn)) {
                *result = 4;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::accountBlocked)) {
                *result = 5;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::accountNotExist)) {
                *result = 6;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::wrongPassword)) {
                *result = 7;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::signupSuccess)) {
                *result = 8;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::accountExist)) {
                *result = 9;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::roomListChanged)) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::topicListChanged)) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::questionListChanged)) {
                *result = 12;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::roomDetailChanged)) {
                *result = 13;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::questionChanged)) {
                *result = 14;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::aChanged)) {
                *result = 15;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::bChanged)) {
                *result = 16;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::cChanged)) {
                *result = 17;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::dChanged)) {
                *result = 18;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::userAnswerChanged)) {
                *result = 19;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::pointChanged)) {
                *result = 20;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::numberOfQuestionsChanged)) {
                *result = 21;
                return;
            }
        }
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty) {
        auto *_t = static_cast<BackEnd *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast< QString*>(_v) = _t->getUserName(); break;
        case 1: *reinterpret_cast< QVariantList*>(_v) = _t->getRoomList(); break;
        case 2: *reinterpret_cast< QVariantList*>(_v) = _t->getTopicList(); break;
        case 3: *reinterpret_cast< QVariantList*>(_v) = _t->getQuestionList(); break;
        case 4: *reinterpret_cast< QVariant*>(_v) = _t->getRoomDetail(); break;
        case 5: *reinterpret_cast< QString*>(_v) = _t->getQuestion(); break;
        case 6: *reinterpret_cast< QString*>(_v) = _t->getA(); break;
        case 7: *reinterpret_cast< QString*>(_v) = _t->getB(); break;
        case 8: *reinterpret_cast< QString*>(_v) = _t->getC(); break;
        case 9: *reinterpret_cast< QString*>(_v) = _t->getD(); break;
        case 10: *reinterpret_cast< QString*>(_v) = _t->getUserAnswer(); break;
        case 11: *reinterpret_cast< QString*>(_v) = _t->getPoint(); break;
        case 12: *reinterpret_cast< QString*>(_v) = _t->getNumberOfQuestions(); break;
        default: break;
        }
    } else if (_c == QMetaObject::WriteProperty) {
        auto *_t = static_cast<BackEnd *>(_o);
        (void)_t;
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setUserName(*reinterpret_cast< QString*>(_v)); break;
        default: break;
        }
    } else if (_c == QMetaObject::ResetProperty) {
    }
#endif // QT_NO_PROPERTIES
}

QT_INIT_METAOBJECT const QMetaObject BackEnd::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_meta_stringdata_BackEnd.data,
    qt_meta_data_BackEnd,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *BackEnd::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BackEnd::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_BackEnd.stringdata0))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int BackEnd::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
<<<<<<< HEAD
        if (_id < 36)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 36;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 36)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 36;
=======
        if (_id < 45)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 45;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 45)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 45;
>>>>>>> f08e0f9dc81e9289fe69c336711ddab8e33c7c0d
    }
#ifndef QT_NO_PROPERTIES
    else if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    } else if (_c == QMetaObject::QueryPropertyDesignable) {
        _id -= 13;
    } else if (_c == QMetaObject::QueryPropertyScriptable) {
        _id -= 13;
    } else if (_c == QMetaObject::QueryPropertyStored) {
        _id -= 13;
    } else if (_c == QMetaObject::QueryPropertyEditable) {
        _id -= 13;
    } else if (_c == QMetaObject::QueryPropertyUser) {
        _id -= 13;
    }
#endif // QT_NO_PROPERTIES
    return _id;
}

// SIGNAL 0
void BackEnd::userNameChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void BackEnd::connectSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void BackEnd::connectFail()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void BackEnd::loginSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void BackEnd::loggedIn()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void BackEnd::accountBlocked()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void BackEnd::accountNotExist()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void BackEnd::wrongPassword()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void BackEnd::signupSuccess()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void BackEnd::accountExist()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void BackEnd::roomListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}

// SIGNAL 11
void BackEnd::topicListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 11, nullptr);
}

// SIGNAL 12
void BackEnd::questionListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void BackEnd::roomDetailChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void BackEnd::questionChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 14, nullptr);
}

// SIGNAL 15
void BackEnd::aChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 15, nullptr);
}

// SIGNAL 16
void BackEnd::bChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 16, nullptr);
}

// SIGNAL 17
void BackEnd::cChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 17, nullptr);
}

// SIGNAL 18
void BackEnd::dChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 18, nullptr);
}

// SIGNAL 19
void BackEnd::userAnswerChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 19, nullptr);
}

// SIGNAL 20
void BackEnd::pointChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 20, nullptr);
}

// SIGNAL 21
void BackEnd::numberOfQuestionsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 21, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
