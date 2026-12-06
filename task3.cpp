/*
    Отдельно реализован swap

    copy-and-swap
    реализован в Draft& operator=(const Draft& other) {}
    создаем временный Draft temp, в него сохраняем other и свапаем *this с temp; temp сам уничтожится при выходе

    move-and-swap
    реализован в  Draft& operator=(Draft&& other) noexcept {}
    создаем временный Draft temp, через move опустошаем other и переводим все данные в temp
    свапаем *this и temp

    move a a работает согласно Draft& operator=(Draft&& other) noexcept {}
    то есть не делает ничего (с начала забирает данные а потом возвращает через свап)
*/

#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <cstring>

class Draft {
public:
    Draft() = default;
    ~Draft() {
        delete[] data_;
    }

    Draft(const Draft& other) {
        size_ = other.size_;
        capacity_ = other.capacity_;
        if (other.data_ == nullptr) {
            data_ = nullptr;
        } else {
            data_ = new char[capacity_];
            std::memcpy(data_, other.data_, size_);
        }
    }

    void swap(Draft& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    Draft& operator=(const Draft& other) {
        Draft temp(other);
        swap(temp);
        return *this;
    }

    Draft(Draft&& other) noexcept{
        swap(other);
    }

    Draft& operator=(Draft&& other) noexcept {
        Draft temp(std::move(other));
        swap(temp);
        return *this;
    }

    void append(const char* s) {
        int n = static_cast<int>(std::strlen(s));
        if (size_ + n > capacity_) {
            if (capacity_ == 0) {
                capacity_ = 1;
            }
            while (size_ + n > capacity_) {
                capacity_ *= 2;
            }
            char* data1 = new char[capacity_];
            if (size_ > 0) {
                std::memcpy(data1, data_, size_);
            }
            delete[] data_;
            data_ = data1;
        }
        for (int i = 0; i < n; ++i) {
            data_[size_] = s[i];
            size_++;
        }
    }

    void append(const std::string& s) {
        append(s.c_str());
    }

    friend std::ostream& operator<<(std::ostream& os, const Draft& draft){
        if (draft.size_ == 0) {
            os << "(empty)";
        } else {
            os.write(draft.data_, static_cast<int>(draft.size_));
        }
        return os;
    }

    void clear() {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }
private:
    char *data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
};

int main() {
    std::map<std::string, Draft> mp;
    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "quit") {
            return 0;
        }
        if (cmd == "new") {
            std::string name;
            std::cin >> name;
            mp[name] = Draft();
        } else if (cmd == "append") {
            std::string name;
            std::cin >> name;
            std::string txt;
            std::cin >> txt;
            mp[name].append(txt);
        } else if (cmd == "copy") {
            std::string dst;
            std::string src;
            std::cin >> dst >> src;
            mp[dst] = mp[src];
        } else if (cmd == "move") {
            std::string dst;
            std::string src;
            std::cin >> dst >> src;
            mp[dst] = std::move(mp[src]);
        } else if (cmd == "show") {
            std::string name;
            std::cin >> name;
            std::cout << mp[name] << '\n';
        }
    }
}