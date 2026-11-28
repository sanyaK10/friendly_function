#include <iostream>
#include <numeric>

// 1/3 5/8
class Fraction {
private:
    int num; // чисельник
    int den; // знаменник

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
    Fraction(int numerator, int denominator) : num(numerator), den(denominator) {
        if (denominator == 0) {
            denominator = 1;
        }
        simplify();
    }

    Fraction operator+(const Fraction& other) const {
        int newNum = num * other.den + other.num * den;
        int newDen = den * other.den;
        return Fraction(newNum, newDen);
    }
    Fraction operator+(int other) const {
        Fraction r(other, 1);
        return *this + r;
    }
    friend Fraction operator+(int left, const Fraction& other) {
        Fraction l(left, 1);
        return l + other;
    }

    Fraction& operator+=(const Fraction& right) {
        *this = *this + right;
        return *this;
    }

    friend std::ostream& operator<<(std::ostream& os, const Fraction& f) {
        if (f.den == 1) {
            os << 1;
        }
        else {
            os << f.num << '/' << f.den;
        }
        return os;
    }
    friend std::istream& operator>>(std::istream& is, Fraction& f) {
        int n = 0, d = 1;
        char slash = 0;
        // 10/56
        is >> n >> slash >> d;
        f.num = n;
        f.den = d == 0 ? 1 : d;
        f.simplify();
        return is;
    }

    // префіксна форма
    Fraction& operator++() {
        num += den;
        return *this;
    }

    // постфіксна форма
    Fraction operator++(int) { // dummy int
        Fraction r(num, den);
        num += den;
        return r;
    }

    friend void printFraction(const Fraction& f);
};

void printFraction(const Fraction& f) {
    std::cout << f.num << "/" << f.den << '\n';
}

int main()
{
    Fraction f1(3, 5);
    Fraction f2(1, 5);

    f1 += f2;

    //int number = 10;
    //std::cout << ++number << '\n';
    //std::cout << number << '\n';

    //std::cout << 10 + 12 << '\n';
    //std::cout << false && true << '\n';
    //std::cout << (56.8 < 10.5) << '\n';

    //Fraction f1(3, 5), f2(1,5);
    //printFraction(f1 + f2);
    //printFraction(f1 + 4);
    //printFraction(4 + f1);

    //std::cout << 1;

    ////std::cout << f1.num << '/' << f1.den;

    //std::cout << f1 + f2 << '\n';
    //std::cin >> f1;
    //std::cout << f1;
    //std::cout << (f1 == f2) << '\n';
}