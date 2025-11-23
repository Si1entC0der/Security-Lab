#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// ---------- Helpers ----------

// Keep result in range [0, 25]
int mod26(int x) {
    x %= 26;
    if (x < 0) x += 26;
    return x;
}

// Find modular inverse of a mod 26, i.e., a * x ≡ 1 (mod 26)
// Brute-force since 26 is small
int modInverse26(int a) {
    a = mod26(a);
    for (int x = 1; x < 26; ++x) {
        if (mod26(a * x) == 1) return x;
    }
    return -1; // no inverse
}

// Convert A–Z ↔ 0–25
int charToNum(char c) {
    return toupper(c) - 'A';
}

char numToChar(int n) {
    return char('A' + mod26(n));
}

// Clean text: keep only letters, make uppercase
string cleanText(const string &s) {
    string r;
    for (char c : s) {
        if (isalpha((unsigned char)c)) {
            r.push_back(toupper(c));
        }
    }
    return r;
}

// ---------- Hill cipher core (2×2) ----------

// Encrypt with 2x2 key matrix K = [ [a,b], [c,d] ]
string hillEncrypt(const string &plain, int a, int b, int c, int d) {
    string p = cleanText(plain);
    // pad if odd length
    if (p.size() % 2 == 1) p.push_back('X');

    string cipher;
    cipher.reserve(p.size());

    for (size_t i = 0; i < p.size(); i += 2) {
        int p1 = charToNum(p[i]);
        int p2 = charToNum(p[i+1]);

        int c1 = mod26(a * p1 + b * p2);
        int c2 = mod26(c * p1 + d * p2);

        cipher.push_back(numToChar(c1));
        cipher.push_back(numToChar(c2));
    }
    return cipher;
}

// Decrypt with 2x2 key matrix K by using its inverse modulo 26
string hillDecrypt(const string &cipher, int a, int b, int c, int d) {
    string ctext = cleanText(cipher);
    if (ctext.size() % 2 == 1) {
        // Cipher of odd length is suspicious, but we can ignore or pad
        ctext.push_back('X');
    }

    // Compute inverse matrix of K modulo 26
    int det = mod26(a * d - b * c);
    int detInv = modInverse26(det);
    if (detInv == -1) {
        cerr << "Key matrix not invertible modulo 26!\n";
        return "";
    }

    // Inverse of 2x2: 1/det * [ d  -b
    //                           -c  a ]
    int a2 = mod26(detInv * d);
    int b2 = mod26(detInv * (-b));
    int c2 = mod26(detInv * (-c));
    int d2 = mod26(detInv * a);

    string plain;
    plain.reserve(ctext.size());

    for (size_t i = 0; i < ctext.size(); i += 2) {
        int c1 = charToNum(ctext[i]);
        int c2n = charToNum(ctext[i+1]);

        int p1 = mod26(a2 * c1 + b2 * c2n);
        int p2 = mod26(c2 * c1 + d2 * c2n);

        plain.push_back(numToChar(p1));
        plain.push_back(numToChar(p2));
    }
    return plain;
}

// ---------- Demo main ----------

int main() {
    // Fixed 2x2 key: |3 3|
    //                |2 5|
    int a = 3, b = 3, c = 2, d = 5;

    string plaintext;
    cout << "Enter plaintext: ";
    getline(cin, plaintext);

    string cipher = hillEncrypt(plaintext, a, b, c, d);
    cout << "Ciphertext: " << cipher << "\n";

    string decrypted = hillDecrypt(cipher, a, b, c, d);
    cout << "Decrypted:  " << decrypted << "\n";

    return 0;
}