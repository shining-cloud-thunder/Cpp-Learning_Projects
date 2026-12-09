// 题目四：友元
#include "../net_class_integration/net_class_integration.hpp"

// ① operator<< 不能写成成员函数：
// 成员函数隐含的第一个参数是 this（Server*），写成成员会变成 s << os，
// 而我们要的是 cout << s，左操作数必须是 ostream，所以只能写成外部函数。
std::ostream& operator<<(std::ostream &os, const Server &s) {
    os << "Server(" << s.m_name << ", " << s.m_port << ")";
    return os;
}

// ② 这里宁可用友元也不加 getter：
// 只有健康检查需要临时读一次私有成员，加两个 getter 等于把内部数据暴露给所有人，
// 友元只授权给 HealthChecker 这一个类，范围更小。
// ③ 友元关系不能继承：
// 友元是“类/函数”之间的授权，不是成员；FileServer 不会因为 Server 声明了友元
// 就自动获得访问 Server 私有成员的权限，每个类要自己声明。
class HealthChecker {
public:
    bool check(const Server &s) const {
        return !s.m_name.empty() && s.m_port >= 1; // m_port 是 uint16_t，最大就是 65535
    }
};

bool check_all(Server *servers[], int n) {
    HealthChecker hc;
    bool all_ok = true;
    for (int i = 0; i < n; ++i) {
        bool ok = hc.check(*servers[i]);
        std::cout << servers[i]->get_name() << " 健康检查："
                  << (ok ? "通过" : "失败") << std::endl;
        if (!ok) {
            all_ok = false;
        }
    }
    return all_ok;
}

int main() {
    Server http("HTTP-1", 8080);
    Server echo("ECHO-1", 9000);

    Server *arr[2] = {&http, &echo};

    std::cout << http << std::endl;
    check_all(arr, 2);

    return 0;
}
