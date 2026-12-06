/*
 Добавлена команда avg k
 k - натуральное число (иначе error: incorrect argument)
 возвращает среднее арифметическое последних k оценок (либо всех, если их меньше k)
 с точностью до одного знака после запятой
 если журнал пустой кидает ошибку EmptyError
*/

#include <algorithm>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

class LabError : public std::exception {
public:
    explicit LabError(const std::string& msg) : msg_(msg) {}
    const char* what() const noexcept override { return msg_.c_str(); }
private:
    std::string msg_;
};

class ParseError : public LabError {
public:
    using LabError::LabError;
};

class RangeError : public LabError {
public:
    RangeError() : LabError("score out of range") {}
};

class StateError : public LabError {
public:
    StateError() : LabError("nothing to undo") {}
};

class EmptyError : public LabError {
public:
    EmptyError() : LabError("book is empty") {}
};

void doAdd(std::vector<std::pair<int, int>>& book, int id, int score) {
    if (score < 0 || score > 10) {
        throw RangeError();
    }
    book.emplace_back(id, score);
}

void doUndo(std::vector<std::pair<int, int>>& book) {
    if (book.empty()) {
        throw StateError();
    }
    book.pop_back();
}

void doList(const std::vector<std::pair<int, int>>& book) {
    if (book.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    bool flag = false;
    for (auto& x : book) {
        if (flag) {
            std::cout << ' ';
        } else {
            flag = true;
        }
        std::cout << x.first << ":" << x.second;
    }
    std::cout << '\n';
}

void doAvgK(const std::vector<std::pair<int, int>> &book, int k) {
    if (k <= 0) {
        throw ParseError("incorrect argument");
    }
    if (book.empty()) {
        throw EmptyError();
    }
    double ans = 0;
    int sz = static_cast<int>(book.size());
    for (int i = sz - 1; i >= std::max(0, sz - k); --i) {
        ans += book[i].second;
    }
    ans /= std::min(sz, k);
    std::cout << std::fixed << std::setprecision(1) << ans << '\n';
}

std::vector<std::string> split(const std::string& text) {
    std::vector<std::string> words;
    std::string cur;
    for (auto& x : text) {
        if (x == ' ') {
            if (!cur.empty()) {
                words.push_back(cur);
            }
            cur = "";
        } else {
            cur += x;
        }
    }
    if (!cur.empty()) {
        words.push_back(cur);
    }
    return words;
}

int parse_int(const std::string& s) {
    try {
        std::size_t pos;
        int x = std::stoi(s, &pos);
        if (pos != s.size()) {
            throw ParseError("argument is not integer");
        }
        return x;
    } catch (const std::exception&) {
        throw ParseError("argument is not integer");
    }
}

int main() {
    std::vector<std::pair<int, int>> book;
    std::string cmd;
    while (getline(std::cin, cmd)) {
        std::vector<std::string> command = split(cmd);
        try {
            if (command.empty()) {
                continue;
            }
            if (command[0] == "stop") {
                break;
            }
            if (command[0] == "add") {
                if (command.size() != 3) {
                    throw ParseError("incorrect number of arguments");
                }
                int id = parse_int(command[1]);
                int score = parse_int(command[2]);
                doAdd(book, id, score);
            } else if (command[0] == "undo") {
                if (command.size() != 1) {
                    throw ParseError("incorrect number of arguments");
                }
                doUndo(book);
            } else if (command[0] == "list") {
                if (command.size() != 1) {
                    throw ParseError("incorrect number of arguments");
                }
                doList(book);
            } else if (command[0] == "avg") {
                if (command.size() != 2) {
                    throw ParseError("incorrect number of arguments");
                }
                int k = parse_int(command[1]);
                doAvgK(book, k);
            } else {
                throw ParseError("unknown command");
            }
        } catch (const LabError& er) {
            std::cout << "error: " << er.what() << '\n';
        }
    }
}
