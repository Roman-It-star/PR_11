#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <windows.h>

using namespace std;

class Time {
private:
    int hours;
    int minutes;
    int seconds;

    void normalize() {
        if (hours < 0 || minutes < 0 || seconds < 0) {
            throw invalid_argument("Значения времени не могут быть отрицательными.");
        }

        minutes += seconds / 60;
        seconds %= 60;

        hours += minutes / 60;
        minutes %= 60;
    }

    int toSeconds() const {
        return hours * 3600 + minutes * 60 + seconds;
    }

public:
    Time() : hours(0), minutes(0), seconds(0) {}

    Time(int h, int m, int s) : hours(h), minutes(m), seconds(s) {
        normalize();
    }

    void print() const {
        cout << setfill('0') << setw(2) << hours << ":"
            << setw(2) << minutes << ":"
            << setw(2) << seconds << endl;
    }

    // Сложение Time + Time
    Time operator+(const Time& other) const {
        return Time(
            this->hours + other.hours,
            this->minutes + other.minutes,
            this->seconds + other.seconds
        );
    }

    // Вычитание Time - Time
    Time operator-(const Time& other) const {
        int total1 = this->toSeconds();
        int total2 = other.toSeconds();
        int resultSec = total1 - total2;

        if (resultSec < 0)
            resultSec = 0;

        return Time(0, 0, resultSec);
    }

    // Time + seconds (в секундах)
    Time operator+(int sec) const {
        return Time(0, 0, this->toSeconds() + sec);
    }

    // Comparison ==
    bool operator==(const Time& other) const {
        return this->toSeconds() == other.toSeconds();
    }

    // Геттеры (при необходимости)
    int getHours() const { return hours; }
    int getMinutes() const { return minutes; }
    int getSeconds() const { return seconds; }

    // Дружественная функция для int + Time
    friend Time operator+(int sec, const Time& time);
};

// int + Time
Time operator+(int sec, const Time& time) {
    return Time(0, 0, time.toSeconds() + sec);
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Time t1(1, 59, 30);
    Time t2(0, 2, 45);

    cout << "Время t1: ";
    t1.print();

    cout << "Время t2: ";
    t2.print();

    Time sum = t1 + t2;
    cout << "Сложение t1 + t2: ";
    sum.print();

    Time diff = t1 - t2;
    cout << "Вычитание t1 - t2: ";
    diff.print();

    Time t3 = t1 + 90;
    cout << "Сложение t1 + 90 секунд: ";
    t3.print();

    Time t4 = 120 + t2;
    cout << "Сложение 120 секунд + t2: ";
    t4.print();

    cout << "Равны ли t1 и t2? ";
    cout << (t1 == t2 ? "Да" : "Нет") << endl;

    return 0;
}