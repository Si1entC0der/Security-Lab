#include<bits/stdc++.h>
using namespace std;

long long h(char ch) {
    if(ch == '.') return 0LL;
    else if(ch == ',') return 1LL;
    else if(ch == '?') return 2LL;
    else if(ch>= 'a' && ch <= 'z') return ch - 'a' + 3LL;
    return ch - '0' + 29LL; 
}

char to_char(long long val) {
    if(val == 0LL) return '.';
    else if(val == 1LL) return ',';
    else if(val == 2LL) return '?';
    else if(val >= 3 and val <= 28) return 'a' + (val - 3LL);
    else if(val >= 29 and val <= 38) return '0' + (val - 29ll);
    return '#'; // invalid
}

long long mod_(long long base, long long exp, long long n) {
    long long res = 1;
    while(exp) {
        if(exp & 1LL) res = (res * base) % n;
        base = (base * base) % n;
        exp >>= 1LL;
    } 
    return res;
} 

long long decrypt(long long cipher, long long d, long long n) {
    return mod_(cipher, d, n);
}

int main() {
    long long n = 39, d = 11, e = 11;
    string plaintext = "ci,d";

    long long p = -1, q = -1;

    for(long long i = 2; i*i <= n; i++) {
        if(n % i == 0) {
            p = i;
            q = n / i;
            break;
        }
    }

    string ciphertext;

    for(auto &it: plaintext) {
        long long hv = h(it);
        cout << "hash : " << hv << "\n";

        long long c = mod_(hv, e, n);
        cout << "Cipher : " << c << "\n";
        
        ciphertext += to_char(c);
    }

    cout << ciphertext << "\n";

    string plain;
    for(auto &it: ciphertext) {
        long long hv = h(it);
        cout << "hash : " << hv << "\n";

        long long c = mod_(hv, e, n);
        cout << "Cipher : " << c << "\n";
        
        plain += to_char(c);
    }

    cout << plain << "\n";
    
    return 0;
}