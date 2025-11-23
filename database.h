#ifndef DATABASE_H
#define DATABASE_H

#include<QSqlDatabase>
#include<QMessageBox>
#include"student.h"
#include <QFile>
#include <QTextStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

class user{
public:
    QString id;
    QString password;
};

class db_student
{
public:
    //获取单例实例
    static db_student& get_instance()
    {
        static db_student instance;
        return instance;
    }
    // 删除拷贝构造函数和赋值运算符
    db_student(const db_student&) = delete;
    db_student& operator=(const db_student&) = delete;

    bool init();

    QVector<student*> get_student_information();
    double get_average_score(QVector<double>subject_scores);
    bool add_student(student& stu,STUDENT_TYPE type);
    bool delet_student(QString& student_id);
    bool modify_student(QString& original_id, student& stu, STUDENT_TYPE type);
    student* get_student_by_id(QString& student_id);
    QVector<student*> search_students(const QString& keyword);
    QVector<student*> get_sorted_students(STUDENT_TYPE type, const QString& sortField, const QString& sortOrder);
    int get_student_count(STUDENT_TYPE type);
    QMap<QString, double> get_subject_averages(STUDENT_TYPE type);
    QMap<QString, double> get_fail_rates(STUDENT_TYPE type);
    double get_total_average(STUDENT_TYPE type);


    bool valid_user(QString& id,QString& password);
    bool add_user(QString& id,QString& password);

    bool save_to_file(const QString& filename);
    bool load_from_file(const QString& filename);
private:
    QSqlDatabase m_db;
    //私有构造函数
    db_student()=default;
};

#endif // DATABASE_H
