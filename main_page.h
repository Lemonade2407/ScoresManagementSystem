#ifndef MAIN_PAGE_H
#define MAIN_PAGE_H

#include <QWidget>
#include "ui_main_page.h"
#include "student.h"
#include "modify_page.h"

namespace Ui {
class main_page;
}

class main_page : public QWidget
{
    Q_OBJECT

public:
    explicit main_page(QWidget *parent = nullptr);
    ~main_page();

signals:
    void back_to_modify_page(QString id, QString name, QString gender, int age, QString class_name);

private slots:
    void on_btm_exit_clicked();

    void on_btm_show_clicked();

    void on_btm_add_clicked();

    void on_btm_delet_clicked();

    void on_btm_modify_clicked();

    void on_btm_search_clicked();

    void on_btm_order_clicked();
    void on_cb_order_type_currentIndexChanged(int index);

    void on_cb_static_type_currentIndexChanged(int index);
    void on_btm_statistics_clicked();

    void on_btm_read_clicked();

    void on_btm_save_clicked();

signals:
    void back_to_login();
    void add_student();

private:
    Ui::main_page *ui;
    modify_page *m_modify_page;

    void setup_TableWidget(STUDENT_TYPE type);
    void displayStudents(QVector<student*>& students);
    void initSortComboBoxes();
    void updateSortFields(STUDENT_TYPE type);
    void initStatisticsComboBoxes();
    void updateStatisticsContent(STUDENT_TYPE type);
};

#endif // MAIN_PAGE_H
