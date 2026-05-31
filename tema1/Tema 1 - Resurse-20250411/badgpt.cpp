#include <iostream>
#include <fstream>
#include <string>
#define MOD 1000000007
using namespace std;

struct Matrix {
    long long a, b, c, d;
    Matrix(long long a_, long long b_, long long c_, long long d_) {
        a = a_;
        b = b_;
        c = c_;
        d = d_;
    }
};

// inmultirea matricelor modulo MOD
Matrix mul(Matrix m1, Matrix m2) {
    return Matrix(
        (m1.a * m2.a % MOD + m1.b * m2.c % MOD),
        (m1.a * m2.b % MOD + m1.b * m2.d % MOD),
        (m1.c * m2.a % MOD + m1.d * m2.c % MOD),
        (m1.c * m2.b % MOD + m1.d * m2.d % MOD));
}

// functia de exponentiere rapida pentru matrici
Matrix power(Matrix base, long long exp) {
    Matrix result(1, 0, 0, 1);
    while (exp) {
        if (exp % 2) result = mul(result, base);
        base = mul(base, base);
        exp /= 2;
    }
    return result;
}

// fibonacci in log(n)
long long fibonacci(long long n) {
    if (n == 0) return 1;
    Matrix base(1, 1, 1, 0);
    Matrix res = power(base, n);
    return res.a;
}



int main() {
    ifstream fin("badgpt.in");
    ofstream fout("badgpt.out");

    string list;
    fin >> list;

    long long result = 1;
    int i = 0;
    while (list[i]) {
        if (list[i] == 'n' || list[i] == 'u') {
            i++;
            long long nr = 0;
            while (i < list.size() && isdigit(list[i])) {
                nr = nr * 10 + (list[i] - '0');
                i++;
            }
            long long append = fibonacci(nr);
            result *= append;
            result %= MOD;
        } else {
            i++;
            while (i < list.size() && isdigit(list[i])) {
                i++;
            }
        }
    }

    fout << result;
    return 0;
}
