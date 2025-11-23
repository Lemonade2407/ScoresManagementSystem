#include "log_in.h"
#include "ui_log_in.h"
#include "main_page.h"
#include <QMessageBox>
#include "database.h"

log_in::log_in(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::log_in)
    ,m_main_page(new main_page)
{
    ui->setupUi(this);
    ui->lineEdit_password->setEchoMode(QLineEdit::Password);

    db_student& db=db_student::get_instance();

    if (!db.init()) {
        QMessageBox::critical(this, "错误", "数据库初始化失败！");
    }

    connect(this,&log_in::send_login_success,this,[&](){
        this->hide();
        m_main_page->show();
    });

    connect(m_main_page, &main_page::back_to_login, this, [&]() {
        m_main_page->hide();
        this->show();
    });
}

log_in::~log_in()
{
    delete ui;
}

void log_in::on_btm_exit_clicked()
{
    exit(0);
}


void log_in::on_btm_login_clicked()
{
    QString id=ui->lineEdit_id->text();
    QString password=ui->lineEdit_password->text();

    if(id.isEmpty())
    {
        QMessageBox::critical(this,"错误","账号不可为空！");
        return;
    }
    if(password.isEmpty())
    {
        QMessageBox::critical(this,"错误","密码不可为空！");
        return;
    }

    db_student& db=db_student::get_instance();
    if (db.valid_user(id, password)) {
        QMessageBox::information(this, "成功", "登录成功！");
        ui->lineEdit_id->clear();
        ui->lineEdit_password->clear();
        emit send_login_success();
    }
    else {
        QMessageBox::critical(this, "错误", "账号或密码错误！");
        ui->lineEdit_password->clear();
        ui->lineEdit_password->setFocus();
    }

}


void log_in::on_btm_register_clicked()
{
    QString id=ui->lineEdit_id->text();
    QString password=ui->lineEdit_password->text();

    if(id.isEmpty())
    {
        QMessageBox::critical(this,"错误","账号不可为空！");
        return;
    }
    if(password.isEmpty())
    {
        QMessageBox::critical(this,"错误","密码不可为空！");
        return;
    }
    db_student& db=db_student::get_instance();
    if (db.add_user(id, password)) {
        QMessageBox::information(this, "成功", "注册成功！");
        ui->lineEdit_password->clear();
    }
    else {
        QMessageBox::critical(this, "错误", "注册失败,用户已存在！");
        ui->lineEdit_id->clear();
        ui->lineEdit_password->clear();
    }

}

