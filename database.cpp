#include "database.h"
#include <QMessageBox>
#include <QSql>
#include <QSqlQuery>
#include <QDebug>
#include <QSqlError>
#include <QFile>
#include <QTextStream>
#include <QApplication>
#include "student.h"

bool db_student::init()
{

    if (!QSqlDatabase::drivers().contains("QSQLITE")) {
        QMessageBox::critical(nullptr, "错误", "未找到SQLite驱动！");
        return false;
    }

    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName("student.db");

    if(!m_db.open())
    {
        QMessageBox::critical(NULL,"错误","数据库连接失败");
        return false;
    }

    return true;
}

bool db_student::valid_user(QString& id,QString& password)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    QSqlQuery query(m_db);
    query.prepare("SELECT password FROM user WHERE id = ?");
    query.addBindValue(id);

    if (!query.exec()) {
        qDebug() << "查询失败:" << query.lastError().text();
        return false;
    }

    if (query.next()) {
        QString true_password = query.value(0).toString();;
        return (true_password == password);
    }
    return false;
}

bool db_student::add_user(QString& id,QString& password)
{

    QSqlQuery query(m_db);
    query.prepare("INSERT INTO user (id, password) VALUES (?, ?)");
    query.addBindValue(id);
    query.addBindValue(password);

    if (!query.exec()) {
        return false;
    }

    return true;
}

QVector<student*> db_student::get_student_information()
{

    QVector<student*> students;

    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return students;
    }

    // 查询所有学生基本信息
    QSqlQuery query(m_db);
    QString sql = "SELECT student_id, name, gender, age, class_name, student_type FROM students";

    if (!query.exec(sql)) {
        qDebug() << "查询学生信息失败:" << query.lastError().text();
        return students;
    }

    while (query.next()) {
        QString student_id = query.value(0).toString();
        QString name = query.value(1).toString();
        QString gender_str = query.value(2).toString();
        int age = query.value(3).toInt();
        QString class_num = query.value(4).toString();
        QString type_str = query.value(5).toString();

        // 转换性别
        GENDER gender;
        if(gender_str == "男")
        {
            gender=MALE;
        }else{
            gender=FEMALE;
        }


        // 转换学生类型
        STUDENT_TYPE type;
        if (type_str == "小学生") {
            type=PRIMARY;
        }
        else if (type_str == "中学生") {
            type=MIDDLE;
        }
        else if (type_str == "大学生"){
            type=COLLEGE;
        }
        else {
            type_str="未知";
            continue;
        }


        // 创建基础学生对象
        student* base_student = nullptr;
        QSqlQuery score_query(m_db);
        // 根据不同类型创建相应的学生对象
        switch (type) {
        case PRIMARY: {
            double english = 0, math = 0, chinese = 0;
            // 查询该学生的成绩
            score_query.prepare("SELECT english_score, math_score, chinese_score FROM primary_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                english = score_query.value(0).toDouble();
                math = score_query.value(1).toDouble();
                chinese = score_query.value(2).toDouble();
            }
            base_student = new primary_student(student_id, name, gender, age, class_num, english, math, chinese);
            break;
        }
        case MIDDLE: {
            double english = 0, math = 0, chinese = 0, geography = 0, history = 0;
            score_query.prepare("SELECT english_score, math_score, chinese_score, geography_score, history_score FROM middle_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                english = score_query.value(0).toDouble();
                math = score_query.value(1).toDouble();
                chinese = score_query.value(2).toDouble();
                geography = score_query.value(3).toDouble();
                history = score_query.value(4).toDouble();
            }
            base_student = new middle_student(student_id, name, gender, age, class_num, english, math, chinese, geography, history);
            break;
        }
        case COLLEGE: {
            double major = 0, english = 0, programming = 0, advance_math = 0;
            score_query.prepare("SELECT major, english_score, programming_score, advanced_math_score FROM college_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                major = score_query.value(0).toDouble();
                english = score_query.value(1).toDouble();
                programming = score_query.value(2).toDouble();
                advance_math = score_query.value(3).toDouble();
            }
            base_student = new college_student(student_id, name, gender, age, class_num, major, english, programming, advance_math);
            break;
        }
        default:
            continue;
        }

        if (base_student) {
            students.append(base_student);
        }
    }

    return students;
}

bool db_student::add_student(student& stu, STUDENT_TYPE type)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    // 开始事务
    m_db.transaction();

    try {
        // 插入学生基本信息
        QSqlQuery query(m_db);
        query.prepare("INSERT INTO students (student_id, name, gender, age, class_name, student_type) "
                      "VALUES (?, ?, ?, ?, ?, ?)");

        query.addBindValue(stu.getId());
        query.addBindValue(stu.getName());
        query.addBindValue(stu.getGender() == MALE ? "男" : "女");
        query.addBindValue(stu.getAge());
        query.addBindValue(stu.getClassNum());

        // 设置学生类型
        QString typeStr;
        switch(type) {
        case PRIMARY: typeStr = "小学生"; break;
        case MIDDLE: typeStr = "中学生"; break;
        case COLLEGE: typeStr = "大学生"; break;
        default: typeStr = "未知"; break;
        }
        query.addBindValue(typeStr);

        if (!query.exec()) {
            qDebug() << "插入学生基本信息失败:" << query.lastError().text();
            m_db.rollback();
            return false;
        }

        // 根据学生类型插入成绩信息
        switch(type) {
        case PRIMARY: {
            primary_student* ps = dynamic_cast<primary_student*>(&stu);
            if (ps) {
                query.prepare("INSERT INTO primary_student_scores (student_id, english_score, math_score, chinese_score) "
                              "VALUES (?, ?, ?, ?)");
                query.addBindValue(ps->getId());
                query.addBindValue(ps->getEnglish());
                query.addBindValue(ps->getMath());
                query.addBindValue(ps->getChinese());

                if (!query.exec()) {
                    qDebug() << "插入小学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            }
            break;
        }
        case MIDDLE: {
            middle_student* ms = dynamic_cast<middle_student*>(&stu);
            if (ms) {
                query.prepare("INSERT INTO middle_student_scores (student_id, english_score, math_score, chinese_score, geography_score, history_score) "
                              "VALUES (?, ?, ?, ?, ?, ?)");
                query.addBindValue(ms->getId());
                query.addBindValue(ms->getEnglish());
                query.addBindValue(ms->getMath());
                query.addBindValue(ms->getChinese());
                query.addBindValue(ms->getGeography());
                query.addBindValue(ms->getHistory());

                if (!query.exec()) {
                    qDebug() << "插入中学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            }
            break;
        }
        case COLLEGE: {
            college_student* cs = dynamic_cast<college_student*>(&stu);
            if (cs) {
                query.prepare("INSERT INTO college_student_scores (student_id, major, english_score, programming_score, advanced_math_score) "
                              "VALUES (?, ?, ?, ?, ?)");
                query.addBindValue(cs->getId());
                query.addBindValue(cs->getMajor());
                query.addBindValue(cs->getEnglish());
                query.addBindValue(cs->getProgramming());
                query.addBindValue(cs->getAdvanceMath());

                if (!query.exec()) {
                    qDebug() << "插入大学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            }
            break;
        }
        default:
            qDebug() << "未知的学生类型";
            m_db.rollback();
            return false;
        }

        // 提交事务
        if (!m_db.commit()) {
            qDebug() << "提交事务失败:" << m_db.lastError().text();
            m_db.rollback();
            return false;
        }

        qDebug() << "成功添加学生:" << stu.getName() << "ID:" << stu.getId();
        return true;

    } catch (...) {
        m_db.rollback();
        qDebug() << "添加学生时发生异常";
        return false;
    }
}

bool db_student::delet_student(QString& student_id)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    // 开始事务
    m_db.transaction();

    try {
        // 首先查询学生类型，以便知道要删除哪个成绩表
        QSqlQuery query(m_db);
        query.prepare("SELECT student_type FROM students WHERE student_id = ?");
        query.addBindValue(student_id);

        if (!query.exec()) {
            qDebug() << "查询学生类型失败:" << query.lastError().text();
            m_db.rollback();
            return false;
        }

        QString student_type;
        if (query.next()) {
            student_type = query.value(0).toString();
        } else {
            qDebug() << "未找到该学生:" << student_id;
            m_db.rollback();
            return false;
        }

        // 根据学生类型删除对应的成绩记录
        if (student_type == "小学生") {
            query.prepare("DELETE FROM primary_student_scores WHERE student_id = ?");
            query.addBindValue(student_id);
            if (!query.exec()) {
                qDebug() << "删除学生成绩失败:" << query.lastError().text();
                m_db.rollback();
                return false;
            }
        } else if (student_type == "中学生") {
            query.prepare("DELETE FROM middle_student_scores WHERE student_id = ?");
            query.addBindValue(student_id);
            if (!query.exec()) {
                qDebug() << "删除学生成绩失败:" << query.lastError().text();
                m_db.rollback();
                return false;
            }
        } else if (student_type == "大学生") {
            query.prepare("DELETE FROM college_student_scores WHERE student_id = ?");
            query.addBindValue(student_id);
            if (!query.exec()) {
                qDebug() << "删除学生成绩失败:" << query.lastError().text();
                m_db.rollback();
                return false;
            }
        }

        // 最后删除学生基本信息
        query.prepare("DELETE FROM students WHERE student_id = ?");
        query.addBindValue(student_id);
        if (!query.exec()) {
            qDebug() << "删除学生基本信息失败:" << query.lastError().text();
            m_db.rollback();
            return false;
        }

        // 提交事务
        if (!m_db.commit()) {
            qDebug() << "提交事务失败:" << m_db.lastError().text();
            m_db.rollback();
            return false;
        }

        qDebug() << "成功删除学生:" << student_id;
        return true;

    } catch (...) {
        m_db.rollback();
        qDebug() << "删除学生时发生异常";
        return false;
    }
}

student* db_student::get_student_by_id(QString& student_id)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return nullptr;
    }

    // 查询学生基本信息
    QSqlQuery query(m_db);
    query.prepare("SELECT student_id, name, gender, age, class_name, student_type FROM students WHERE student_id = ?");
    query.addBindValue(student_id);

    if (!query.exec()) {
        qDebug() << "查询学生信息失败:" << query.lastError().text();
        return nullptr;
    }

    if (!query.next()) {
        qDebug() << "未找到学生:" << student_id;
        return nullptr;
    }

    QString id = query.value(0).toString();
    QString name = query.value(1).toString();
    QString gender_str = query.value(2).toString();
    int age = query.value(3).toInt();
    QString class_num = query.value(4).toString();
    QString type_str = query.value(5).toString();

    // 转换性别
    GENDER gender = (gender_str == "男") ? MALE : FEMALE;

    // 转换学生类型
    STUDENT_TYPE type;
    if (type_str == "小学生") {
        type = PRIMARY;
    } else if (type_str == "中学生") {
        type = MIDDLE;
    } else if (type_str == "大学生") {
        type = COLLEGE;
    } else {
        qDebug() << "未知的学生类型:" << type_str;
        return nullptr;
    }

    student* base_student = nullptr;
    QSqlQuery score_query(m_db);

    // 根据不同类型创建相应的学生对象并设置成绩
    switch (type) {
    case PRIMARY: {
        double english = 0, math = 0, chinese = 0;
        score_query.prepare("SELECT english_score, math_score, chinese_score FROM primary_student_scores WHERE student_id = ?");
        score_query.addBindValue(student_id);

        if (score_query.exec() && score_query.next()) {
            english = score_query.value(0).toDouble();
            math = score_query.value(1).toDouble();
            chinese = score_query.value(2).toDouble();
        }
        base_student = new primary_student(id, name, gender, age, class_num, english, math, chinese);
        break;
    }
    case MIDDLE: {
        double english = 0, math = 0, chinese = 0, geography = 0, history = 0;
        score_query.prepare("SELECT english_score, math_score, chinese_score, geography_score, history_score FROM middle_student_scores WHERE student_id = ?");
        score_query.addBindValue(student_id);

        if (score_query.exec() && score_query.next()) {
            english = score_query.value(0).toDouble();
            math = score_query.value(1).toDouble();
            chinese = score_query.value(2).toDouble();
            geography = score_query.value(3).toDouble();
            history = score_query.value(4).toDouble();
        }
        base_student = new middle_student(id, name, gender, age, class_num, english, math, chinese, geography, history);
        break;
    }
    case COLLEGE: {
        double major = 0, english = 0, programming = 0, advance_math = 0;
        score_query.prepare("SELECT major, english_score, programming_score, advanced_math_score FROM college_student_scores WHERE student_id = ?");
        score_query.addBindValue(student_id);

        if (score_query.exec() && score_query.next()) {
            major = score_query.value(0).toDouble();
            english = score_query.value(1).toDouble();
            programming = score_query.value(2).toDouble();
            advance_math = score_query.value(3).toDouble();
        }
        base_student = new college_student(id, name, gender, age, class_num, major, english, programming, advance_math);
        break;
    }
    default:
        break;
    }

    return base_student;
}

bool db_student::modify_student(QString& original_id, student& stu, STUDENT_TYPE type)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    // 开始事务
    m_db.transaction();

    try {
        QSqlQuery query(m_db);

        // 如果学号被修改，检查新学号是否已存在（排除自己）
        if (original_id != stu.getId()) {
            query.prepare("SELECT COUNT(*) FROM students WHERE student_id = ? AND student_id != ?");
            query.addBindValue(stu.getId());
            query.addBindValue(original_id);
            if (query.exec() && query.next() && query.value(0).toInt() > 0) {
                qDebug() << "学号已存在:" << stu.getId();
                m_db.rollback();
                return false;
            }

            // 如果学号被修改，需要先删除原来的记录，再插入新的记录
            // 因为外键约束可能阻止直接更新学号

            // 1. 先删除成绩记录
            QString student_type;
            query.prepare("SELECT student_type FROM students WHERE student_id = ?");
            query.addBindValue(original_id);
            if (query.exec() && query.next()) {
                student_type = query.value(0).toString();
            } else {
                qDebug() << "未找到原学生记录:" << original_id;
                m_db.rollback();
                return false;
            }

            // 根据学生类型删除对应的成绩记录
            if (student_type == "小学生") {
                query.prepare("DELETE FROM primary_student_scores WHERE student_id = ?");
                query.addBindValue(original_id);
                if (!query.exec()) {
                    qDebug() << "删除小学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            } else if (student_type == "中学生") {
                query.prepare("DELETE FROM middle_student_scores WHERE student_id = ?");
                query.addBindValue(original_id);
                if (!query.exec()) {
                    qDebug() << "删除中学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            } else if (student_type == "大学生") {
                query.prepare("DELETE FROM college_student_scores WHERE student_id = ?");
                query.addBindValue(original_id);
                if (!query.exec()) {
                    qDebug() << "删除大学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            }

            // 2. 删除学生基本信息
            query.prepare("DELETE FROM students WHERE student_id = ?");
            query.addBindValue(original_id);
            if (!query.exec()) {
                qDebug() << "删除学生基本信息失败:" << query.lastError().text();
                m_db.rollback();
                return false;
            }

            // 3. 插入新的学生基本信息
            query.prepare("INSERT INTO students (student_id, name, gender, age, class_name, student_type) "
                          "VALUES (?, ?, ?, ?, ?, ?)");
            query.addBindValue(stu.getId());
            query.addBindValue(stu.getName());
            query.addBindValue(stu.getGender() == MALE ? "男" : "女");
            query.addBindValue(stu.getAge());
            query.addBindValue(stu.getClassNum());

            QString typeStr;
            switch(type) {
            case PRIMARY: typeStr = "小学生"; break;
            case MIDDLE: typeStr = "中学生"; break;
            case COLLEGE: typeStr = "大学生"; break;
            default: typeStr = "未知"; break;
            }
            query.addBindValue(typeStr);

            if (!query.exec()) {
                qDebug() << "插入学生基本信息失败:" << query.lastError().text();
                m_db.rollback();
                return false;
            }

        } else {
            // 学号没有修改，直接更新基本信息
            query.prepare("UPDATE students SET name = ?, gender = ?, age = ?, class_name = ?, student_type = ? WHERE student_id = ?");
            query.addBindValue(stu.getName());
            query.addBindValue(stu.getGender() == MALE ? "男" : "女");
            query.addBindValue(stu.getAge());
            query.addBindValue(stu.getClassNum());

            QString typeStr;
            switch(type) {
            case PRIMARY: typeStr = "小学生"; break;
            case MIDDLE: typeStr = "中学生"; break;
            case COLLEGE: typeStr = "大学生"; break;
            default: typeStr = "未知"; break;
            }
            query.addBindValue(typeStr);
            query.addBindValue(original_id);

            if (!query.exec()) {
                qDebug() << "更新学生基本信息失败:" << query.lastError().text();
                m_db.rollback();
                return false;
            }
        }

        // 根据学生类型插入/更新成绩信息
        switch(type) {
        case PRIMARY: {
            primary_student* ps = dynamic_cast<primary_student*>(&stu);
            if (ps) {
                // 先删除原有成绩记录（如果学号没变，这里会删除再插入；如果学号变了，前面已经删除了）
                if (original_id == stu.getId()) {
                    query.prepare("DELETE FROM primary_student_scores WHERE student_id = ?");
                    query.addBindValue(original_id);
                    if (!query.exec()) {
                        qDebug() << "删除小学生成绩失败:" << query.lastError().text();
                        m_db.rollback();
                        return false;
                    }
                }

                query.prepare("INSERT INTO primary_student_scores (student_id, english_score, math_score, chinese_score) VALUES (?, ?, ?, ?)");
                query.addBindValue(ps->getId());
                query.addBindValue(ps->getEnglish());
                query.addBindValue(ps->getMath());
                query.addBindValue(ps->getChinese());

                if (!query.exec()) {
                    qDebug() << "插入小学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            }
            break;
        }
        case MIDDLE: {
            middle_student* ms = dynamic_cast<middle_student*>(&stu);
            if (ms) {
                if (original_id == stu.getId()) {
                    query.prepare("DELETE FROM middle_student_scores WHERE student_id = ?");
                    query.addBindValue(original_id);
                    if (!query.exec()) {
                        qDebug() << "删除中学生成绩失败:" << query.lastError().text();
                        m_db.rollback();
                        return false;
                    }
                }

                query.prepare("INSERT INTO middle_student_scores (student_id, english_score, math_score, chinese_score, geography_score, history_score) VALUES (?, ?, ?, ?, ?, ?)");
                query.addBindValue(ms->getId());
                query.addBindValue(ms->getEnglish());
                query.addBindValue(ms->getMath());
                query.addBindValue(ms->getChinese());
                query.addBindValue(ms->getGeography());
                query.addBindValue(ms->getHistory());

                if (!query.exec()) {
                    qDebug() << "插入中学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            }
            break;
        }
        case COLLEGE: {
            college_student* cs = dynamic_cast<college_student*>(&stu);
            if (cs) {
                if (original_id == stu.getId()) {
                    query.prepare("DELETE FROM college_student_scores WHERE student_id = ?");
                    query.addBindValue(original_id);
                    if (!query.exec()) {
                        qDebug() << "删除大学生成绩失败:" << query.lastError().text();
                        m_db.rollback();
                        return false;
                    }
                }

                query.prepare("INSERT INTO college_student_scores (student_id, major, english_score, programming_score, advanced_math_score) VALUES (?, ?, ?, ?, ?)");
                query.addBindValue(cs->getId());
                query.addBindValue(cs->getMajor());
                query.addBindValue(cs->getEnglish());
                query.addBindValue(cs->getProgramming());
                query.addBindValue(cs->getAdvanceMath());

                if (!query.exec()) {
                    qDebug() << "插入大学生成绩失败:" << query.lastError().text();
                    m_db.rollback();
                    return false;
                }
            }
            break;
        }
        default:
            qDebug() << "未知的学生类型";
            m_db.rollback();
            return false;
        }

        // 提交事务
        if (!m_db.commit()) {
            qDebug() << "提交事务失败:" << m_db.lastError().text();
            m_db.rollback();
            return false;
        }

        qDebug() << "成功修改学生信息:" << stu.getName() << "ID:" << stu.getId() << "(原ID:" << original_id << ")";
        return true;

    } catch (...) {
        m_db.rollback();
        qDebug() << "修改学生时发生异常";
        return false;
    }
}

QVector<student*> db_student::search_students(const QString& keyword)
{
    QVector<student*> students;

    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return students;
    }

    // 查询学生基本信息（通过学号或姓名模糊查询）
    QSqlQuery query(m_db);
    query.prepare("SELECT student_id, name, gender, age, class_name, student_type FROM students "
                  "WHERE student_id LIKE ? OR name LIKE ?");
    query.addBindValue("%" + keyword + "%");
    query.addBindValue("%" + keyword + "%");

    if (!query.exec()) {
        qDebug() << "查询学生信息失败:" << query.lastError().text();
        return students;
    }

    while (query.next()) {
        QString student_id = query.value(0).toString();
        QString name = query.value(1).toString();
        QString gender_str = query.value(2).toString();
        int age = query.value(3).toInt();
        QString class_num = query.value(4).toString();
        QString type_str = query.value(5).toString();

        // 转换性别
        GENDER gender;
        if(gender_str == "男") {
            gender = MALE;
        } else {
            gender = FEMALE;
        }

        // 转换学生类型
        STUDENT_TYPE type;
        if (type_str == "小学生") {
            type = PRIMARY;
        } else if (type_str == "中学生") {
            type = MIDDLE;
        } else if (type_str == "大学生") {
            type = COLLEGE;
        } else {
            continue;
        }

        // 创建基础学生对象
        student* base_student = nullptr;
        QSqlQuery score_query(m_db);

        // 根据不同类型创建相应的学生对象
        switch (type) {
        case PRIMARY: {
            double english = 0, math = 0, chinese = 0;
            score_query.prepare("SELECT english_score, math_score, chinese_score FROM primary_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                english = score_query.value(0).toDouble();
                math = score_query.value(1).toDouble();
                chinese = score_query.value(2).toDouble();
            }
            base_student = new primary_student(student_id, name, gender, age, class_num, english, math, chinese);
            break;
        }
        case MIDDLE: {
            double english = 0, math = 0, chinese = 0, geography = 0, history = 0;
            score_query.prepare("SELECT english_score, math_score, chinese_score, geography_score, history_score FROM middle_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                english = score_query.value(0).toDouble();
                math = score_query.value(1).toDouble();
                chinese = score_query.value(2).toDouble();
                geography = score_query.value(3).toDouble();
                history = score_query.value(4).toDouble();
            }
            base_student = new middle_student(student_id, name, gender, age, class_num, english, math, chinese, geography, history);
            break;
        }
        case COLLEGE: {
            double major = 0, english = 0, programming = 0, advance_math = 0;
            score_query.prepare("SELECT major, english_score, programming_score, advanced_math_score FROM college_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                major = score_query.value(0).toDouble();
                english = score_query.value(1).toDouble();
                programming = score_query.value(2).toDouble();
                advance_math = score_query.value(3).toDouble();
            }
            base_student = new college_student(student_id, name, gender, age, class_num, major, english, programming, advance_math);
            break;
        }
        default:
            continue;
        }

        if (base_student) {
            students.append(base_student);
        }
    }

    qDebug() << "查询到" << students.size() << "个学生";
    return students;
}

QVector<student*> db_student::get_sorted_students(STUDENT_TYPE type, const QString& sortField, const QString& sortOrder)
{
    QVector<student*> students;

    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return students;
    }

    // 构建SQL查询 - 只查询特定类型的学生
    QString typeStr;
    switch(type) {
    case PRIMARY: typeStr = "小学生"; break;
    case MIDDLE: typeStr = "中学生"; break;
    case COLLEGE: typeStr = "大学生"; break;
    default: typeStr = "小学生"; break; // 默认小学生
    }

    QString sql = QString("SELECT s.student_id, s.name, s.gender, s.age, s.class_name, s.student_type FROM students s WHERE s.student_type = '%1'").arg(typeStr);

    // 根据排序字段和排序方式添加排序条件
    QString orderByClause;

    // 单科成绩排序
    QString scoreTable, scoreField;
    if (sortField == "语文") {
        if (type == PRIMARY) scoreTable = "primary_student_scores", scoreField = "chinese_score";
        if (type == MIDDLE) scoreTable = "middle_student_scores", scoreField = "chinese_score";
    } else if (sortField == "数学") {
        if (type == PRIMARY) scoreTable = "primary_student_scores", scoreField = "math_score";
        if (type == MIDDLE) scoreTable = "middle_student_scores", scoreField = "math_score";
        if (type == COLLEGE) scoreTable = "college_student_scores", scoreField = "advanced_math_score";
    } else if (sortField == "英语") {
        if (type == PRIMARY) scoreTable = "primary_student_scores", scoreField = "english_score";
        if (type == MIDDLE) scoreTable = "middle_student_scores", scoreField = "english_score";
        if (type == COLLEGE) scoreTable = "college_student_scores", scoreField = "english_score";
    } else if (sortField == "专业课" && type == COLLEGE) {
        scoreTable = "college_student_scores", scoreField = "major";
    } else if (sortField == "程序设计" && type == COLLEGE) {
        scoreTable = "college_student_scores", scoreField = "programming_score";
    } else if (sortField == "地理" && type == MIDDLE) {
        scoreTable = "middle_student_scores", scoreField = "geography_score";
    } else if (sortField == "历史" && type == MIDDLE) {
        scoreTable = "middle_student_scores", scoreField = "history_score";
    } else if (sortField == "高等数学" && type == COLLEGE) {
        scoreTable = "college_student_scores", scoreField = "advanced_math_score";
    }

    if (!scoreTable.isEmpty() && !scoreField.isEmpty()) {
        sql += QString(" LEFT JOIN %1 sc ON s.student_id = sc.student_id ORDER BY sc.%2 %3")
        .arg(scoreTable).arg(scoreField).arg(sortOrder);
    } else {
        // 默认按学号排序
        sql += " ORDER BY s.student_id " + sortOrder;
    }

    QSqlQuery query(m_db);
    if (!query.exec(sql)) {
        qDebug() << "查询排序学生信息失败:" << query.lastError().text();
        return students;
    }

    // 获取学生基本信息
    while (query.next()) {
        QString student_id = query.value(0).toString();
        QString name = query.value(1).toString();
        QString gender_str = query.value(2).toString();
        int age = query.value(3).toInt();
        QString class_num = query.value(4).toString();
        QString type_str = query.value(5).toString();

        // 转换性别
        GENDER gender = (gender_str == "男") ? MALE : FEMALE;

        // 创建学生对象
        student* base_student = nullptr;
        QSqlQuery score_query(m_db);

        switch (type) {
        case PRIMARY: {
            double english = 0, math = 0, chinese = 0;
            score_query.prepare("SELECT english_score, math_score, chinese_score FROM primary_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                english = score_query.value(0).toDouble();
                math = score_query.value(1).toDouble();
                chinese = score_query.value(2).toDouble();
            }
            base_student = new primary_student(student_id, name, gender, age, class_num, english, math, chinese);
            break;
        }
        case MIDDLE: {
            double english = 0, math = 0, chinese = 0, geography = 0, history = 0;
            score_query.prepare("SELECT english_score, math_score, chinese_score, geography_score, history_score FROM middle_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                english = score_query.value(0).toDouble();
                math = score_query.value(1).toDouble();
                chinese = score_query.value(2).toDouble();
                geography = score_query.value(3).toDouble();
                history = score_query.value(4).toDouble();
            }
            base_student = new middle_student(student_id, name, gender, age, class_num, english, math, chinese, geography, history);
            break;
        }
        case COLLEGE: {
            double major = 0, english = 0, programming = 0, advance_math = 0;
            score_query.prepare("SELECT major, english_score, programming_score, advanced_math_score FROM college_student_scores WHERE student_id = ?");
            score_query.addBindValue(student_id);

            if (score_query.exec() && score_query.next()) {
                major = score_query.value(0).toDouble();
                english = score_query.value(1).toDouble();
                programming = score_query.value(2).toDouble();
                advance_math = score_query.value(3).toDouble();
            }
            base_student = new college_student(student_id, name, gender, age, class_num, major, english, programming, advance_math);
            break;
        }
        default:
            continue;
        }

        if (base_student) {
            students.append(base_student);
        }
    }

    // 如果是按总分或平均分排序，需要在代码中进行排序
    if (sortField == "总分" || sortField == "平均分") {
        std::sort(students.begin(), students.end(), [&](student* a, student* b) {
            double valueA, valueB;
            if (sortField == "总分") {
                valueA = a->sum();
                valueB = b->sum();
            } else { // 平均分
                valueA = a->average();
                valueB = b->average();
            }

            if (sortOrder == "ASC") {
                return valueA < valueB;
            } else {
                return valueA > valueB;
            }
        });
    }

    qDebug() << "排序完成，类型:" << typeStr << "共" << students.size() << "个学生，排序字段:" << sortField << "排序方式:" << sortOrder;
    return students;
}

int db_student::get_student_count(STUDENT_TYPE type)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return 0;
    }

    QSqlQuery query(m_db);
    QString sql;

    if (type == ALL) {
        sql = "SELECT COUNT(*) FROM students";
    } else {
        QString typeStr;
        switch(type) {
        case PRIMARY: typeStr = "小学生"; break;
        case MIDDLE: typeStr = "中学生"; break;
        case COLLEGE: typeStr = "大学生"; break;
        default: typeStr = ""; break;
        }
        sql = QString("SELECT COUNT(*) FROM students WHERE student_type = '%1'").arg(typeStr);
    }

    if (!query.exec(sql)) {
        qDebug() << "统计学生个数失败:" << query.lastError().text();
        return 0;
    }

    if (query.next()) {
        int count = query.value(0).toInt();
        qDebug() << "学生个数统计完成，类型:" << type << "数量:" << count;
        return count;
    }

    return 0;
}

double db_student::get_total_average(STUDENT_TYPE type)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return 0.0;
    }

    QSqlQuery query(m_db);
    QString sql;

    switch(type) {
    case PRIMARY:
        sql = "SELECT AVG((english_score + math_score + chinese_score) / 3.0) FROM primary_student_scores ps "
              "JOIN students s ON ps.student_id = s.student_id WHERE s.student_type = '小学生'";
        break;
    case MIDDLE:
        sql = "SELECT AVG((english_score + math_score + chinese_score + geography_score + history_score) / 5.0) FROM middle_student_scores ms "
              "JOIN students s ON ms.student_id = s.student_id WHERE s.student_type = '中学生'";
        break;
    case COLLEGE:
        sql = "SELECT AVG((major + english_score + programming_score + advanced_math_score) / 4.0) FROM college_student_scores cs "
              "JOIN students s ON cs.student_id = s.student_id WHERE s.student_type = '大学生'";
        break;
    default:
        return 0.0;
    }

    if (!query.exec(sql)) {
        qDebug() << "统计总科平均分失败:" << query.lastError().text();
        return 0.0;
    }

    if (query.next()) {
        double average = query.value(0).toDouble();
        qDebug() << "总科平均分统计完成，类型:" << type << "平均分:" << average;
        return average;
    }

    return 0.0;
}

QMap<QString, double> db_student::get_subject_averages(STUDENT_TYPE type)
{
    QMap<QString, double> averages;

    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return averages;
    }

    QSqlQuery query(m_db);

    switch(type) {
    case PRIMARY: {
        query.exec("SELECT AVG(chinese_score), AVG(math_score), AVG(english_score) FROM primary_student_scores ps "
                   "JOIN students s ON ps.student_id = s.student_id WHERE s.student_type = '小学生'");
        if (query.next()) {
            averages["语文"] = query.value(0).toDouble();
            averages["数学"] = query.value(1).toDouble();
            averages["英语"] = query.value(2).toDouble();
        }
        break;
    }
    case MIDDLE: {
        query.exec("SELECT AVG(chinese_score), AVG(math_score), AVG(english_score), AVG(history_score), AVG(geography_score) FROM middle_student_scores ms "
                   "JOIN students s ON ms.student_id = s.student_id WHERE s.student_type = '中学生'");
        if (query.next()) {
            averages["语文"] = query.value(0).toDouble();
            averages["数学"] = query.value(1).toDouble();
            averages["英语"] = query.value(2).toDouble();
            averages["历史"] = query.value(3).toDouble();
            averages["地理"] = query.value(4).toDouble();
        }
        break;
    }
    case COLLEGE: {
        query.exec("SELECT AVG(major), AVG(advanced_math_score), AVG(english_score), AVG(programming_score) FROM college_student_scores cs "
                   "JOIN students s ON cs.student_id = s.student_id WHERE s.student_type = '大学生'");
        if (query.next()) {
            averages["专业课"] = query.value(0).toDouble();
            averages["高等数学"] = query.value(1).toDouble();
            averages["英语"] = query.value(2).toDouble();
            averages["程序设计"] = query.value(3).toDouble();
        }
        break;
    }
    default:
        break;
    }

    qDebug() << "各科平均分统计完成，类型:" << type << "科目数量:" << averages.size();
    return averages;
}

QMap<QString, double> db_student::get_fail_rates(STUDENT_TYPE type)
{
    QMap<QString, double> failRates;

    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return failRates;
    }

    QSqlQuery query(m_db);
    int totalStudents = get_student_count(type);

    if (totalStudents == 0) {
        return failRates;
    }

    switch(type) {
    case PRIMARY: {
        // 语文挂科率
        query.exec("SELECT COUNT(*) FROM primary_student_scores ps "
                   "JOIN students s ON ps.student_id = s.student_id WHERE s.student_type = '小学生' AND ps.chinese_score < 60");
        if (query.next()) {
            failRates["语文"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 数学挂科率
        query.exec("SELECT COUNT(*) FROM primary_student_scores ps "
                   "JOIN students s ON ps.student_id = s.student_id WHERE s.student_type = '小学生' AND ps.math_score < 60");
        if (query.next()) {
            failRates["数学"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 英语挂科率
        query.exec("SELECT COUNT(*) FROM primary_student_scores ps "
                   "JOIN students s ON ps.student_id = s.student_id WHERE s.student_type = '小学生' AND ps.english_score < 60");
        if (query.next()) {
            failRates["英语"] = (query.value(0).toDouble() / totalStudents) * 100;
        }
        break;
    }
    case MIDDLE: {
        // 语文挂科率
        query.exec("SELECT COUNT(*) FROM middle_student_scores ms "
                   "JOIN students s ON ms.student_id = s.student_id WHERE s.student_type = '中学生' AND ms.chinese_score < 60");
        if (query.next()) {
            failRates["语文"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 数学挂科率
        query.exec("SELECT COUNT(*) FROM middle_student_scores ms "
                   "JOIN students s ON ms.student_id = s.student_id WHERE s.student_type = '中学生' AND ms.math_score < 60");
        if (query.next()) {
            failRates["数学"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 英语挂科率
        query.exec("SELECT COUNT(*) FROM middle_student_scores ms "
                   "JOIN students s ON ms.student_id = s.student_id WHERE s.student_type = '中学生' AND ms.english_score < 60");
        if (query.next()) {
            failRates["英语"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 历史挂科率
        query.exec("SELECT COUNT(*) FROM middle_student_scores ms "
                   "JOIN students s ON ms.student_id = s.student_id WHERE s.student_type = '中学生' AND ms.history_score < 60");
        if (query.next()) {
            failRates["历史"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 地理挂科率
        query.exec("SELECT COUNT(*) FROM middle_student_scores ms "
                   "JOIN students s ON ms.student_id = s.student_id WHERE s.student_type = '中学生' AND ms.geography_score < 60");
        if (query.next()) {
            failRates["地理"] = (query.value(0).toDouble() / totalStudents) * 100;
        }
        break;
    }
    case COLLEGE: {
        // 专业课挂科率
        query.exec("SELECT COUNT(*) FROM college_student_scores cs "
                   "JOIN students s ON cs.student_id = s.student_id WHERE s.student_type = '大学生' AND cs.major < 60");
        if (query.next()) {
            failRates["专业课"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 高等数学挂科率
        query.exec("SELECT COUNT(*) FROM college_student_scores cs "
                   "JOIN students s ON cs.student_id = s.student_id WHERE s.student_type = '大学生' AND cs.advanced_math_score < 60");
        if (query.next()) {
            failRates["高等数学"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 英语挂科率
        query.exec("SELECT COUNT(*) FROM college_student_scores cs "
                   "JOIN students s ON cs.student_id = s.student_id WHERE s.student_type = '大学生' AND cs.english_score < 60");
        if (query.next()) {
            failRates["英语"] = (query.value(0).toDouble() / totalStudents) * 100;
        }

        // 程序设计挂科率
        query.exec("SELECT COUNT(*) FROM college_student_scores cs "
                   "JOIN students s ON cs.student_id = s.student_id WHERE s.student_type = '大学生' AND cs.programming_score < 60");
        if (query.next()) {
            failRates["程序设计"] = (query.value(0).toDouble() / totalStudents) * 100;
        }
        break;
    }
    default:
        break;
    }

    qDebug() << "挂科率统计完成，类型:" << type << "科目数量:" << failRates.size();
    return failRates;
}

bool db_student::save_to_file(const QString& filename)
{
    if (!m_db.isOpen()) {
        qDebug() << "数据库未打开";
        return false;
    }

    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qDebug() << "无法打开文件进行写入:" << filename;
        return false;
    }

    // 获取所有学生信息
    QVector<student*> students = get_student_information();

    // 使用JSON格式保存数据
    QJsonArray studentsArray;

    for (student* stu : students) {
        QJsonObject studentObj;
        studentObj["id"] = stu->getId();
        studentObj["name"] = stu->getName();
        studentObj["gender"] = (stu->getGender() == MALE) ? "男" : "女";
        studentObj["age"] = stu->getAge();
        studentObj["class_name"] = stu->getClassNum();

        QString typeStr;
        switch(stu->getType()) {
        case PRIMARY: typeStr = "小学生"; break;
        case MIDDLE: typeStr = "中学生"; break;
        case COLLEGE: typeStr = "大学生"; break;
        default: typeStr = "未知"; break;
        }
        studentObj["type"] = typeStr;

        // 根据学生类型保存成绩信息
        switch(stu->getType()) {
        case PRIMARY: {
            primary_student* ps = dynamic_cast<primary_student*>(stu);
            if (ps) {
                studentObj["chinese"] = ps->getChinese();
                studentObj["math"] = ps->getMath();
                studentObj["english"] = ps->getEnglish();
            }
            break;
        }
        case MIDDLE: {
            middle_student* ms = dynamic_cast<middle_student*>(stu);
            if (ms) {
                studentObj["chinese"] = ms->getChinese();
                studentObj["math"] = ms->getMath();
                studentObj["english"] = ms->getEnglish();
                studentObj["geography"] = ms->getGeography();
                studentObj["history"] = ms->getHistory();
            }
            break;
        }
        case COLLEGE: {
            college_student* cs = dynamic_cast<college_student*>(stu);
            if (cs) {
                studentObj["major"] = cs->getMajor();
                studentObj["english"] = cs->getEnglish();
                studentObj["programming"] = cs->getProgramming();
                studentObj["advance_math"] = cs->getAdvanceMath();
            }
            break;
        }
        default:
            break;
        }

        studentsArray.append(studentObj);
    }

    QJsonDocument doc(studentsArray);

    // 在 Qt6 中直接写入 UTF-8 编码的 JSON 数据
    QByteArray jsonData = doc.toJson(QJsonDocument::Indented);
    if (file.write(jsonData) == -1) {
        qDebug() << "写入文件失败:" << file.errorString();
        file.close();

        return false;
    }

    file.close();


    qDebug() << "数据保存成功，文件:" << filename << "学生数量:" << studentsArray.size();
    return true;
}

bool db_student::load_from_file(const QString& filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(nullptr, "错误", QString("无法打开文件: %1").arg(filename));
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (doc.isNull()) {
        QMessageBox::critical(nullptr, "错误",
                              QString("JSON解析错误: %1\n位置: %2")
                                  .arg(parseError.errorString())
                                  .arg(parseError.offset));
        return false;
    }

    if (!doc.isArray()) {
        QMessageBox::critical(nullptr, "错误", "文件格式错误：期望JSON数组");
        return false;
    }

    QJsonArray studentsArray = doc.array();
    if (studentsArray.isEmpty()) {
        QMessageBox::information(nullptr, "提示", "文件中没有学生数据");
        return true;
    }

    // 第一步：清空所有相关表（不在事务中）
    QStringList tables = {
        "primary_student_scores",
        "middle_student_scores",
        "college_student_scores",
        "students"
    };

    for (const QString& table : tables) {
        QSqlQuery query(m_db);
        QString sql = QString("DELETE FROM %1").arg(table);
        if (!query.exec(sql)) {
            qDebug() << "清空表" << table << "失败:" << query.lastError().text();
            QMessageBox::critical(nullptr, "错误", QString("清空表 %1 失败").arg(table));
            return false;
        }
        qDebug() << "成功清空表:" << table;
    }

    int successCount = 0;
    int failCount = 0;

    // 第二步：逐条导入数据，使用原有的 add_student 函数
    for (int i = 0; i < studentsArray.size(); ++i) {
        QJsonObject studentObj = studentsArray[i].toObject();

        if (studentObj.isEmpty()) {
            failCount++;
            continue;
        }

        QString id = studentObj["id"].toString();
        if (id.isEmpty()) {
            failCount++;
            continue;
        }

        // 解析类型
        STUDENT_TYPE type;
        QString typeStr = studentObj["type"].toString();
        if (typeStr == "小学生") {
            type = PRIMARY;
        } else if (typeStr == "中学生") {
            type = MIDDLE;
        } else if (typeStr == "大学生") {
            type = COLLEGE;
        } else {
            failCount++;
            continue;
        }

        // 解析性别
        GENDER gender;
        QString genderStr = studentObj["gender"].toString();
        if (genderStr == "男") {
            gender = MALE;
        } else if (genderStr == "女") {
            gender = FEMALE;
        } else {
            failCount++;
            continue;
        }

        QString class_num = studentObj["class_name"].toString();
        QString name = studentObj["name"].toString();
        int age = studentObj["age"].toInt();

        if (name.isEmpty() || class_num.isEmpty() || age <= 0) {
            failCount++;
            continue;
        }

        // 根据类型创建学生对象并使用原有的 add_student 函数添加
        bool addSuccess = false;
        try {
            switch (type) {
            case PRIMARY: {
                if (studentObj.contains("english") && studentObj.contains("math") && studentObj.contains("chinese")) {
                    primary_student stu(id, name, gender, age, class_num,
                                        studentObj["english"].toDouble(),
                                        studentObj["math"].toDouble(),
                                        studentObj["chinese"].toDouble());
                    addSuccess = add_student(stu, type);
                }
                break;
            }
            case MIDDLE: {
                if (studentObj.contains("english") && studentObj.contains("math") &&
                    studentObj.contains("chinese") && studentObj.contains("geography") &&
                    studentObj.contains("history")) {
                    middle_student stu(id, name, gender, age, class_num,
                                       studentObj["english"].toDouble(),
                                       studentObj["math"].toDouble(),
                                       studentObj["chinese"].toDouble(),
                                       studentObj["geography"].toDouble(),
                                       studentObj["history"].toDouble());
                    addSuccess = add_student(stu, type);
                }
                break;
            }
            case COLLEGE: {
                if (studentObj.contains("major") && studentObj.contains("english") &&
                    studentObj.contains("programming") && studentObj.contains("advance_math")) {
                    college_student stu(id, name, gender, age, class_num,
                                        studentObj["major"].toDouble(),
                                        studentObj["english"].toDouble(),
                                        studentObj["programming"].toDouble(),
                                        studentObj["advance_math"].toDouble());
                    addSuccess = add_student(stu, type);
                }
                break;
            }
            }

            if (addSuccess) {
                successCount++;
                qDebug() << "成功导入学生:" << id << name;
            } else {
                failCount++;
                qDebug() << "添加学生失败:" << id;
            }

        } catch (const std::exception& e) {
            failCount++;
            qDebug() << "异常处理学生数据:" << e.what();
        }
    }

    // 显示导入结果
    QString message;
    if (successCount > 0) {
        message = QString("导入成功!\n成功导入 %1 条学生记录").arg(successCount);
        if (failCount > 0) {
            message += QString("\n失败 %1 条记录（数据格式错误）").arg(failCount);
        }
        QMessageBox::information(nullptr, "导入成功", message);
        return true;
    } else {
        message = QString("导入失败!\n所有记录都导入失败（数据格式错误）");
        QMessageBox::critical(nullptr, "导入失败", message);
        return false;
    }
}
