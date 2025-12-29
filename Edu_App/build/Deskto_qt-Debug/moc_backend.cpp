/****************************************************************************
** Meta object code from reading C++ file 'backend.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.15.13)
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
#error "This file was generated using the moc from 5.15.13. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_BackEnd_t {
    QByteArrayData data[83];
    char stringdata0[949];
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
QT_MOC_LITERAL(12, 146, 15), // "joinRoomSuccess"
QT_MOC_LITERAL(13, 162, 6), // "roomId"
QT_MOC_LITERAL(14, 169, 14), // "joinRoomFailed"
QT_MOC_LITERAL(15, 184, 7), // "message"
QT_MOC_LITERAL(16, 192, 15), // "roomListChanged"
QT_MOC_LITERAL(17, 208, 16), // "topicListChanged"
QT_MOC_LITERAL(18, 225, 19), // "questionListChanged"
QT_MOC_LITERAL(19, 245, 17), // "roomDetailChanged"
QT_MOC_LITERAL(20, 263, 15), // "questionChanged"
QT_MOC_LITERAL(21, 279, 8), // "aChanged"
QT_MOC_LITERAL(22, 288, 8), // "bChanged"
QT_MOC_LITERAL(23, 297, 8), // "cChanged"
QT_MOC_LITERAL(24, 306, 8), // "dChanged"
QT_MOC_LITERAL(25, 315, 17), // "userAnswerChanged"
QT_MOC_LITERAL(26, 333, 12), // "pointChanged"
QT_MOC_LITERAL(27, 346, 24), // "numberOfQuestionsChanged"
QT_MOC_LITERAL(28, 371, 15), // "connectToServer"
QT_MOC_LITERAL(29, 387, 18), // "disconnectToServer"
QT_MOC_LITERAL(30, 406, 6), // "signIn"
QT_MOC_LITERAL(31, 413, 8), // "username"
QT_MOC_LITERAL(32, 422, 8), // "password"
QT_MOC_LITERAL(33, 431, 6), // "signUp"
QT_MOC_LITERAL(34, 438, 6), // "logOut"
QT_MOC_LITERAL(35, 445, 8), // "new_room"
QT_MOC_LITERAL(36, 454, 8), // "isPublic"
QT_MOC_LITERAL(37, 463, 14), // "topicSelection"
QT_MOC_LITERAL(38, 478, 10), // "total_time"
QT_MOC_LITERAL(39, 489, 9), // "list_room"
QT_MOC_LITERAL(40, 499, 14), // "joinRoomByCode"
QT_MOC_LITERAL(41, 514, 8), // "roomCode"
QT_MOC_LITERAL(42, 523, 11), // "list_topics"
QT_MOC_LITERAL(43, 535, 14), // "list_questions"
QT_MOC_LITERAL(44, 550, 7), // "topicId"
QT_MOC_LITERAL(45, 558, 12), // "create_topic"
QT_MOC_LITERAL(46, 571, 4), // "name"
QT_MOC_LITERAL(47, 576, 10), // "edit_topic"
QT_MOC_LITERAL(48, 587, 2), // "id"
QT_MOC_LITERAL(49, 590, 12), // "delete_topic"
QT_MOC_LITERAL(50, 603, 12), // "add_question"
QT_MOC_LITERAL(51, 616, 7), // "content"
QT_MOC_LITERAL(52, 624, 1), // "a"
QT_MOC_LITERAL(53, 626, 1), // "b"
QT_MOC_LITERAL(54, 628, 1), // "c"
QT_MOC_LITERAL(55, 630, 1), // "d"
QT_MOC_LITERAL(56, 632, 7), // "correct"
QT_MOC_LITERAL(57, 640, 27), // "create_topic_with_questions"
QT_MOC_LITERAL(58, 668, 12), // "questionsStr"
QT_MOC_LITERAL(59, 681, 15), // "delete_question"
QT_MOC_LITERAL(60, 697, 13), // "edit_question"
QT_MOC_LITERAL(61, 711, 12), // "room_details"
QT_MOC_LITERAL(62, 724, 7), // "room_id"
QT_MOC_LITERAL(63, 732, 15), // "copyToClipboard"
QT_MOC_LITERAL(64, 748, 4), // "text"
QT_MOC_LITERAL(65, 753, 10), // "start_test"
QT_MOC_LITERAL(66, 764, 11), // "resume_test"
QT_MOC_LITERAL(67, 776, 12), // "choiceAnswer"
QT_MOC_LITERAL(68, 789, 6), // "answer"
QT_MOC_LITERAL(69, 796, 14), // "choiceQuestion"
QT_MOC_LITERAL(70, 811, 11), // "question_id"
QT_MOC_LITERAL(71, 823, 7), // "endTest"
QT_MOC_LITERAL(72, 831, 8), // "stopTest"
QT_MOC_LITERAL(73, 840, 5), // "times"
QT_MOC_LITERAL(74, 846, 9), // "user_name"
QT_MOC_LITERAL(75, 856, 9), // "room_list"
QT_MOC_LITERAL(76, 866, 10), // "topic_list"
QT_MOC_LITERAL(77, 877, 13), // "question_list"
QT_MOC_LITERAL(78, 891, 11), // "room_detail"
QT_MOC_LITERAL(79, 903, 8), // "question"
QT_MOC_LITERAL(80, 912, 10), // "userAnswer"
QT_MOC_LITERAL(81, 923, 5), // "point"
QT_MOC_LITERAL(82, 929, 19) // "number_of_questions"

    },
    "BackEnd\0userNameChanged\0\0connectSuccess\0"
    "connectFail\0loginSuccess\0loggedIn\0"
    "accountBlocked\0accountNotExist\0"
    "wrongPassword\0signupSuccess\0accountExist\0"
    "joinRoomSuccess\0roomId\0joinRoomFailed\0"
    "message\0roomListChanged\0topicListChanged\0"
    "questionListChanged\0roomDetailChanged\0"
    "questionChanged\0aChanged\0bChanged\0"
    "cChanged\0dChanged\0userAnswerChanged\0"
    "pointChanged\0numberOfQuestionsChanged\0"
    "connectToServer\0disconnectToServer\0"
    "signIn\0username\0password\0signUp\0logOut\0"
    "new_room\0isPublic\0topicSelection\0"
    "total_time\0list_room\0joinRoomByCode\0"
    "roomCode\0list_topics\0list_questions\0"
    "topicId\0create_topic\0name\0edit_topic\0"
    "id\0delete_topic\0add_question\0content\0"
    "a\0b\0c\0d\0correct\0create_topic_with_questions\0"
    "questionsStr\0delete_question\0edit_question\0"
    "room_details\0room_id\0copyToClipboard\0"
    "text\0start_test\0resume_test\0choiceAnswer\0"
    "answer\0choiceQuestion\0question_id\0"
    "endTest\0stopTest\0times\0user_name\0"
    "room_list\0topic_list\0question_list\0"
    "room_detail\0question\0userAnswer\0point\0"
    "number_of_questions"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_BackEnd[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      49,   14, // methods
      13,  392, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
      24,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,  259,    2, 0x06 /* Public */,
       3,    0,  260,    2, 0x06 /* Public */,
       4,    0,  261,    2, 0x06 /* Public */,
       5,    0,  262,    2, 0x06 /* Public */,
       6,    0,  263,    2, 0x06 /* Public */,
       7,    0,  264,    2, 0x06 /* Public */,
       8,    0,  265,    2, 0x06 /* Public */,
       9,    0,  266,    2, 0x06 /* Public */,
      10,    0,  267,    2, 0x06 /* Public */,
      11,    0,  268,    2, 0x06 /* Public */,
      12,    1,  269,    2, 0x06 /* Public */,
      14,    1,  272,    2, 0x06 /* Public */,
      16,    0,  275,    2, 0x06 /* Public */,
      17,    0,  276,    2, 0x06 /* Public */,
      18,    0,  277,    2, 0x06 /* Public */,
      19,    0,  278,    2, 0x06 /* Public */,
      20,    0,  279,    2, 0x06 /* Public */,
      21,    0,  280,    2, 0x06 /* Public */,
      22,    0,  281,    2, 0x06 /* Public */,
      23,    0,  282,    2, 0x06 /* Public */,
      24,    0,  283,    2, 0x06 /* Public */,
      25,    0,  284,    2, 0x06 /* Public */,
      26,    0,  285,    2, 0x06 /* Public */,
      27,    0,  286,    2, 0x06 /* Public */,

 // methods: name, argc, parameters, tag, flags
      28,    0,  287,    2, 0x02 /* Public */,
      29,    0,  288,    2, 0x02 /* Public */,
      30,    2,  289,    2, 0x02 /* Public */,
      33,    2,  294,    2, 0x02 /* Public */,
      34,    0,  299,    2, 0x02 /* Public */,
      35,    3,  300,    2, 0x02 /* Public */,
      39,    0,  307,    2, 0x02 /* Public */,
      40,    1,  308,    2, 0x02 /* Public */,
      42,    0,  311,    2, 0x02 /* Public */,
      43,    1,  312,    2, 0x02 /* Public */,
      45,    2,  315,    2, 0x02 /* Public */,
      47,    3,  320,    2, 0x02 /* Public */,
      49,    1,  327,    2, 0x02 /* Public */,
      50,    7,  330,    2, 0x02 /* Public */,
      57,    3,  345,    2, 0x02 /* Public */,
      59,    1,  352,    2, 0x02 /* Public */,
      60,    7,  355,    2, 0x02 /* Public */,
      61,    1,  370,    2, 0x02 /* Public */,
      63,    1,  373,    2, 0x02 /* Public */,
      65,    1,  376,    2, 0x02 /* Public */,
      66,    1,  379,    2, 0x02 /* Public */,
      67,    1,  382,    2, 0x02 /* Public */,
      69,    1,  385,    2, 0x02 /* Public */,
      71,    0,  388,    2, 0x02 /* Public */,
      72,    1,  389,    2, 0x02 /* Public */,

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
    QMetaType::Void, QMetaType::QString,   13,
    QMetaType::Void, QMetaType::QString,   15,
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
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   31,   32,
    QMetaType::Void, QMetaType::QString, QMetaType::QString,   31,   32,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Int,   36,   37,   38,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   41,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   44,
    QMetaType::Void, QMetaType::QString, QMetaType::Int,   46,   36,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::Int,   48,   46,   36,
    QMetaType::Void, QMetaType::QString,   48,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   44,   51,   52,   53,   54,   55,   56,
    QMetaType::Void, QMetaType::QString, QMetaType::Int, QMetaType::QString,   46,   36,   58,
    QMetaType::Void, QMetaType::QString,   48,
    QMetaType::Void, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString, QMetaType::QString,   48,   51,   52,   53,   54,   55,   56,
    QMetaType::Void, QMetaType::QString,   62,
    QMetaType::Void, QMetaType::QString,   64,
    QMetaType::Void, QMetaType::Int,   62,
    QMetaType::Void, QMetaType::Int,   62,
    QMetaType::Void, QMetaType::QString,   68,
    QMetaType::Void, QMetaType::QString,   70,
    QMetaType::Void,
    QMetaType::Void, QMetaType::Int,   73,

 // properties: name, type, flags
      74, QMetaType::QString, 0x00495003,
      75, QMetaType::QVariantList, 0x00495001,
      76, QMetaType::QVariantList, 0x00495001,
      77, QMetaType::QVariantList, 0x00495001,
      78, QMetaType::QVariant, 0x00495001,
      79, QMetaType::QString, 0x00495001,
      52, QMetaType::QString, 0x00495001,
      53, QMetaType::QString, 0x00495001,
      54, QMetaType::QString, 0x00495001,
      55, QMetaType::QString, 0x00495001,
      80, QMetaType::QString, 0x00495001,
      81, QMetaType::QString, 0x00495001,
      82, QMetaType::QString, 0x00495001,

 // properties: notify_signal_id
       0,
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
      22,
      23,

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
        case 10: _t->joinRoomSuccess((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 11: _t->joinRoomFailed((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 12: _t->roomListChanged(); break;
        case 13: _t->topicListChanged(); break;
        case 14: _t->questionListChanged(); break;
        case 15: _t->roomDetailChanged(); break;
        case 16: _t->questionChanged(); break;
        case 17: _t->aChanged(); break;
        case 18: _t->bChanged(); break;
        case 19: _t->cChanged(); break;
        case 20: _t->dChanged(); break;
        case 21: _t->userAnswerChanged(); break;
        case 22: _t->pointChanged(); break;
        case 23: _t->numberOfQuestionsChanged(); break;
        case 24: _t->connectToServer(); break;
        case 25: _t->disconnectToServer(); break;
        case 26: _t->signIn((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 27: _t->signUp((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2]))); break;
        case 28: _t->logOut(); break;
        case 29: _t->new_room((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 30: _t->list_room(); break;
        case 31: _t->joinRoomByCode((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 32: _t->list_topics(); break;
        case 33: _t->list_questions((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 34: _t->create_topic((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 35: _t->edit_topic((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< int(*)>(_a[3]))); break;
        case 36: _t->delete_topic((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 37: _t->add_question((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4])),(*reinterpret_cast< QString(*)>(_a[5])),(*reinterpret_cast< QString(*)>(_a[6])),(*reinterpret_cast< QString(*)>(_a[7]))); break;
        case 38: _t->create_topic_with_questions((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3]))); break;
        case 39: _t->delete_question((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 40: _t->edit_question((*reinterpret_cast< QString(*)>(_a[1])),(*reinterpret_cast< QString(*)>(_a[2])),(*reinterpret_cast< QString(*)>(_a[3])),(*reinterpret_cast< QString(*)>(_a[4])),(*reinterpret_cast< QString(*)>(_a[5])),(*reinterpret_cast< QString(*)>(_a[6])),(*reinterpret_cast< QString(*)>(_a[7]))); break;
        case 41: _t->room_details((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 42: _t->copyToClipboard((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 43: _t->start_test((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 44: _t->resume_test((*reinterpret_cast< int(*)>(_a[1]))); break;
        case 45: _t->choiceAnswer((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 46: _t->choiceQuestion((*reinterpret_cast< QString(*)>(_a[1]))); break;
        case 47: _t->endTest(); break;
        case 48: _t->stopTest((*reinterpret_cast< int(*)>(_a[1]))); break;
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
            using _t = void (BackEnd::*)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::joinRoomSuccess)) {
                *result = 10;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)(QString );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::joinRoomFailed)) {
                *result = 11;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::roomListChanged)) {
                *result = 12;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::topicListChanged)) {
                *result = 13;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::questionListChanged)) {
                *result = 14;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::roomDetailChanged)) {
                *result = 15;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::questionChanged)) {
                *result = 16;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::aChanged)) {
                *result = 17;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::bChanged)) {
                *result = 18;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::cChanged)) {
                *result = 19;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::dChanged)) {
                *result = 20;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::userAnswerChanged)) {
                *result = 21;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::pointChanged)) {
                *result = 22;
                return;
            }
        }
        {
            using _t = void (BackEnd::*)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&BackEnd::numberOfQuestionsChanged)) {
                *result = 23;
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
        if (_id < 49)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 49;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 49)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 49;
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
void BackEnd::joinRoomSuccess(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 10, _a);
}

// SIGNAL 11
void BackEnd::joinRoomFailed(QString _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 11, _a);
}

// SIGNAL 12
void BackEnd::roomListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 12, nullptr);
}

// SIGNAL 13
void BackEnd::topicListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}

// SIGNAL 14
void BackEnd::questionListChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 14, nullptr);
}

// SIGNAL 15
void BackEnd::roomDetailChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 15, nullptr);
}

// SIGNAL 16
void BackEnd::questionChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 16, nullptr);
}

// SIGNAL 17
void BackEnd::aChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 17, nullptr);
}

// SIGNAL 18
void BackEnd::bChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 18, nullptr);
}

// SIGNAL 19
void BackEnd::cChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 19, nullptr);
}

// SIGNAL 20
void BackEnd::dChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 20, nullptr);
}

// SIGNAL 21
void BackEnd::userAnswerChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 21, nullptr);
}

// SIGNAL 22
void BackEnd::pointChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 22, nullptr);
}

// SIGNAL 23
void BackEnd::numberOfQuestionsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 23, nullptr);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
