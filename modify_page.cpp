#include "modify_page.h"
#include "ui_modify_page.h"
#include <QMessageBox>
#include <QDebug>
#include "database.h"

modify_page::modify_page(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::modify_page)
    ,m_primary(new modify_primary_student)
    ,m_middle(new modify_middle_student)
    ,m_college(new modify_college_student)
{
    ui->setupUi(this);
    ui->lineEdit_gender->setPlaceholderText("请输入男/女");

    // 连接信号，传递学生信息到成绩页面
    connect(this, &modify_page::send_student_info, m_primary, &modify_primary_student::receive_student_info);
    connect(this, &modify_page::send_student_info, m_middle, &modify_middle_student::receive_student_info);
    connect(this, &modify_page::send_student_info, m_college, &modify_college_student::receive_student_info);

    // 连接返回信号
    connect(m_primary, &modify_primary_student::back_to_modify_page, this, &modify_page::receive_student_info);
    connect(m_middle, &modify_middle_student::back_to_modify_page, this, &modify_page::receive_student_info);
    connect(m_college, &modify_college_student::back_to_modify_page, this, &modify_page::receive_student_info);

    // 连接保存成功信号
    connect(m_primary, &modify_primary_student::save_success, this, &modify_page::save_success);
    connect(m_middle, &modify_middle_student::save_success, this, &modify_page::save_success);
    connect(m_college, &modify_college_student::save_success, this, &modify_page::save_success);
}

modify_page::~modify_page()
{
    delete ui;
}

void modify_page::on_btm_return_clicked()
{
    emit back_to_main_page();
}

void modify_page::setStudentType(STUDENT_TYPE type)
{
    // 根据学生类型设置对应的单选按钮
    switch(type) {
    case PRIMARY:
        ui->btm_primary_student->setChecked(true);
        break;
    case MIDDLE:
        ui->btm_middle_student->setChecked(true);
        break;
    case COLLEGE:
        ui->btm_college_student->setChecked(true);
        break;
    default:
        break;
    }
}

void modify_page::on_btm_move_on_clicked()
{
    // 获取基本信息
    QString student_id = ui->lineEdit_id->text();
    QString name = ui->lineEdit_name->text();
    QString gender_str = ui->lineEdit_gender->text();
    int age = ui->lineEdit_age->text().toInt();
    QString class_name = ui->lineEdit_class_num->text();

    // 验证基本信息
    if (student_id.isEmpty() || name.isEmpty() || gender_str.isEmpty() || class_name.isEmpty()) {
        QMessageBox::warning(this, "错误", "请填写完整的学生信息");
        return;
    }

    GENDER gender;
    if (gender_str != "男" && gender_str != "女") {
        QMessageBox::warning(this, "错误", "性别输入错误，请输入男/女");
        return;
    }
    else if(gender_str=="男")
    {
        gender=MALE;
    }
    else if(gender_str=="女")
    {
        gender=FEMALE;
    }

    if (!(age >= 0 && age < 100)) {
        QMessageBox::warning(this, "错误", "请输入有效的年龄(1-100)");
        return;
    }

    // 检查是否是修改模式（通过检查学号是否已存在）
    db_student& db = db_student::get_instance();
    student* existing_stu = db.get_student_by_id(student_id);
    bool isModifyMode = (existing_stu != nullptr);
    QString originalId = student_id; // 如果是修改模式，原始学号就是当前学号

    if (ui->btm_primary_student->isChecked()) {
        emit send_student_info(student_id, name, gender, age, class_name);

        // 设置修改模式
        m_primary->setModifyMode(isModifyMode, originalId);

        // 如果是从修改模式进入，填充成绩信息
        if (existing_stu && existing_stu->getType() == PRIMARY) {
            primary_student* ps = dynamic_cast<primary_student*>(existing_stu);
            if (ps) {
                m_primary->fill_scores(ps->getEnglish(), ps->getMath(), ps->getChinese());
            }
        }

        this->hide();
        m_primary->show();
    } else if (ui->btm_middle_student->isChecked()) {
        emit send_student_info(student_id, name, gender, age, class_name);

        m_middle->setModifyMode(isModifyMode, originalId);

        if (existing_stu && existing_stu->getType() == MIDDLE) {
            middle_student* ms = dynamic_cast<middle_student*>(existing_stu);
            if (ms) {
                m_middle->fill_scores(ms->getEnglish(), ms->getMath(), ms->getChinese(),
                                      ms->getGeography(), ms->getHistory());
            }
        }

        this->hide();
        m_middle->show();
    } else if (ui->btm_college_student->isChecked()) {
        emit send_student_info(student_id, name, gender, age, class_name);

        m_college->setModifyMode(isModifyMode, originalId);

        if (existing_stu && existing_stu->getType() == COLLEGE) {
            college_student* cs = dynamic_cast<college_student*>(existing_stu);
            if (cs) {
                m_college->fill_scores(cs->getMajor(), cs->getEnglish(),
                                       cs->getProgramming(), cs->getAdvanceMath());
            }
        }

        this->hide();
        m_college->show();
    } else {
        QMessageBox::warning(this, "错误", "请选择学生类型");
    }
}
void modify_page::fill_student_info(QString id, QString name, QString gender, int age, QString class_name)
{
    // 将学生信息填充到对应的输入框中
    ui->lineEdit_id->setText(id);
    ui->lineEdit_name->setText(name);
    ui->lineEdit_gender->setText(gender);
    ui->lineEdit_age->setText(QString::number(age));
    ui->lineEdit_class_num->setText(class_name);
}

void modify_page::clear_student_info()
{
    // 清空所有输入框
    ui->lineEdit_id->clear();
    ui->lineEdit_name->clear();
    ui->lineEdit_gender->clear();
    ui->lineEdit_age->clear();
    ui->lineEdit_class_num->clear();

    // 重置单选按钮
    ui->btm_primary_student->setChecked(true);
}

void modify_page::receive_student_info(QString id, QString name, QString gender, int age, QString class_name)
{
    // 显示当前页面
    this->show();

    // 填充学生信息到界面
    fill_student_info(id, name, gender, age, class_name);

    qDebug() << "从学生页面返回，恢复学生信息:" << name << "ID:" << id;
}

void modify_page::save_success()
{
    // 清空当前页面的学生信息
    clear_student_info();

    // 返回主页面
    emit back_to_main_page();
    this->hide();

    qDebug() << "学生信息保存成功，返回主页面";
}
