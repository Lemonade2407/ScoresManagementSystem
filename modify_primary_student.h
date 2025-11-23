#ifndef MODIFY_PRIMARY_STUDENT_H
#define MODIFY_PRIMARY_STUDENT_H

#include <QWidget>
#include "student.h"

namespace Ui {
class modify_primary_student;
}

class modify_primary_student : public QWidget
{
    Q_OBJECT

public:
    explicit modify_primary_student(QWidget *parent = nullptr);
    ~modify_primary_student();

public slots:
    void receive_student_info(QString id, QString name, GENDER gender, int age, QString class_name);

    void fill_scores(double english, double math, double chinese);

    void setModifyMode(bool isModify, const QString& originalId = "");
private slots:
    void on_btm_save_clicked();

    void on_btm_return_clicked();

signals:
    void back_to_modify_page(QString id, QString name, QString gender, int age, QString class_name);
    void save_success();

private:
    Ui::modify_primary_student *ui;
    primary_student m_stu;
    bool m_isModifyMode;      // 新增：是否为修改模式
    QString m_originalId;
};

#endif // MODIFY_PRIMARY_STUDENT_H
