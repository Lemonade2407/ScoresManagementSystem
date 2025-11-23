#include "modify_college_student.h"
#include "ui_modify_college_student.h"
#include "database.h"
#include <QMessageBox>

modify_college_student::modify_college_student(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::modify_college_student)
{
    ui->setupUi(this);
}

modify_college_student::~modify_college_student()
{
    delete ui;
}

void modify_college_student::setModifyMode(bool isModify, const QString& originalId)
{
    m_isModifyMode = isModify;
    m_originalId = originalId;
}

void modify_college_student::receive_student_info(QString id, QString name, GENDER gender, int age, QString class_name)
{
    m_stu = college_student(id, name, gender, age, class_name, 0, 0, 0, 0);
}

void modify_college_student::fill_scores(double major, double english, double programming, double advance_math)
{
    ui->lineEdit_major->setText(QString::number(major));
    ui->lineEdit_english->setText(QString::number(english));
    ui->lineEdit_programming->setText(QString::number(programming));
    ui->lineEdit_advance_math->setText(QString::number(advance_math));
}

void modify_college_student::on_btm_save_clicked()
{
    // 获取成绩信息
    QString majorText = ui->lineEdit_major->text();
    QString englishText = ui->lineEdit_english->text();
    QString programmingText = ui->lineEdit_programming->text();
    QString advanceMathText = ui->lineEdit_advance_math->text();

    // 验证成绩是否填写
    if (majorText.isEmpty() || englishText.isEmpty() || programmingText.isEmpty() || advanceMathText.isEmpty()) {
        QMessageBox::warning(this, "错误", "请填写完整的成绩信息");
        return;
    }

    double major = majorText.toDouble();
    double english = englishText.toDouble();
    double programming = programmingText.toDouble();
    double advance_math = advanceMathText.toDouble();

    // 验证成绩范围
    if (major < 0 || major > 100 || english < 0 || english > 100 ||
        programming < 0 || programming > 100 || advance_math < 0 || advance_math > 100) {
        QMessageBox::warning(this, "错误", "成绩必须在0-100之间");
        return;
    }

    // 创建完整的学生对象（包含成绩）
    college_student complete_student(m_stu.getId(), m_stu.getName(), m_stu.getGender(),
                                     m_stu.getAge(), m_stu.getClassNum(),
                                     major, english, programming, advance_math);

    // 保存到数据库
    db_student& db = db_student::get_instance();
    bool success = false;

    if (m_isModifyMode) {
        // 修改模式
        success = db.modify_student(m_originalId, complete_student, PRIMARY);
    } else {
        // 添加模式
        success = db.add_student(complete_student, PRIMARY);
    }

    if (success) {
        QMessageBox::information(this, "成功", m_isModifyMode ? "学生信息修改成功！" : "学生信息添加成功！");
        emit save_success();
        this->hide();
    } else {
        QMessageBox::warning(this, "错误", m_isModifyMode ? "修改失败，请检查学号是否重复或数据库连接" : "保存失败，请检查学号是否重复或数据库连接");
    }
}

void modify_college_student::on_btm_return_clicked()
{
    QString id = m_stu.getId();
    QString name = m_stu.getName();
    QString gender = (m_stu.getGender() == MALE) ? "男" : "女";
    int age = m_stu.getAge();
    QString class_name = m_stu.getClassNum();

    // 发射信号，传递学生信息回modify_page
    emit back_to_modify_page(id, name, gender, age, class_name);

    // 隐藏当前窗口
    this->hide();
}
