#include <iostream>
#include <vector>

using namespace std;

class bigint {
    static const long long BASE = 10;

    vector<int> digits;
public:


    bigint() {
        digits.push_back(0);
    }

    bigint(int number) {
        while (number > 0) {
            int digit = number % 10;
            digits.push_back(digit);
            number /= 10;
        }
        if(digits.size() == 0) digits.push_back(0);
    }

    void print() {
        for (int i = digits.size() - 1; i >= 0; --i) {
            cout << digits[i];
        }
        cout << endl;
    }

    bigint operator=(const bigint& other) {
        digits = other.digits;
        return *this;
    }

    bigint operator=(const vector<int> &other) {
        digits = other;
        return *this;
    }

    bool operator>(bigint& other){
        if (this->digits.size() > other.digits.size()) return 1;
        if (this->digits.size() < other.digits.size()) return 0;
        for (int i = 0; i < digits.size(); ++i) {
            if (this->digits[i] > other.digits[i]) return 1;
            if (this->digits[i] < other.digits[i]) return 0;
        }
        return 0;
    }

    bool operator<(bigint& other){
        return other>*this;
    }


    bool operator==(const bigint& other){
        if (this->digits.size() != other.digits.size()) return 0;
        for (int i = 0; i < digits.size(); ++i) {
            if (this->digits[i] != other.digits[i]) return 0;
        }
        return 1;
    }

    bool operator!=(const bigint& other){
        if (this->digits.size() != other.digits.size()) return 1;
        for (int i = 0; i < digits.size(); ++i) {
            if (this->digits[i] != other.digits[i]) return 1;
        }
        return 0;
    }

    bigint operator+=(const bigint &other) {
        int size_big = this->digits.size();
        int size_small = other.digits.size();
        if (other.digits.size() > this->digits.size()) swap(size_big, size_small);

        for (int i = 0; i < size_small; ++i) {
            this->digits[i] += other.digits[i];
        }
        for (int i = 1; i < size_big; ++i) {
            if (this->digits[i - 1] >= BASE) {
                this->digits[i - 1] -= BASE;
                this->digits[i]++;
            }
        }
        if (this->digits.back() >= BASE) {
            this->digits.back() -= BASE;
            this->digits.push_back(1);
        }
        return *this;

    }

    bigint operator+(const bigint &other) {
        bigint n(*this);
        n += other;
        return n;
    }

    bigint operator+(const int& other){
        bigint n(*this);
        bigint oth = other;
        n += oth;
        return n;
    }

    bigint operator-=(const bigint &other) {
//        int size_big = this->digits.size();
//        int size_small = other.digits.size();

        vector<int> main_number = this->digits;
        vector<int> secondary_number = other.digits;

//        bool negative = false;
//        if (secondary_number.size() > this->digits.size()) {
//            swap(size_big, size_small);
//            swap(main_number, secondary_number);
//            negative = true;
//        }

        for (int i = 0; i < main_number.size(); ++i) {
            main_number[i] -= secondary_number[i];
        }
        for (int i = 1; i < main_number.size(); ++i) {
            if (main_number[i - 1] < 0) {
                main_number[i] -= 1;
                main_number[i - 1] += BASE;
            }
        }
        while (!main_number.back() && main_number.size() != 1) {
            main_number.pop_back();
        }

        this->digits = main_number;

        return *this;
    }

    bigint operator-(const bigint &other) {
        bigint n(*this);
        n -= other;
        return n;
    }


    bigint operator-(const int& other){
        bigint n(*this);
        bigint oth = other;
        n -= oth;
        return n;
    }

    bigint operator*=(const bigint &other) {
        if(this->digits.size() == 0) return *this;
        if(other.digits.size() == 0) return other;
        vector<int> cur_num(this->digits.size() + other.digits.size());
        fill(cur_num.begin(), cur_num.end(), 0);

        for (int i = 0; i < this->digits.size(); ++i) {
            for (int j = 0; j < other.digits.size(); ++j) {
                cur_num[i + j] += this->digits[i] * other.digits[j];
            }
        }
        for (int i = 1; i < cur_num.size(); ++i) {
            while (cur_num[i - 1] >= BASE) {
                cur_num[i - 1] -= BASE;
                cur_num[i]++;
            }
        }

        int buffer = 0;

        while (cur_num.back() >= BASE) {
            cur_num.back() -= BASE;
            buffer++;
            if (cur_num.back() < BASE && buffer > 0) {
                cur_num.push_back(buffer);
                buffer = 0;
            }
        }

        for (int i = cur_num.size() - 1; !cur_num[i]; --i) {
            if (cur_num.size() == 1) break;
            cur_num.pop_back();
        }

        this->digits = cur_num;
        return *this;
    }

    bigint operator*(const bigint &other) {
        bigint n(*this);
        n *= other;
        return n;
    }

    void operator/=(long long x) {
        for (int i = digits.size() - 1; i > 0; --i) {
            digits[i - 1] += (digits[i] % x) * BASE;
            digits[i] /= x;
        }
        digits[0] /= x;

        for (int i = 0; i < digits.size(); ++i) {
            if (digits[i] == 0) digits.pop_back();
        }
    }

    bigint operator/(long long x) {
        bigint n(*this);
        n /= x;
        return n;
    }

    bigint karatsuba(const bigint &other) {
        if (this->digits.size() < 2 || other.digits.size() < 2)
            return (*this *= other);

        int max_len = max(this->digits.size(), other.digits.size());
        int half = max_len / 2;

        bigint a, b, c, d;

        vector<int> this_right(this->digits.begin(), this->digits.begin() + half);
        vector<int> this_left(this->digits.begin() + half, this->digits.end());

        vector<int> other_right(other.digits.begin(), other.digits.begin() + half);
        vector<int> other_left(other.digits.begin() + half, other.digits.end());

        if (this_right.size() == 0) this_right.push_back(0);
        if (this_left.size() == 0) this_left.push_back(0);
        if (other_right.size() == 0) other_right.push_back(0);
        if (other_left.size() == 0) other_left.push_back(0);

        a = this_left;
        b = this_right;
        c = other_left;
        d = other_right;
        bigint ac = a.karatsuba(c);
        bigint bd = b.karatsuba(d);
        a = this_left;
        b = this_right;
        c = other_left;
        d = other_right;
        bigint ad_plus_bc = (a+b).karatsuba(c+d) - ac - bd;


        ad_plus_bc.digits.insert(ad_plus_bc.digits.begin(), half, 0);
        ac.digits.insert(ac.digits.begin(), 2*half, 0);

        *this = ac  + ad_plus_bc  + bd;
        return *this;
    }


    bigint gcd(bigint other){
        bigint num = *this;
        if (*this == other){
            return *this;
        }
        if (*this > other) return (num-other).gcd(other);
        return num.gcd(other - num);
    }

    bigint mod(bigint& modulo){
        while (*this > modulo){
            *this-=modulo;
        }
        return *this;
    }

    bool fermat(){
        bigint num = *this;
        bigint a = 2, a_res = 2;
        if (num.gcd(a)!=1) return 0;
        for (bigint i = 2; num > i; i += 1) {
            a*=a_res;
        }
        a.mod(num);
        if (a == 1) return 1;
        return 0;
    }

    bool miller(){
//        bigint num = *this;
//        bigint a = 2, a_res = 2;
//        if (num.gcd(a)!=1) return 0;
//
//        num-=1;
//        int two_pow = 0;
//        int non_odd[] = {0, 2, 4, 6, 8};
//        while (true){
//            bool odd = true;
//            for (int i = 0; i < 5; ++i) {
//                if(num.digits[0] == i){
//                    odd = false;
//                    break;
//                }
//            }
//        }
//
//        a.mod(num);
//        if (a == 1) return 1;
//
//        if ((a_res*=a_res) == (num-1)){
//            return 1;
//        }
//
//        return 0;
    }

    bigint aks() {
//        bigint first = *this, second = *this, upd = *this;
//        for (bigint i = 0; i < *this; i += 1) {
//            second *= upd;
//        }
//        first += 1;
//        upd = first;
//        for (bigint i = 0; i < *this; i += 1) {
//            first *= upd;
//        }
//        return first.mod()
    }

};





int main() {
    bigint a = 10;
    bigint b = 13;
    bigint c;
    a.print();
    b.print();
    c.print();

//
//a = b;
//a+=a;
//
//a-=b;
//
//c = a + b;
//b.print();
//a.print();
//c.print();
//
//c*=b;
//c.print();
//c/=53;
//c.print();

//    bigint k, d;
//    k-=d;
//    k.print();
//    c*=a;
//    c.print();
//    (a*b).print();
//    a.karatsuba(b);
//    a.print();

    cout << b.fermat() << endl;

    return 0;
}
