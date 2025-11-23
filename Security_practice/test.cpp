#include <bits/stdc++.h>
using namespace std;

int mod = 26;
pair<long long, pair<long long, long long>> extendedGCD(long long a, long long b) {
    if (b == 0) {
        return {a, {1, 0}};
    }
    auto result = extendedGCD(b, a % b);
    long long gcd = result.first;
    long long x1 = result.second.first;
    long long y1 = result.second.second;

    long long x = y1;
    long long y = x1 - (a / b) * y1;

    return {gcd, {x, y}};
}

long long modInv(long long a, long long m) {
    auto result = extendedGCD(a, m);
    long long gcd = result.first;

    // No inverse exists if gcd != 1
    if (gcd != 1) return -1;

    long long x = result.second.first;
    return (x % m + m) % m;   // ensure positive
}

int main() {
    cout<<modInv(3,26)<<endl;
}

