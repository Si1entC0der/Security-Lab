// // #include<bits/stdc++.h>
// // using namespace std;

// // int main() {
// //     vector<string> v = {
// //         "0011","0100","1111","0001","1010","0110","0101","1011","1110","1101","0100","0010","0111","0000","1001","1100"
// //     };

// //     string s = "cc4f13463db7c522";
// //     int len = s.size(), cnt = 0;

// //     for(int i = len - 1; i >= 0; i--) 
// //         if(s[i] == s[len-1]) 
// //             cnt++;
// //         else break; 

// //     if(cnt > 1 && cnt == (s[len-1] - '0')) s = s.substr(0, len - cnt);
    
// //     unordered_map<char, string> mp = {
// //         {'0', "0000"},
// //         {'1', "0001"},
// //         {'2', "0010"},
// //         {'3', "0011"},
// //         {'4', "0100"},
// //         {'5', "0101"},
// //         {'6', "0110"},
// //         {'7', "0111"},
// //         {'8', "1000"},
// //         {'9', "1001"},
// //         {'a', "1010"},
// //         {'b', "1011"},
// //         {'c', "1100"},
// //         {'d', "1101"},
// //         {'e', "1110"},
// //         {'f', "1111"}
// //     };


// //     unordered_map<int, char> mpp = {
// //         {0 , '0'},
// //         {1 , '1'},
// //         {2 , '2'},
// //         {3 , '3'},
// //         {4 , '4'},
// //         {5 , '5'},
// //         {6 , '6'},
// //         {7 , '7'},
// //         {8 , '8'},
// //         {9 , '9'},
// //         {10 , 'a'},
// //         {11 , 'b'},
// //         {12 , 'c'},
// //         {13 , 'd'},
// //         {14 , 'e'},
// //         {15 , 'f'}
// //     };

// //     string ans;
    
// //     for(auto &it: s) {
// //         auto itt = find(v.begin(),v.end(), mp[it]);
// //         int ind = itt - v.begin() + 1;

// //         ans += mpp[ind];
// //     }

// //     cout << ans << "\n";

// //     return 0;
// // }

// // /*
// // output:
// // 2341261a8d7
// // */


// #include<bits/stdc++.h>
// using namespace std;

// int main() {

//     // Original S-box (row-wise)
//     vector<string> v = {
//         "0011","1000","1111","0001",
//         "1010","0110","0101","1011",
//         "1110","1101","0100","0010",
//         "0111","0000","1009","1100"
//     };

//     // Build inverse map
//     unordered_map<string,string> inv;

//     for(int i=0;i<16;i++){
//         int r = i / 4;
//         int c = i % 4;

//         // 4-bit plaintext is row bits + col bits
//         string plain =
//             string("") + 
//             char('0' + (r/2)) +
//             char('0' + (r%2)) +
//             char('0' + (c/2)) +
//             char('0' + (c%2));

//         inv[v[i]] = plain;
//     }

//     // Hex → binary
//     unordered_map<char,string> mp = {
//         {'0',"0000"},{'1',"0001"},{'2',"0010"},{'3',"0011"},
//         {'4',"0100"},{'5',"0101"},{'6',"0110"},{'7',"0111"},
//         {'8',"1000"},{'9',"1001"},{'a',"1010"},{'b',"1011"},
//         {'c',"1100"},{'d',"1101"},{'e',"1110"},{'f',"1111"}
//     };

//     // Binary → hex
//     unordered_map<string,char> mp2 = {
//         {"0000",'0'}, {"0001",'1'}, {"0010",'2'}, {"0011",'3'},
//         {"0100",'4'}, {"0101",'5'}, {"0110",'6'}, {"0111",'7'},
//         {"1000",'8'}, {"1001",'9'}, {"1010",'a'}, {"1011",'b'},
//         {"1100",'c'}, {"1101",'d'}, {"1110",'e'}, {"1111",'f'}
//     };

//     string s = "cc4f13463db7c522";
//     string ans = "";

//     for(char ch : s) {
//         string bin = mp[ch];      // hex → 4-bit binary
//         string plainBin = inv[bin]; // inverse S-box
//         ans += mp2[plainBin];     // binary → hex
//     }

//     cout << ans << endl;
// }


// // cc4f13463db7c522   

#include <bits/stdc++.h>
using namespace std;

int main() {
    // row-major S-box (same as your correct code)
    vector<string> v = {
        "0011","1000","1111","0001",
        "1010","0110","0101","1011",
        "1110","1101","0100","0010",
        "0111","0000","1001","1100"
    };

    // Build inverse map: cipher_4bits -> plaintext_4bits
    unordered_map<string,string> inv;
    for (int idx = 0; idx < 16; ++idx) {
        int row = idx / 4;    // 0..3
        int col = idx % 4;    // 0..3
        string plain = "";
        plain += char('0' + (row / 2));  // row high bit
        plain += char('0' + (row % 2));  // row low bit
        plain += char('0' + (col / 2));  // col high bit
        plain += char('0' + (col % 2));  // col low bit
        inv[v[idx]] = plain;
    }

    // hex -> 4-bit binary
    unordered_map<char,string> hex2bin = {
        {'0',"0000"},{'1',"0001"},{'2',"0010"},{'3',"0011"},
        {'4',"0100"},{'5',"0101"},{'6',"0110"},{'7',"0111"},
        {'8',"1000"},{'9',"1001"},{'a',"1010"},{'b',"1011"},
        {'c',"1100"},{'d',"1101"},{'e',"1110"},{'f',"1111"}
    };

    // 4-bit binary -> hex
    unordered_map<string,char> bin2hex;
    for (auto &p : hex2bin) bin2hex[p.second] = p.first;

    // input (example or read from user)
    string s;
    cout << "Enter ciphertext (hex): ";
    if (!(cin >> s)) return 0;

    // normalize to lowercase
    for (char &ch : s) ch = tolower((unsigned char)ch);

    // ---- padding removal (PKCS-like, last hex digit = pad length 1..7) ----
    int n = s.size();
    if (n > 0 && s[n-1] >= '1' && s[n-1] <= '7') {
        int pad = s[n-1] - '0';
        bool valid = true;
        if (pad <= n) {
            for (int i = 0; i < pad; ++i) {
                if (s[n-1-i] != s[n-1]) { valid = false; break; }
            }
            if (valid) s.erase(n - pad, pad); // remove padding
        }
    }
    // ---------------------------------------------------------------------

    string ans = "";
    for (char ch : s) {
        // validate hex char
        if (hex2bin.find(ch) == hex2bin.end()) {
            cerr << "Invalid hex character: " << ch << "\n";
            return 0;
        }
        string cipherBits = hex2bin[ch];

        // lookup inverse S-box
        if (inv.find(cipherBits) == inv.end()) {
            cerr << "S-box inverse missing for: " << cipherBits << "\n";
            return 0;
        }
        string plainBits = inv[cipherBits];

        // convert plain 4-bits back to hex
        if (bin2hex.find(plainBits) == bin2hex.end()) {
            cerr << "Binary->hex missing for: " << plainBits << "\n";
            return 0;
        }
        ans.push_back(bin2hex[plainBits]);
    }

    cout << "Plaintext: " << ans << "\n";
    return 0;
}
