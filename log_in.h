#ifndef LOG_IN_H
#define LOG_IN_H

#include <QWidget>
#include "main_page.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class log_in;
}
QT_END_NAMESPACE

class log_in : public QWidget
{
    Q_OBJECT

public:
    log_in(QWidget *parent = nullptr);
    ~log_in();

private slots:
    void on_btm_exit_clicked();

    void on_btm_login_clicked();
    void on_btm_register_clicked();

signals:
    void send_login_success();

private:
    Ui::log_in *ui;
    main_page *m_main_page;
};
#endif // LOG_IN_H
