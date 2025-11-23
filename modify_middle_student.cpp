#include "modify_middle_student.h"
#include "ui_modify_middle_student.h"
#include "database.h"
#include <QMessageBox>

modify_middle_student::modify_middle_student(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::modify_middle_student)
{
    ui->setupUi(this);
}

modify_middle_student::~modify_middle_student()
{
    delete ui;
}

void modify_middle_student::setModifyMode(bool isModify, const QString& originalId)
{
    m_isModifyMode = isModify;
    m_originalId = originalId;
}

void modify_middle_student::receive_student_info(QString id, QString name, GENDER gender, int age, QString class_name)
{
    m_stu = middle_student(id, name, gender, age, class_name, 0, 0, 0, 0, 0);
}

void modify_middle_student::fill_scores(double english, double math, double chinese, double geography, double history)
{
    ui->lineEdit_english->setText(QString::number(english));
    ui->lineEdit_math->setText(QString::number(math));
    ui->lineEdit_chinese->setText(QString::number(chinese));
    ui->lineEdit_geography->setText(QString::number(geography));
    ui->lineEdit_history->setText(QString::number(history));
}

void modify_middle_student::on_btm_save_clicked()
{
    // 获取成绩信息
    QString chineseText = ui->lineEdit_chinese->text();
    QString mathText = ui->lineEdit_math->text();
    QString englishText = ui->lineEdit_english->text();
    QString geographyText = ui->lineEdit_geography->text();
    QString historyText = ui->lineEdit_history->text();

    // 验证成绩是否填写
    if (chineseText.isEmpty() || mathText.isEmpty() || englishText.isEmpty() ||
        geographyText.isEmpty() || historyText.isEmpty()) {
        QMessageBox::warning(this, "错误", "请填写完整的成绩信息");
        return;
    }

    double chinese = chineseText.toDouble();
    double math = mathText.toDouble();
    double english = englishText.toDouble();
    double geography = geographyText.toDouble();
    double history = historyText.toDouble();

    // 验证成绩范围
    if (chinese < 0 || chinese > 100 || math < 0 || math > 100 ||
        english < 0 || english > 100 || geography < 0 || geography > 100 ||
        history < 0 || history > 100) {
        QMessageBox::warning(this, "错误", "成绩必须在0-100之间");
        return;
    }

    // 创建完整的学生对象（包含成绩）
    middle_student complete_student(m_stu.getId(), m_stu.getName(), m_stu.getGender(),
                                    m_stu.getAge(), m_stu.getClassNum(),
                                    english, math, chinese, geography, history);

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

void modify_middle_student::on_btm_return_clicked()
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
