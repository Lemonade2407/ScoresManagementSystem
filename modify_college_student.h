#ifndef MODIFY_COLLEGE_STUDENT_H
#define MODIFY_COLLEGE_STUDENT_H

#include <QWidget>
#include "student.h"

namespace Ui {
class modify_college_student;
}

class modify_college_student : public QWidget
{
    Q_OBJECT

public:
    explicit modify_college_student(QWidget *parent = nullptr);
    ~modify_college_student();

public slots:
    void receive_student_info(QString id, QString name, GENDER gender, int age, QString class_name);

    void fill_scores(double major, double english, double programming, double advance_math);

    void setModifyMode(bool isModify, const QString& originalId = "");

private slots:
    void on_btm_save_clicked();

    void on_btm_return_clicked();

signals:
    void back_to_modify_page(QString id, QString name, QString gender, int age, QString class_name);
    void save_success();  // 添加保存成功信号

private:
    Ui::modify_college_student *ui;
    college_student m_stu;
    bool m_isModifyMode;      // 新增：是否为修改模式
    QString m_originalId;
};

#endif // MODIFY_COLLEGE_STUDENT_H
