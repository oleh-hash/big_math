#include <iostream>
#include <vector>

using namespace std;

class bigint {
    static const long long BASE = 10;
    static const long long SIZE = 10000;

    long long digits[SIZE];

    int length = 0;
public:

    bigint(){
        for (int i = 0; i < SIZE; ++i) {
            digits[i] = 0;
        }
    }

    bigint(const bigint& other) {
        for (int i = 0; i < SIZE; i++) {
            digits[i] = other.digits[i];
        }
    }

    bigint& operator=(const bigint& other) {
        for (int i = 0; i < SIZE; i++) {
            digits[i] = other.digits[i];
        }

        return *this;

    }


    bigint(long long x) {
        for (int i = 0; i < SIZE; i++) {
            digits[i] = 0;
        }

        int next = 0;
        while (x) {
            digits[next++] = x % BASE;
            x /= BASE;
        }
    }

    void operator+=(const bigint& other) {
        for (int i = 0; i < SIZE; i++) {        //сначала сложим числа поразрядно,
            digits[i] += other.digits[i];       //игнорируя переполнения
        }

        for (int i = 0; i < SIZE - 1; i++) {    //а затем поочередно выполним переносы
            if (digits[i] >= BASE) {            //для каждого разряда
                digits[i] -= BASE;
                digits[i + 1]++;
            }
        }
    }

    bigint operator+(const bigint& other) {
        bigint n(*this);
        n += other;
        return n;
    }

    bigint& operator++() {
        *this += 1;
        return *this;
    }

    void operator-=(const bigint& other) {
        for (int i = 0; i < SIZE; i++) {        //сначала сложим числа поразрядно,
            digits[i] -= other.digits[i];       //игнорируя переполнения
        }

        for (int i = 0; i < SIZE - 1; i++) {    //а затем поочередно выполним переносы
            if (digits[i] < 0) {            //для каждого разряда
                digits[i] += BASE;
                digits[i + 1]--;
            }
        }
    }

    bigint operator-(const bigint& other) {
        bigint n(*this);
        n -= other;
        return n;
    }

    bigint& operator--(){
        *this -= 1;
        return *this;
    }

    void operator*=(const bigint& other) {
        *this = *this * other;
    }

    bigint operator*(const bigint& other) {
        bigint result;

        for (int i = 0; i < SIZE; i++) {             //игнорируем переполнения всего числа
            for (int j = 0; j < SIZE - i; j++) {     //(откидываем разряды больше SIZE)
                result.digits[i + j] += digits[i] * other.digits[j];
            }
        }

        //Не забываем, что мы могли переполнить размер разряда более, чем в два раза.
        //Для переноса воспользуемся делением.
        for (int i = 0; i < SIZE - 1; i++) {
            result.digits[i + 1] += result.digits[i] / BASE;
            result.digits[i] %= BASE;
        }

        return result;
    }

    void operator/=(long long x) {
        for (int i = SIZE - 1; i >= 0; i--) {
            if (i) {
                digits[i - 1] += (digits[i] % x) * BASE;
            }

            digits[i] /= x;
        }
    }

    bigint operator/(long long x) {
        bigint n(*this);
        n /= x;
        return n;
    }

};





int main() {
bigint a = 100;
bigint b = 33;
bigint c = 23;
a += c;
c = a + b;

    return 0;
}
