#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <unordered_map>

/*
课后小练习
1.将菜品数据改用存储，以菜品ID作为键，菜品对象作为值。map
2.实现功能:输入菜品ID，快速查询对应的菜品名称与价格，不存在则提示错误。
3.实现用户账号管理:用unordered_map 存储「用户名-密码」键值对，支持登录验证。
*/

class Cuisine {
public:
    std::string name;
    int price;
    Cuisine() = default;
    Cuisine(const std::string& name, int price) : name(name), price(price) {}

    ~Cuisine() = default;

};

void section(const char* title) {
    std::cout << "\n=== " << title << " ===" << std::endl;
}

// 练习 2：按菜品 ID 查询，找不到时给出错误提示
// 传 const 引用：只读查询，避免拷贝整张表
void queryCuisine(const std::map<int, Cuisine>& menu, int id) {
    // find 找不到时返回 end()，不会像 operator[] 那样偷偷插入新元素
    auto it = menu.find(id);
    if (it == menu.end()) {
        std::cout << "查询失败：菜品 ID " << id << " 不存在" << std::endl;
        return;
    }
    // it->first 是键（ID），it->second 是值（Cuisine 对象）
    std::cout << "ID " << it->first << " -> " << it->second.name
              << "，" << it->second.price << " 元" << std::endl;
}

// 练习 3：登录验证
bool login(const std::unordered_map<std::string, std::string>& accounts,
           const std::string& user, const std::string& password) {
    auto it = accounts.find(user);
    if (it == accounts.end()) {
        std::cout << "登录失败：用户「" << user << "」不存在" << std::endl;
        return false;
    }
    if (it->second != password) {
        std::cout << "登录失败：密码错误" << std::endl;
        return false;
    }
    std::cout << "登录成功：欢迎 " << user << std::endl;
    return true;
}

int main() {
    // ---------- 练习 1：用 map 存储菜品 ----------
    section("练习 1：map<int, Cuisine> 菜品表");
    std::map<int, Cuisine> menu;
    menu.insert({101, Cuisine("宫保鸡丁", 38)});   // insert 键已存在时不会覆盖
    menu.emplace(102, Cuisine("鱼香肉丝", 32));    // emplace 原地构造，少一次临时对象
    menu[103] = Cuisine("麻婆豆腐", 26);           // operator[] 要求 value 可默认构造
    menu[104] = Cuisine("水煮鱼", 58);

    // map 按 key 自动升序排列，遍历顺序与插入顺序无关
    for (const auto& [id, dish] : menu) {
        std::cout << id << " : " << dish.name << " / " << dish.price << " 元" << std::endl;
    }
    std::cout << "菜品总数：" << menu.size() << std::endl;

    // ---------- 练习 2：按 ID 快速查询 ----------
    section("练习 2：输入菜品 ID 查询（模拟用户输入）");
    // 这里用数组模拟用户输入，避免 demo 运行时需要手动敲键盘
    int inputs[] = {101, 104, 999};
    for (int id : inputs) {
        queryCuisine(menu, id);
    }

    // ---------- map 的常见坑 ----------
    section("operator[] 的陷阱：查不存在的键会插入默认对象");
    std::cout << "查询前 size = " << menu.size() << std::endl;
    // 键 999 不存在，operator[] 会用 Cuisine() 默认构造一个空菜品并插入
    const Cuisine& empty = menu[999];
    std::cout << "menu[999] 得到空对象：name=\"" << empty.name
              << "\", price=" << empty.price << std::endl;
    std::cout << "查询后 size = " << menu.size()
              << "（只读查询必须用 find / at / count）" << std::endl;

    section("at() 与 count()：只读查询的两种安全写法");
    try {
        // at 找不到时抛 std::out_of_range，不会插入元素
        const Cuisine& dish = menu.at(888);
        std::cout << dish.name << std::endl;
    } catch (const std::out_of_range& e) {
        std::cout << "at(888) 抛出异常：" << e.what() << std::endl;
    }
    std::cout << "count(102) = " << menu.count(102) << "，count(888) = " << menu.count(888) << std::endl;

    section("erase 删除元素");
    // 顺便把前面 operator[] 插入的空对象 999 一起清掉
    std::cout << "erase(104) 删除个数：" << menu.erase(104) << std::endl;
    std::cout << "erase(999) 删除个数：" << menu.erase(999) << std::endl;
    std::cout << "erase(777) 删除个数：" << menu.erase(777) << "（键不存在返回 0）" << std::endl;

    // ---------- 练习 3：unordered_map 账号管理 ----------
    section("练习 3：unordered_map<string, string> 账号管理");
    std::unordered_map<std::string, std::string> accounts = {
        {"alice", "123456"},
        {"bob", "abc123"},
    };
    accounts["carol"] = "pass789";            // operator[] 写入，键存在时直接覆盖
    accounts.insert({"dave", "dave2024"});    // insert 新键，成功
    accounts.insert({"alice", "hacked"});     // insert 已存在的键，失败且不覆盖

    // 遍历顺序由哈希值决定，与插入顺序无关，不能依赖顺序
    for (const auto& [user, pwd] : accounts) {
        std::cout << user << " -> " << pwd << std::endl;
    }
    std::cout << "账号总数：" << accounts.size()
              << "（alice 的密码仍是 " << accounts.at("alice") << "）" << std::endl;

    section("登录验证");
    // 三个用例都调用一遍，分别覆盖：密码正确 / 密码错误 / 用户不存在
    int passed = 0;
    passed += login(accounts, "alice", "123456") ? 1 : 0;
    passed += login(accounts, "alice", "wrong") ? 1 : 0;
    passed += login(accounts, "eve", "123456") ? 1 : 0;
    std::cout << "登录成功次数：" << passed << " / 3" << std::endl;

    return 0;
}
