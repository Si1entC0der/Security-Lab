#include <bits/stdc++.h>
using namespace std;

// ---------- FIXED S-BOX PLACEHOLDER ----------
string SBOX[16] = {
    "0011","0100","1111","0001",
    "1010","0110","0101","1011",
    "1110","1101","1000","0010",
    "0111","0000","1001","1100"
};

// ---------- AUTOMATICALLY GENERATED INVERSE ----------
string SBOX_INV[16];

int bin4_to_int(const string &b) {
    return ((b[0]-'0') << 3) |
           ((b[1]-'0') << 2) |
           ((b[2]-'0') << 1) |
           (b[3]-'0');
}

void build_inverse_sbox() {
    for (int i = 0; i < 16; i++) {
        int val = bin4_to_int(SBOX[i]);
        SBOX_INV[val] = bitset<4>(i).to_string();
    }
}

string decrypt_block(const string& input) {
    string output = "";

    for (char c : input) {
        int hex_val = stoi(string(1, c), nullptr, 16);
        string bin = SBOX_INV[hex_val];
        int plain = bin4_to_int(bin);
        output.push_back("0123456789abcdef"[plain]);
    }

    return output;
}

int main() {
    build_inverse_sbox();

    string input;
    cin >> input;

    int lastHex = stoi(input.substr(input.length() - 1), nullptr, 16);

    if (1 <= lastHex && lastHex < 8) {
        bool ok = true;
        for (int i = input.length() - 2; i >= input.length() - lastHex; i--) {
            if (input[i] != input[i + 1]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            input = input.substr(0, input.length() - lastHex);
        }
    }

    cout << decrypt_block(input) << endl;
    return 0;
}