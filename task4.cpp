/*
 Добавил запрос filter_priority p
 оставляет только реквесты с приоритетом >= p
 проверка реализована с помощью лямбды и вставлена в общий с filter_course std::function
 */

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Request {
    Request(int id, int course, int priority) : id_(id), course_(course), priority_(priority) {}
    friend std::ostream& operator<<(std::ostream& os, const Request &r) {
        os << r.id_ << ":" << r.course_ << ":" << r.priority_;
        return os;
    }
    int id_;
    int course_;
    int priority_;
};

class OtherCourse {
public:
    OtherCourse(int c) : c_(c) {}

    bool operator()(const Request& x) const {
        return x.course_ != c_;
    }
private:
    int c_;
};

int main() {
    std::string cmd;
    std::vector<Request> req;
    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }
        if (cmd == "add") {
            int id;
            int course;
            int priority;
            std::cin >> id >> course >> priority;
            req.emplace_back(id, course, priority);
        } else if (cmd == "print") {
            if (req.empty()) {
                std::cout << "(empty)\n";
            } else {
                bool flag = false;
                for (auto &x : req) {
                    if (flag) {
                        std::cout << ' ';
                    } else {
                        flag = true;
                    }
                    std::cout << x;
                }
                std::cout << '\n';
            }
        } else if (cmd == "filter_course" || cmd == "filter_priority") {
            std::function<bool(const Request&)> f;
            if (cmd == "filter_course") {
                int c;
                std::cin >> c;
                OtherCourse fc(c);
                f = fc;
            } else {
                int p;
                std::cin >> p;
                auto fp = [p] (const Request& x) { return x.priority_ < p; };
                f = fp;
            }
            req.erase(std::remove_if(req.begin(), req.end(),f), req.end());
        } else if (cmd == "sort_priority") {
            std::sort(req.begin(), req.end(),
                [](const Request& a, const Request& b) { return a.priority_ > b.priority_; });
        } else {
            std::cout << "error\n";
        }
    }
}
