#ifndef MODIFY_PAGE_H
#define MODIFY_PAGE_H

#include <QWidget>
#include "student.h"
#include"modify_primary_student.h"
#include"modify_middle_student.h"
#include"modify_college_student.h"

namespace Ui {
class modify_page;
}

class modify_page : public QWidget
{
    Q_OBJECT

public:
    explicit modify_page(QWidget *parent = nullptr);
    ~modify_page();
    student* add_student_base_information();

    void fill_student_info(QString id, QString name, QString gender, int age, QString class_name);
    void setStudentType(STUDENT_TYPE type);

signals:
    void back_to_main_page();
    void send_student_info(QString id, QString name, GENDER gender, int age, QString class_name);

public slots:
    void receive_student_info(QString id, QString name, QString gender, int age, QString class_name);
    void save_success();

private slots:
    void on_btm_return_clicked();

    void on_btm_move_on_clicked();

private:
    Ui::modify_page *ui;
    modify_primary_student *m_primary;
    modify_middle_student *m_middle;
    modify_college_student *m_college;

    void clear_student_info();
};

#endif // MODIFY_PAGE_H
