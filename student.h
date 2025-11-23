#ifndef STUDENT_H
#define STUDENT_H
#include <QString>

enum STUDENT_TYPE{
    PRIMARY,
    MIDDLE,
    COLLEGE,
    ALL
};
enum GENDER{
    MALE,
    FEMALE
};

class student
{
public:
    student() : id(""), name(""), gender(MALE), age(0), class_num(""), type(PRIMARY) {}  // 添加默认构造函数实现

    student(QString id,
            QString name,
            GENDER gender,
            int age,
            QString class_num,
            STUDENT_TYPE type):
        id(id),name(name),gender(gender),age(age),class_num(class_num),type(type){};

    student(student& stu){
        id=stu.id;
        name=stu.name;
        gender=stu.gender;
        age=stu.age;
        class_num=stu.class_num;
        type=stu.type;
    };

    // 重载赋值运算符
    student& operator=(const student& other) {
        if (this != &other) {
            id = other.id;
            name = other.name;
            gender = other.gender;
            age = other.age;
            class_num = other.class_num;
            type = other.type;
        }
        return *this;
    }

    virtual double sum() = 0;
    virtual double average() = 0;

    // 添加获取基本信息的函数
    QString getId() const { return id; }
    QString getName() const { return name; }
    GENDER getGender() const { return gender; }
    int getAge() const { return age; }
    QString getClassNum() const { return class_num; }
    STUDENT_TYPE getType() const { return type; }

private:
    QString id;
    QString name;
    GENDER gender;
    int age;
    QString class_num;
    STUDENT_TYPE type;
};

class primary_student:public student
{
public:
    primary_student() : student(), english(0), math(0), chinese(0) {}  // 添加默认构造函数实现

    primary_student(QString id,  // 添加id参数
                    QString name,
                    GENDER gender,
                    int age,
                    QString class_num,
                    double english,
                    double math,
                    double chinese
                    ):
        student(id,name,gender,age,class_num,PRIMARY),  // 传递id参数
        english(english),math(math),chinese(chinese){};

    primary_student(student& stu, double english, double math, double chinese):
        student(stu),
        english(english),math(math),chinese(chinese){};

    // 重载赋值运算符
    primary_student& operator=(const primary_student& other) {
        if (this != &other) {
            // 调用基类的赋值运算符
            student::operator=(other);
            english = other.english;
            math = other.math;
            chinese = other.chinese;
        }
        return *this;
    }

    double sum() override {
        return english + math + chinese;
    }

    double average() override {
        return sum() / 3.0;
    }

    // 添加获取各科成绩的函数
    double getEnglish() const { return english; }
    double getMath() const { return math; }
    double getChinese() const { return chinese; }

private:
    double english;
    double math;
    double chinese;
};

class middle_student:public student
{
public:
    middle_student() : student(), english(0), math(0), chinese(0), geography(0), history(0) {}  // 添加默认构造函数实现

    middle_student(QString id,  // 添加id参数
                   QString name,
                   GENDER gender,
                   int age,
                   QString class_num,
                   double english,
                   double math,
                   double chinese,
                   double geography,
                   double history
                   ):
        student(id,name,gender,age,class_num,MIDDLE),  // 传递id参数
        english(english),math(math),chinese(chinese),geography(geography),history(history){};

    middle_student(student& stu,
                   double english,
                   double math,
                   double chinese,
                   double geography,
                   double history
                   ):
        student(stu),
        english(english),math(math),chinese(chinese),geography(geography),history(history){};

    // 重载赋值运算符
    middle_student& operator=(const middle_student& other) {
        if (this != &other) {
            // 调用基类的赋值运算符
            student::operator=(other);
            english = other.english;
            math = other.math;
            chinese = other.chinese;
            geography = other.geography;
            history = other.history;
        }
        return *this;
    }

    double sum() override {
        return english + math + chinese + geography + history;
    }

    double average() override {
        return sum() / 5.0;
    }

    // 添加获取各科成绩的函数
    double getEnglish() const { return english; }
    double getMath() const { return math; }
    double getChinese() const { return chinese; }
    double getGeography() const { return geography; }
    double getHistory() const { return history; }

private:
    double english;
    double math;
    double chinese;
    double geography;
    double history;
};

class college_student:public student
{
public:
    college_student() : student(), major(0), english(0), programming(0), advance_math(0) {}  // 添加默认构造函数实现

    college_student(QString id,  // 添加id参数
                    QString name,
                    GENDER gender,
                    int age,
                    QString class_num,
                    double major,
                    double english,
                    double programming,
                    double advance_math
                    ):
        student(id,name,gender,age,class_num,COLLEGE),  // 传递id参数
        major(major),english(english),programming(programming),advance_math(advance_math){};

    college_student(student& stu,
                    double major,
                    double english,
                    double programming,
                    double advance_math
                    ):
        student(stu),
        major(major),english(english),programming(programming),advance_math(advance_math){};

    // 重载赋值运算符
    college_student& operator=(const college_student& other) {
        if (this != &other) {
            // 调用基类的赋值运算符
            student::operator=(other);
            major = other.major;
            english = other.english;
            programming = other.programming;
            advance_math = other.advance_math;
        }
        return *this;
    }

    double sum() override {
        return major + english + programming + advance_math;
    }

    double average() override {
        return sum() / 4.0;
    }

    // 添加获取各科成绩的函数
    double getMajor() const { return major; }
    double getEnglish() const { return english; }
    double getProgramming() const { return programming; }
    double getAdvanceMath() const { return advance_math; }

private:
    double major;
    double english;
    double programming;
    double advance_math;
};

#endif // STUDENT_H
