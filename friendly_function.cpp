#include <iostream>
#include <numeric>
#include <algorithm>
#include <compare>
#include <cstring>
#include <cmath>

class Fraction {
private:
    int num;
    int den;

    void simplify() {
        if (den < 0) {
            num = -num;
            den = -den;
        }

        int common = std::gcd(num, den);
        num /= common;
        den /= common;
    }

public:
    Fraction(int numerator, int denominator) {
        num = numerator;
        den = (denominator == 0) ? 1 : denominator;
        simplify();
    }

    // Оператор +
    Fraction operator+(const Fraction& other) const {
        int newNum = num * other.den + other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    Fraction operator+(int right) const {
        return *this + Fraction(right, 1);
    }

    // Префіксний --
    Fraction& operator--() {
        num -= den;
        simplify();
        return *this;
    }

    // Постфіксний --
    Fraction operator--(int) {
        Fraction temp = *this;
        num -= den;
        simplify();
        return temp;
    }

    // Fraction - Fraction
    Fraction operator-(const Fraction& other) const {
        int newNum = num * other.den - other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }

    // Fraction - int
    Fraction operator-(int right) const {
        return Fraction(num - right * den, den);
    }

    // int - Fraction
    friend Fraction operator-(int left, const Fraction& right) {
        return Fraction(left * right.den - right.num, right.den);
    }

    // Оператор -=
    Fraction& operator-=(const Fraction& other) {
        num = num * other.den - other.num * den;
        den = den * other.den;
        simplify();
        return *this;
    }

    // Оператор <<
    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        os << f.num << '/' << f.den;
        return os;
    }

    // Оператор ==
    bool operator==(const Fraction& other) const {
        return num * other.den == other.num * den;
    }

    // Оператор !=
    bool operator!=(const Fraction& other) const {
        return num * other.den != other.num * den;
    }

    // Оператор <=>
    std::strong_ordering operator<=>(const Fraction& other) const {
        return (num * other.den <=> other.num * den);
    }

    // Оператор []
    int operator[](const char* val) const {
        if (strcmp(val, "num") == 0) return num;
        if (strcmp(val, "den") == 0) return den;
        return num / den;
    }

    // Перетворення в double
    explicit operator double() const {
        return num / double(den);
    }

    // Перетворення в int
    operator int() const {
        return num / den;
    }

    friend void printFraction(const Fraction& f);
};

void printFraction(const Fraction& f) {
    std::cout << f.num << "/" << f.den << '\n';
}

class Power {
private:
    int exponent;

public:
    explicit Power(int e) : exponent(e) {}

    int operator()(int value) {
        return std::pow(value, exponent);
    }
};

int main() {
    Fraction f1(5, 3);
    Fraction f2(1, 3);

    std::cout << "f1: " << f1 << '\n';
    std::cout << "f2: " << f2 << '\n';

    // Префіксний декремент
    std::cout << "\nPrefix --f1: " << --f1 << '\n';

    // Постфіксний декремент
    std::cout << "Postfix f1--: " << f1-- << '\n';
    std::cout << "After f1--: " << f1 << '\n';

    // Fraction - Fraction
    std::cout << "\nFraction - Fraction: " << f1 - f2 << '\n';

    // Fraction - int
    std::cout << "Fraction - int: " << f1 - 2 << '\n';

    // int - Fraction
    std::cout << "int - Fraction: " << 5 - f2 << '\n';

    // Оператор -=
    f1 -= f2;
    std::cout << "After -=: " << f1 << '\n';

    // Оператор +
    std::cout << "\nAddition: " << f1 + f2 << '\n';

    // Порівняння
    std::cout << "f1 == f2: " << (f1 == f2) << '\n';
    std::cout << "f1 != f2: " << (f1 != f2) << '\n';

    // Перетворення типів
    std::cout << "\ndouble: " << double(f1) << '\n';

    int i = f1;
    std::cout << "int: " << i << '\n';

    // Оператор []
    std::cout << "\nNumerator: " << f1["num"] << '\n';
    std::cout << "Denominator: " << f1["den"] << '\n';

    // Сортування
    Fraction arr[] = {
        Fraction(5, 7),
        Fraction(2, 4),
        Fraction(4, 7),
        Fraction(1, 5),
        Fraction(8, 9)
    };

    std::sort(arr, arr + 5);

    std::cout << "\nSorted fractions:\n";

    for (int i = 0; i < 5; i++) {
        std::cout << arr[i] << '\n';
    }
}