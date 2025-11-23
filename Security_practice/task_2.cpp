#include <bits/stdc++.h>
using namespace std;

// Convert hex → 4-bit binary string
string hexToBin(char c) {
    int x = (c >= '0' && c <= '9') ? c - '0' : 10 + (c - 'a');
    string s = "";
    for (int i = 3; i >= 0; i--)
        s += ((x >> i) & 1) ? '1' : '0';
    return s;
}

// Convert 4 bits → hex char
char bin4ToHex(string b) {
    int x = 0;
    for (char c : b) x = x * 2 + (c - '0');
    if (x < 10) return '0' + x;
    return 'a' + (x - 10);
}

int main() {

    // Correct S-box
    string S[4][4] = {
        {"0011","1000","1111","0001"},
        {"1010","0110","0101","1011"},
        {"1110","1101","0100","0010"},
        {"0111","0000","1001","1100"}   // corrected: 1001
    };

    // Build inverse s-box (cipher → plain)
    map<string,string> invS;

    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            string in = "";
            in += char('0' + (i/2));
            in += char('0' + (i%2));
            in += char('0' + (j/2));
            in += char('0' + (j%2));
            invS[S[i][j]] = in;
        }
    }

    string ct;
    cout << "Enter ciphertext (hex): ";
    cin >> ct;
    int n=ct.size();
    if(ct[n-1]>='1'&&ct[n-1]<='7'){
        int pad=ct[n-1]-'0';
        bool valid=true;
        for(int i=0;i<pad;i++){
            if(ct[n-1-i]!=ct[n-1]){
                valid=false;
                break;
            }
        }
        if(valid){
            ct.erase(n-pad,pad);
        }
    }
    string pt = "";

    for(char c : ct) {
        string bin = hexToBin(c);

        // lookup in inverse sbox
        if(invS.find(bin) == invS.end()) {
            cout << "Error: S-box does not contain " << bin << endl;
            return 0;
        }

        string mapped = invS[bin];

        string hi = mapped.substr(0,2);
        string lo = mapped.substr(2,2);

        pt += bin4ToHex(hi + lo);
    }

    cout << "Plaintext: " << pt << endl;
    return 0;
}
