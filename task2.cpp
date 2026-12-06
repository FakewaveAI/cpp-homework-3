/*
Добавил ввод пары из потока входных данных
добавил команду upd room i, которая после этого вводит обновленную пару в rooms[i]
при неверном индексе error

В связи с этим используется концепт: вводимое, выводимое и проверяемое на равенство

Pair не скомпилируется при Pair<vector<int>, vector<int>> (vector<int> нельзя вывести и ввести)
*/

#include <concepts>
#include <iostream>
#include <vector>
#include <string>

template<typename T>
concept Printable = requires(std::ostream& os, const T& x) {
    { os << x } -> std::same_as<std::ostream&>;
};

template<typename T>
concept Gettable = requires(std::istream& is, T& x) {
    { is >> x } -> std::same_as<std::istream&>;
};

template<typename T>
concept Printable_Gettable_Comparable = Printable<T> && Gettable<T>
    && std::equality_comparable<T>;

template<Printable_Gettable_Comparable F, Printable_Gettable_Comparable S>
struct Pair {
    F first;
    S second;
    Pair(F f, S s) : first(std::move(f)), second(std::move(s)) {}

    friend bool operator==(const Pair& a, const Pair& b) {
        return a.first == b.first && a.second == b.second;
    }

    friend std::ostream& operator<<(std::ostream& os, const Pair& a) {
        os << '(' << a.first << ", " << a.second << ')';
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Pair& a) {
        is >> a.first >> a.second;
        return is;
    }
};

int main() {
    std::vector<Pair<int, std::string>> courses;
    std::vector<Pair<std::string, int>> rooms;
    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }
        if (cmd == "put") {
            std::string type;
            std::cin >> type;
            if (type == "room") {
                std::string name;
                int aud;
                std::cin >> name >> aud;
                rooms.emplace_back(name, aud);
            } else if (type == "course") {
                int slot;
                std::string title;
                std::cin >> slot >> title;
                courses.emplace_back(slot, title);
            } else {
                std::cout << "error\n";
            }
        } else if (cmd == "print") {
            std::string type;
            std::cin >> type;
            if (type == "room") {
                bool flag = false;
                for (auto& x : rooms) {
                    if (flag) {
                        std::cout << " ";
                    }
                    flag = true;
                    std::cout << x;
                }
                std::cout << '\n';
            } else if (type == "course") {
                bool flag = false;
                for (auto& x : courses) {
                    if (flag) {
                        std::cout << " ";
                    }
                    flag = true;
                    std::cout << x;
                }
                std::cout << '\n';
            } else {
                std::cout << "error\n";
            }
        } else if (cmd == "find") {
            std::string type;
            std::cin >> type;
            if (type == "room") {
                std::string name;
                std::cin >> name;
                int j = -1;
                for (int i = 0; i < static_cast<int>(rooms.size()); ++i) {
                    if (rooms[i].first == name) {
                        j = i;
                        break;
                    }
                }
                if (j == -1) {
                    std::cout << "error\n";
                } else {
                    std::cout << rooms[j] << '\n';
                }
            } else {
                std::cout << "error\n";
            }
        } else if (cmd == "eq") {
            std::string type;
            std::cin >> type;
            if (type == "room") {
                int i, j;
                std::cin >> i >> j;
                int sz = static_cast<int>(rooms.size());
                if (i < 0 || j < 0 || i >= sz || j >= sz) {
                    std::cout << "error\n";
                } else {
                    if (rooms[i] == rooms[j]) {
                        std::cout << "equal\n";
                    } else {
                        std::cout << "not equal\n";
                    }
                }
            } else if (type == "course") {
                int i, j;
                std::cin >> i >> j;
                int sz = static_cast<int>(courses.size());
                if (i < 0 || j < 0 || i >= sz || j >= sz) {
                    std::cout << "error\n";
                } else {
                    if (courses[i] == courses[j]) {
                        std::cout << "equal\n";
                    } else {
                        std::cout << "not equal\n";
                    }
                }
            } else {
                std::cout << "error\n";
            }
        } else if (cmd == "upd") {
            std::string type;
            std::cin >> type;
            if (type == "room") {
                int i;
                std::cin >> i;
                if (i < 0 || i >= static_cast<int>(rooms.size())) {
                    std::cout << "error\n";
                    std::string x;
                    int y;
                    std::cin >> x >> y;
                } else {
                    std::cin >> rooms[i];
                }
            } else {
                std::cout << "error\n";
            }
        } else {
            std::cout << "error\n";
        }
        getline(std::cin, cmd);
    }
}