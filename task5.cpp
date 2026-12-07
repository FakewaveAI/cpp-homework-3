/*
Моделирую работу принтера

добавил возможность изменять имя ресурса оператором += (видно в выводе)
печатает updated oldname -> newname

В выводе видно, что при исключении порядок ровно такой:
acquired LabPrinter67
released LabPrinter67
error: simulated failure
free

released раньше error, free после catch показывает, что ресурс освободился
т.е. все работает
 */

#include <stdexcept>
#include <iostream>
#include <string>

class PrinterGuard {
public:
    explicit PrinterGuard(const std::string& name) : name_(name) {
        cntActive_++;
        std::cout << "acquired " << name << '\n';
    }

    PrinterGuard& operator+=(const std::string& upd) {
        std::cout << "updated " << name_ << " -> ";
        name_ += upd;
        std::cout << name_ << '\n';
        return *this;
    }

    ~PrinterGuard() {
        cntActive_--;
        std::cout << "released " << name_ << '\n';
    }

    void use() {
        std::cout << "using " << name_ << '\n';
    }

    PrinterGuard(PrinterGuard& other) = delete;
    PrinterGuard& operator=(PrinterGuard& other) = delete;
    PrinterGuard(PrinterGuard&& other) = delete;
    PrinterGuard& operator=(PrinterGuard&& other) = delete;

    static int cnt() {
        return cntActive_;
    }
private:
    std::string name_;
    inline static int cntActive_ = 0;
};

int main() {
    std::string name = "LabPrinter67";
    if (true) {
        PrinterGuard a(name);
        a += "52";
        a.use();
    }
    if (PrinterGuard::cnt() == 0) {
        std::cout << "free\n";
    }
    try {
        PrinterGuard a(name);
        throw std::runtime_error("simulated failure");
    } catch (const std::exception& ex) {
        std::cout << "error: " << ex.what() << '\n';
    }
    if (PrinterGuard::cnt() == 0) {
        std::cout << "free\n";
    }
}