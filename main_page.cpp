#include "main_page.h"
#include "ui_main_page.h"
#include "student.h"
#include "database.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileDialog>
#include <QFileInfo>

main_page::main_page(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::main_page)
    ,m_modify_page(new modify_page)
{
    ui->setupUi(this);
    ui->lineEdit_search->setPlaceholderText("请输入学号或姓名");

    initSortComboBoxes();
    initStatisticsComboBoxes();

    connect(this,&main_page::add_student,this,[&](){
        this->hide();
        m_modify_page->show();
    });
    connect(m_modify_page,&modify_page::back_to_main_page,this,[&](){
        m_modify_page->hide();
        this->show();
        on_btm_show_clicked();
    });

    connect(ui->cb_order_type, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &main_page::on_cb_order_type_currentIndexChanged);
    connect(ui->cb_static_type, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &main_page::on_cb_static_type_currentIndexChanged);
}

main_page::~main_page()
{
    delete ui;
}


void main_page::setup_TableWidget(STUDENT_TYPE type)
{
    switch(type)
    {
    case ALL:
    {
        // 设置表格列数和标题
        ui->tableWidget->setColumnCount(6);
        QStringList headers;
        headers << "学号" << "姓名" << "性别" << "年龄" << "班级" << "类型";
        ui->tableWidget->setHorizontalHeaderLabels(headers);

        // 设置表格属性
        ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
        ui->tableWidget->setAlternatingRowColors(true);

        // 设置列宽
        ui->tableWidget->setColumnWidth(0, 120);   // 学号
        ui->tableWidget->setColumnWidth(1, 100);   // 姓名
        ui->tableWidget->setColumnWidth(2, 80);    // 性别
        ui->tableWidget->setColumnWidth(3, 80);    // 年龄
        ui->tableWidget->setColumnWidth(4, 150);   // 班级
        ui->tableWidget->setColumnWidth(5, 100);   // 类型

        // 设置表头样式
        ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        ui->tableWidget->horizontalHeader()->setStyleSheet("QHeaderView::section{background-color: #f0f0f0; font-weight: bold;}");
        break;
    }
    case PRIMARY:
    {
        // 设置表格列数和标题
        ui->tableWidget->setColumnCount(11);
        QStringList headers;
        headers << "学号" << "姓名" << "性别" << "年龄" << "班级" << "类型" << "语文" << "数学" << "英语" << "总分" << "平均分";
        ui->tableWidget->setHorizontalHeaderLabels(headers);

        // 设置表格属性
        ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
        ui->tableWidget->setAlternatingRowColors(true);

        // 设置列宽
        ui->tableWidget->setColumnWidth(0, 120);   // 学号
        ui->tableWidget->setColumnWidth(1, 100);   // 姓名
        ui->tableWidget->setColumnWidth(2, 80);    // 性别
        ui->tableWidget->setColumnWidth(3, 80);    // 年龄
        ui->tableWidget->setColumnWidth(4, 150);   // 班级
        ui->tableWidget->setColumnWidth(5, 100);   // 类型
        ui->tableWidget->setColumnWidth(6, 80);    // 语文
        ui->tableWidget->setColumnWidth(7, 80);    // 数学
        ui->tableWidget->setColumnWidth(8, 80);    // 英语
        ui->tableWidget->setColumnWidth(9, 80);    // 总分
        ui->tableWidget->setColumnWidth(10, 80);   // 平均分

        // 设置表头样式
        ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        ui->tableWidget->horizontalHeader()->setStyleSheet("QHeaderView::section{background-color: #f0f0f0; font-weight: bold;}");
        break;
    }
    case MIDDLE:
    {
        // 设置表格列数和标题
        ui->tableWidget->setColumnCount(13);
        QStringList headers;
        headers << "学号" << "姓名" << "性别" << "年龄" << "班级" << "类型" << "语文" << "数学" << "英语" << "历史" << "地理" << "总分" << "平均分";
        ui->tableWidget->setHorizontalHeaderLabels(headers);

        // 设置表格属性
        ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
        ui->tableWidget->setAlternatingRowColors(true);

        // 设置列宽
        ui->tableWidget->setColumnWidth(0, 120);   // 学号
        ui->tableWidget->setColumnWidth(1, 100);   // 姓名
        ui->tableWidget->setColumnWidth(2, 80);    // 性别
        ui->tableWidget->setColumnWidth(3, 80);    // 年龄
        ui->tableWidget->setColumnWidth(4, 150);   // 班级
        ui->tableWidget->setColumnWidth(5, 100);   // 类型
        ui->tableWidget->setColumnWidth(6, 80);    // 语文
        ui->tableWidget->setColumnWidth(7, 80);    // 数学
        ui->tableWidget->setColumnWidth(8, 80);    // 英语
        ui->tableWidget->setColumnWidth(9, 80);    // 历史
        ui->tableWidget->setColumnWidth(10, 80);   // 地理
        ui->tableWidget->setColumnWidth(11, 80);   // 总分
        ui->tableWidget->setColumnWidth(12, 80);   // 平均分

        // 设置表头样式
        ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        ui->tableWidget->horizontalHeader()->setStyleSheet("QHeaderView::section{background-color: #f0f0f0; font-weight: bold;}");
        break;
    }
    case COLLEGE:
    {
        // 设置表格列数和标题
        ui->tableWidget->setColumnCount(12);
        QStringList headers;
        headers << "学号" << "姓名" << "性别" << "年龄" << "班级" << "类型" << "专业课" << "高等数学" << "英语" << "程序设计" << "总分" << "平均分";
        ui->tableWidget->setHorizontalHeaderLabels(headers);

        // 设置表格属性
        ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
        ui->tableWidget->setAlternatingRowColors(true);

        // 设置列宽
        ui->tableWidget->setColumnWidth(0, 120);   // 学号
        ui->tableWidget->setColumnWidth(1, 100);   // 姓名
        ui->tableWidget->setColumnWidth(2, 80);    // 性别
        ui->tableWidget->setColumnWidth(3, 80);    // 年龄
        ui->tableWidget->setColumnWidth(4, 150);   // 班级
        ui->tableWidget->setColumnWidth(5, 100);   // 类型
        ui->tableWidget->setColumnWidth(6, 80);    // 专业课
        ui->tableWidget->setColumnWidth(7, 80);    // 高等数学
        ui->tableWidget->setColumnWidth(8, 80);    // 英语
        ui->tableWidget->setColumnWidth(9, 80);    // 程序设计
        ui->tableWidget->setColumnWidth(10, 80);   // 总分
        ui->tableWidget->setColumnWidth(11, 80);   // 平均分

        // 设置表头样式
        ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        ui->tableWidget->horizontalHeader()->setStyleSheet("QHeaderView::section{background-color: #f0f0f0; font-weight: bold;}");
        break;
    }
    default:
    {
        // 默认设置（所有学生）
        ui->tableWidget->setColumnCount(6);
        QStringList headers;
        headers << "学号" << "姓名" << "性别" << "年龄" << "班级" << "类型";
        ui->tableWidget->setHorizontalHeaderLabels(headers);

        // 设置表格属性
        ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
        ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->tableWidget->horizontalHeader()->setStretchLastSection(true);
        ui->tableWidget->setAlternatingRowColors(true);

        // 设置列宽
        ui->tableWidget->setColumnWidth(0, 120);   // 学号
        ui->tableWidget->setColumnWidth(1, 100);   // 姓名
        ui->tableWidget->setColumnWidth(2, 80);    // 性别
        ui->tableWidget->setColumnWidth(3, 80);    // 年龄
        ui->tableWidget->setColumnWidth(4, 150);   // 班级
        ui->tableWidget->setColumnWidth(5, 100);   // 类型

        // 设置表头样式
        ui->tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
        ui->tableWidget->horizontalHeader()->setStyleSheet("QHeaderView::section{background-color: #f0f0f0; font-weight: bold;}");
        break;
    }
    }

    // 设置表格的其他通用属性
    ui->tableWidget->setSortingEnabled(false); // 禁用表格自带的排序，使用我们的排序功能
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->verticalHeader()->setVisible(false); // 隐藏行号

    // 设置表格字体
    ui->tableWidget->setFont(QFont("Microsoft YaHei", 9));

    // 设置表格网格线
    ui->tableWidget->setShowGrid(true);
    ui->tableWidget->setGridStyle(Qt::SolidLine);

    // 设置行高
    ui->tableWidget->verticalHeader()->setDefaultSectionSize(30);

    qDebug() << "表格设置完成，类型:" << type << "列数:" << ui->tableWidget->columnCount();
}

void main_page::displayStudents(QVector<student*>& students)
{
    ui->tableWidget->setRowCount(0);

    for (int i = 0; i < students.size(); i++) {
        student* stu = students[i];

        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);

        int col = 0;
        // 填充基础数据
        for (; col < 6; col++) {
            QTableWidgetItem *item = new QTableWidgetItem();

            switch(col) {
            case 0: // 学号
                item->setText(stu->getId());
                item->setTextAlignment(Qt::AlignCenter);
                break;
            case 1: // 姓名
                item->setText(stu->getName());
                item->setTextAlignment(Qt::AlignCenter);
                break;
            case 2: // 性别
            {
                QString genderStr = (stu->getGender() == MALE) ? "男" : "女";
                item->setText(genderStr);
                item->setTextAlignment(Qt::AlignCenter);
                break;
            }
            case 3: // 年龄
                item->setText(QString::number(stu->getAge()));
                item->setTextAlignment(Qt::AlignCenter);
                break;
            case 4: // 班级
                item->setText(stu->getClassNum());
                item->setTextAlignment(Qt::AlignCenter);
                break;
            case 5: // 类型
            {
                QString typeStr;
                switch(stu->getType()) {
                case PRIMARY: typeStr = "小学生"; break;
                case MIDDLE: typeStr = "中学生"; break;
                case COLLEGE: typeStr = "大学生"; break;
                default: typeStr = "未知"; break;
                }
                item->setText(typeStr);
                item->setTextAlignment(Qt::AlignCenter);
                break;
            }
            }

            ui->tableWidget->setItem(row, col, item);
        }

        // 填充成绩数据（根据当前表格的列数决定显示哪些成绩）
        switch(stu->getType()) {
        case PRIMARY: {
            primary_student* ps = dynamic_cast<primary_student*>(stu);
            if (ps && ui->tableWidget->columnCount() >= 11) {
                // 语文
                QTableWidgetItem *item = new QTableWidgetItem(QString::number(ps->getChinese(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 数学
                item = new QTableWidgetItem(QString::number(ps->getMath(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 英语
                item = new QTableWidgetItem(QString::number(ps->getEnglish(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 总分
                item = new QTableWidgetItem(QString::number(ps->sum(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 平均分
                item = new QTableWidgetItem(QString::number(ps->average(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);
            }
            break;
        }
        case MIDDLE: {
            middle_student* ms = dynamic_cast<middle_student*>(stu);
            if (ms && ui->tableWidget->columnCount() >= 13) {
                // 语文
                QTableWidgetItem *item = new QTableWidgetItem(QString::number(ms->getChinese(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 数学
                item = new QTableWidgetItem(QString::number(ms->getMath(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 英语
                item = new QTableWidgetItem(QString::number(ms->getEnglish(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 历史
                item = new QTableWidgetItem(QString::number(ms->getHistory(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 地理
                item = new QTableWidgetItem(QString::number(ms->getGeography(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 总分
                item = new QTableWidgetItem(QString::number(ms->sum(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 平均分
                item = new QTableWidgetItem(QString::number(ms->average(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);
            }
            break;
        }
        case COLLEGE: {
            college_student* cs = dynamic_cast<college_student*>(stu);
            if (cs && ui->tableWidget->columnCount() >= 12) {
                // 专业课
                QTableWidgetItem *item = new QTableWidgetItem(QString::number(cs->getMajor(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 高等数学
                item = new QTableWidgetItem(QString::number(cs->getAdvanceMath(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 英语
                item = new QTableWidgetItem(QString::number(cs->getEnglish(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 程序设计
                item = new QTableWidgetItem(QString::number(cs->getProgramming(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 总分
                item = new QTableWidgetItem(QString::number(cs->sum(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);

                // 平均分
                item = new QTableWidgetItem(QString::number(cs->average(), 'f', 1));
                item->setTextAlignment(Qt::AlignCenter);
                ui->tableWidget->setItem(row, col++, item);
            }
            break;
        }
        default:
            break;
        }
    }

    // 调整列宽
    for (int i = 0; i < ui->tableWidget->columnCount(); ++i) {
        ui->tableWidget->resizeColumnToContents(i);
    }
}

void main_page::on_btm_exit_clicked()
{
    emit back_to_login();
    this->hide();
}

void main_page::on_btm_show_clicked()
{
    setup_TableWidget(ALL);
    db_student& db=db_student::get_instance();
    QVector<student*>students=db.get_student_information();
    displayStudents(students);
}

void main_page::on_btm_add_clicked()
{
    emit add_student();
}

void main_page::on_btm_delet_clicked()
{
    // 获取当前选中的行
    int currentRow = ui->tableWidget->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "警告", "请先选择要删除的学生！");
        return;
    }

    // 获取学号（假设学号在第0列）
    QString id = ui->tableWidget->item(currentRow, 0)->text();

    // 确认删除
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认删除", "确定要删除学号为 " + id + " 的学生吗？",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        // 从数据库中删除
        db_student& db = db_student::get_instance();
        if (db.delet_student(id)) {
            QMessageBox::information(this, "成功", "学生信息删除成功！");
            // 刷新表格显示
            on_btm_show_clicked();
        } else {
            QMessageBox::critical(this, "错误", "删除失败，请重试！");
        }
    }
}

void main_page::on_btm_modify_clicked()
{
    int currentRow = ui->tableWidget->currentRow();
    if (currentRow < 0) {
        QMessageBox::warning(this, "警告", "请先选择要修改的学生！");
        return;
    }

    QString id = ui->tableWidget->item(currentRow, 0)->text();

    // 从数据库获取学生完整信息
    db_student& db = db_student::get_instance();
    student* stu = db.get_student_by_id(id);

    if (stu) {
        // 填充学生信息到修改页面
        m_modify_page->fill_student_info(stu->getId(), stu->getName(),
                                         stu->getGender() == MALE ? "男" : "女",
                                         stu->getAge(), stu->getClassNum());
        m_modify_page->setStudentType(stu->getType());

        this->hide();
        m_modify_page->show();
    } else {
        QMessageBox::critical(this, "错误", "获取学生信息失败！");
    }
}

void main_page::on_btm_search_clicked()
{
    QString keyword = ui->lineEdit_search->text().trimmed();

    if (keyword.isEmpty()) {
        QMessageBox::warning(this, "警告", "请输入学号或姓名进行查询！");
        return;
    }

    // 设置表格为显示所有信息的格式
    setup_TableWidget(ALL);

    // 从数据库查询学生信息
    db_student& db = db_student::get_instance();
    QVector<student*> students = db.search_students(keyword);

    if (students.isEmpty()) {
        QMessageBox::information(this, "提示", "未找到匹配的学生信息！");
        // 清空表格
        ui->tableWidget->setRowCount(0);
    } else {
        displayStudents(students);
        QMessageBox::information(this, "成功", QString("找到 %1 个匹配的学生").arg(students.size()));
    }

}

void main_page::initSortComboBoxes()
{
    // 初始化学生类型下拉框
    ui->cb_order_type->clear();
    ui->cb_order_type->addItem("小学生", PRIMARY);
    ui->cb_order_type->addItem("中学生", MIDDLE);
    ui->cb_order_type->addItem("大学生", COLLEGE);

    // 初始化排序方式下拉框
    ui->cb_order_way->clear();
    ui->cb_order_way->addItem("升序", "ASC");
    ui->cb_order_way->addItem("降序", "DESC");

    // 初始化排序字段下拉框（默认所有学生）
    updateSortFields(PRIMARY);
}

void main_page::updateSortFields(STUDENT_TYPE type)
{
    ui->cb_order_field->clear();

    // 公共排序字段
    ui->cb_order_field->addItem("总分");
    ui->cb_order_field->addItem("平均分");

    // 根据学生类型添加特定的排序字段
    switch(type) {
    case PRIMARY:
        ui->cb_order_field->addItem("语文");
        ui->cb_order_field->addItem("数学");
        ui->cb_order_field->addItem("英语");
        break;
    case MIDDLE:
        ui->cb_order_field->addItem("语文");
        ui->cb_order_field->addItem("数学");
        ui->cb_order_field->addItem("英语");
        ui->cb_order_field->addItem("地理");
        ui->cb_order_field->addItem("历史");
        break;
    case COLLEGE:
        ui->cb_order_field->addItem("专业课");
        ui->cb_order_field->addItem("英语");
        ui->cb_order_field->addItem("程序设计");
        ui->cb_order_field->addItem("高等数学");
        break;
    default:
        break;
    }
}

void main_page::on_cb_order_type_currentIndexChanged(int index)
{
    if (index >= 0) {
        STUDENT_TYPE type = static_cast<STUDENT_TYPE>(ui->cb_order_type->itemData(index).toInt());
        updateSortFields(type);
    }
}

void main_page::on_btm_order_clicked()
{
    // 获取排序条件
    int typeIndex = ui->cb_order_type->currentIndex();
    if (typeIndex < 0) {
        QMessageBox::warning(this, "警告", "请选择学生类型！");
        return;
    }

    STUDENT_TYPE type = static_cast<STUDENT_TYPE>(ui->cb_order_type->itemData(typeIndex).toInt());
    QString sortField = ui->cb_order_field->currentText();
    QString sortOrder = ui->cb_order_way->currentData().toString();

    if (sortField.isEmpty()) {
        QMessageBox::warning(this, "警告", "请选择排序字段！");
        return;
    }

    // 设置表格格式为对应学生类型的完整格式
    setup_TableWidget(type);

    // 从数据库获取排序后的学生信息
    db_student& db = db_student::get_instance();
    QVector<student*> students = db.get_sorted_students(type, sortField, sortOrder);

    if (students.isEmpty()) {
        QMessageBox::information(this, "提示", "没有找到学生信息！");
        ui->tableWidget->setRowCount(0);
    } else {
        displayStudents(students);
        QMessageBox::information(this, "成功",
                                 QString("已按%1的%2%3排序，共%4个学生")
                                     .arg(ui->cb_order_type->currentText())
                                     .arg(sortField)
                                     .arg(sortOrder == "ASC" ? "升序" : "降序")
                                     .arg(students.size()));
    }

}

void main_page::initStatisticsComboBoxes()
{
    // 初始化统计类型下拉框
    ui->cb_static_type->clear();
    ui->cb_static_type->addItem("全部学生", ALL);
    ui->cb_static_type->addItem("小学生", PRIMARY);
    ui->cb_static_type->addItem("中学生", MIDDLE);
    ui->cb_static_type->addItem("大学生", COLLEGE);

    // 初始化统计内容下拉框（默认全部学生）
    updateStatisticsContent(ALL);
}

void main_page::updateStatisticsContent(STUDENT_TYPE type)
{
    ui->cb_static_content->clear();

    switch(type) {
    case ALL:
        ui->cb_static_content->addItem("学生个数");
        break;
    case PRIMARY:
    case MIDDLE:
    case COLLEGE:
        ui->cb_static_content->addItem("学生个数");
        ui->cb_static_content->addItem("总科平均分");
        ui->cb_static_content->addItem("各科平均分");
        ui->cb_static_content->addItem("挂科率");
        break;
    }
}

void main_page::on_cb_static_type_currentIndexChanged(int index)
{
    if (index >= 0) {
        STUDENT_TYPE type = static_cast<STUDENT_TYPE>(ui->cb_static_type->itemData(index).toInt());
        updateStatisticsContent(type);
    }
}

void main_page::on_btm_statistics_clicked()
{
    // 获取统计条件
    int typeIndex = ui->cb_static_type->currentIndex();
    if (typeIndex < 0) {
        QMessageBox::warning(this, "警告", "请选择学生类型！");
        return;
    }

    STUDENT_TYPE type = static_cast<STUDENT_TYPE>(ui->cb_static_type->itemData(typeIndex).toInt());
    QString content = ui->cb_static_content->currentText();

    if (content.isEmpty()) {
        QMessageBox::warning(this, "警告", "请选择统计内容！");
        return;
    }

    // 执行统计
    db_student& db = db_student::get_instance();
    QString result;

    if (content == "学生个数") {
        int count = db.get_student_count(type);
        result = QString("%1共有 %2 名学生").arg(ui->cb_static_type->currentText()).arg(count);
    }
    else if (content == "总科平均分") {
        double average = db.get_total_average(type);
        result = QString("%1的总科平均分为: %2 分").arg(ui->cb_static_type->currentText()).arg(QString::number(average, 'f', 2));
    }
    else if (content == "各科平均分") {
        QMap<QString, double> averages = db.get_subject_averages(type);
        if (averages.isEmpty()) {
            result = QString("没有找到%1的成绩数据").arg(ui->cb_static_type->currentText());
        } else {
            result = QString("%1各科平均分:\n").arg(ui->cb_static_type->currentText());
            for (auto it = averages.begin(); it != averages.end(); ++it) {
                result += QString("%1: %2 分\n").arg(it.key()).arg(QString::number(it.value(), 'f', 2));
            }
        }
    }
    else if (content == "挂科率") {
        QMap<QString, double> failRates = db.get_fail_rates(type);
        if (failRates.isEmpty()) {
            result = QString("没有找到%1的成绩数据").arg(ui->cb_static_type->currentText());
        } else {
            result = QString("%1各科挂科率:\n").arg(ui->cb_static_type->currentText());
            for (auto it = failRates.begin(); it != failRates.end(); ++it) {
                result += QString("%1: %2%\n").arg(it.key()).arg(QString::number(it.value(), 'f', 2));
            }
        }
    }

    // 显示统计结果
    QMessageBox::information(this, "统计结果", result);

    qDebug() << "统计完成，类型:" << ui->cb_static_type->currentText() << "内容:" << content;
}

void main_page::on_btm_save_clicked()
{
    // 选择保存文件路径
    QString filename = QFileDialog::getSaveFileName(this, "保存学生数据", "students_data.json", "JSON文件 (*.json);;所有文件 (*)");

    if (filename.isEmpty()) {
        return; // 用户取消了选择
    }

    // 确保文件扩展名是.json
    QFileInfo fileInfo(filename);
    if (fileInfo.suffix().isEmpty()) {
        filename += ".json";
    }

    // 保存数据到文件
    db_student& db = db_student::get_instance();
    if (db.save_to_file(filename)) {
        QMessageBox::information(this, "成功", QString("学生数据已成功保存到文件:\n%1").arg(filename));
    } else {
        QMessageBox::critical(this, "错误", "保存失败，请检查文件路径和权限");
    }
}

void main_page::on_btm_read_clicked()
{
    // 确认是否覆盖现有数据
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "确认读取", "读取文件将覆盖当前所有学生数据，是否继续？",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply != QMessageBox::Yes) {
        return;
    }

    // 选择读取文件路径
    QString filename = QFileDialog::getOpenFileName(this, "读取学生数据", "", "JSON文件 (*.json);;所有文件 (*)");

    if (filename.isEmpty()) {
        return; // 用户取消了选择
    }

    // 检查文件是否存在
    if (!QFile::exists(filename)) {
        QMessageBox::critical(this, "错误", "文件不存在");
        return;
    }

    // 从文件读取数据
    db_student& db = db_student::get_instance();
    if (db.load_from_file(filename)) {
        QMessageBox::information(this, "成功", QString("学生数据已成功从文件读取:\n%1").arg(filename));
        // 刷新表格显示
        on_btm_show_clicked();
    } else {
        QMessageBox::critical(this, "错误", "读取失败，请检查文件格式是否正确");
    }
}

