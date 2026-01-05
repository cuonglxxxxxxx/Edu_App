#ifndef BACKEND_H
#define BACKEND_H
#include <QObject>
#include <QVariant>
#include <string>

extern "C" {
#include "client.h"
}

class BackEnd : public QObject
{
    Q_OBJECT
public:
    static std::string server_ip;
    static int server_port;
    int status_game;
    QString question;
    QString a;
    QString b;
    QString c;
    QString d;
    QString userAnswer;
    QString point;
    QString number_of_questions;
    QVariant room_detail;




    static BackEnd *instance;
    Q_PROPERTY(QString user_name READ getUserName WRITE setUserName NOTIFY userNameChanged);
    Q_PROPERTY(QVariantList room_list READ getRoomList NOTIFY roomListChanged);
    Q_PROPERTY(QVariantList topic_list READ getTopicList NOTIFY topicListChanged);
    Q_PROPERTY(QVariantList question_list READ getQuestionList NOTIFY questionListChanged);
    Q_PROPERTY(QVariantList room_statistics READ getRoomStatistics NOTIFY roomStatisticsChanged);
    Q_PROPERTY(QVariantList user_history READ getUserHistory NOTIFY userHistoryChanged);
    Q_PROPERTY(QVariant room_detail READ getRoomDetail NOTIFY roomDetailChanged);
    Q_PROPERTY(QString question READ getQuestion NOTIFY questionChanged);
    Q_PROPERTY(QString a READ getA NOTIFY aChanged);
    Q_PROPERTY(QString b READ getB NOTIFY bChanged);
    Q_PROPERTY(QString c READ getC NOTIFY cChanged);
    Q_PROPERTY(QString d READ getD NOTIFY dChanged);
    Q_PROPERTY(QString userAnswer READ getUserAnswer NOTIFY userAnswerChanged);
    // Q_PROPERTY(int time_remaining READ getTimeRemaining WRITE setTimeRemaining NOTIFY timeRemainChanged);
    Q_PROPERTY(QString point READ getPoint NOTIFY pointChanged);
    Q_PROPERTY(QString number_of_questions READ getNumberOfQuestions NOTIFY numberOfQuestionsChanged);

    explicit BackEnd(QObject *parent = nullptr);
    ~BackEnd();

    QString getUserName() const;
    QVariantList getRoomList() const;
    QVariantList getTopicList() const;
    QVariantList getQuestionList() const;
    QVariantList getRoomStatistics() const;
    QVariantList getUserHistory() const;
    QVariant getRoomDetail() const;
    QString getQuestion();
    QString getA();
    QString getB();
    QString getC();
    QString getD();
    QString getUserAnswer();
    QString getPoint();
    QString getNumberOfQuestions();
    // int getTimeRemaining();



    void setUserName(const QString &value);
    void setTimeRemaining(int value);

    Q_INVOKABLE void connectToServer();
    Q_INVOKABLE void disconnectToServer();
    Q_INVOKABLE void signIn(QString username, QString password);
    Q_INVOKABLE void signUp(QString username, QString password);
    Q_INVOKABLE void logOut();
    Q_INVOKABLE void new_room(QString isPublic, QString topicSelection, int total_time, QString openTime, QString closeTime, int type = 0);
    Q_INVOKABLE void list_room();
    Q_INVOKABLE void joinRoomByCode(QString roomCode); // Hàm mới
    Q_INVOKABLE void list_topics();
    Q_INVOKABLE void list_questions(QString topicId);
    Q_INVOKABLE void create_topic(QString name, int isPublic);
    Q_INVOKABLE void edit_topic(QString id, QString name, int isPublic);
    Q_INVOKABLE void delete_topic(QString id);
    Q_INVOKABLE void add_question(QString topicId, QString content, QString a, QString b, QString c, QString d, QString correct);
    Q_INVOKABLE void create_topic_with_questions(QString name, int isPublic, QString questionsStr);
    Q_INVOKABLE void delete_question(QString id);
    Q_INVOKABLE void edit_question(QString id, QString content, QString a, QString b, QString c, QString d, QString correct);
    Q_INVOKABLE void room_details(QString room_id);
    Q_INVOKABLE void copyToClipboard(QString text); // Hàm mới
    Q_INVOKABLE void start_test(int room_id);
    Q_INVOKABLE void resume_test(int room_id);
    Q_INVOKABLE void choiceAnswer(QString answer);
    Q_INVOKABLE void choiceQuestion(QString question_id);
    Q_INVOKABLE void endTest();
    Q_INVOKABLE void stopTest(int times);
    Q_INVOKABLE void getRoomStatisticsData(QString roomId);
    Q_INVOKABLE void getUserHistoryData();
    // Q_INVOKABLE void getTimeRemain(int session_id);

signals:
    void userNameChanged();
    void connectSuccess();
    void connectFail();
    void loginSuccess();
    void loggedIn();
    void accountBlocked();
    void accountNotExist();
    void wrongPassword();
    void signupSuccess();
    void accountExist();
    void joinRoomSuccess(QString roomId); // Signal mới
    void joinRoomFailed(QString message); // Signal mới
    void roomListChanged();
    void topicListChanged();
    void questionListChanged();
    void roomStatisticsChanged();
    void userHistoryChanged();
    void roomDetailChanged();
    void questionChanged();
    void aChanged();
    void bChanged();
    void cChanged();
    void dChanged();
    void userAnswerChanged();
    void pointChanged();
    void numberOfQuestionsChanged();
    // void timeRemainChanged();


private:
    QString user_name;
    QVariantList room_list;
    QVariantList topic_list;
    QVariantList question_list;
    QVariantList room_statistics;
    QVariantList user_history;
};
#endif // BACKEND_H
