#include <algorithm>
#include <iostream>
#include <vector>
class Student{
    std::string m_name;
    int m_age;
    int m_score;
    public:
    Student(std::string name, int age, int score) : m_name(std::move(name)), m_age(age), m_score(score) {}
    std::string getName() const { return m_name; }
    int getAge() const { return m_age; }
    int getScore() const { return m_score; }
    ~Student() = default;
};

int main(){
    Student s1("张三", 18, 80);
    Student s2("李四", 19, 95);
    Student s3("王五", 20, 83);

    std::vector<Student> students{ s1, s2, s3 };

    // sort是按成绩排序的
    std::sort(students.begin(), students.end(), [](const Student& a, const Student& b) {
        return a.getScore() > b.getScore();
    });

    // 打印排序后的成绩
    for (const Student& s : students) {
        std::cout << s.getName() << " 的成绩是 " << s.getScore() << std::endl;
    }

}
