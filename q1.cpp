// #include <bits/stdc++.h>
// using namespace std;

// int main()
// {
//     unordered_map<char, int> mp = {
//         {'1', 1},
//         {'2', 2},
//         {'3', 3},
//         {'4', 4},
//         {'5', 5},
//         {'6', 6},
//         {'7', 7},
//         {'8', 8},
//         {'9', 9},
//         {'a', 10},
//         {'b', 11},
//         {'c', 12},
//         {'d', 13},
//         {'e', 14},
//         {'f', 15},
//     };

//     // unordered_map<int, char> mpp = {
//     //     {1, '1'},
//     //     {2, '2'},
//     //     {3, '3'},
//     //     {4, '4'},
//     //     {5, '5'},
//     //     {6, '6'},
//     //     {7, '7'},
//     //     {8, '8'},
//     //     {9, '9'},
//     //     {10, 'a'},
//     //     {11, 'b'},
//     //     {12, 'c'},
//     //     {13, 'd'},
//     //     {14, 'e'},
//     //     {15, 'f'},
//     // };

//     string cipher = "cc4f13d63db7c5", plain = "f328c429ab42da", ans = "";

//     int len = cipher.size();
//     vector<int> res;
//     for (int i = 0; i < len; i++) {
//         // ans += mpp[mp[cipher[i]] - mp[plain[i]] % 16];
//         int x = (mp[cipher[i]] - mp[plain[i]] + 16) % 16;
//         res.push_back(x);
//     }

//     for(auto &it: res) cout << it << " ";

//     return 0;
// }

// /*
// cc4f13d63db7c5
// f328c429ab42da
// */



// #include <iostream>
// #include <string>
// #include <vector>
// #include <algorithm>
// using namespace std;

// // Convert hex character to integer
// int hexCharToInt(char c) {
//     if (c >= '0' && c <= '9') return c - '0';
//     if (c >= 'a' && c <= 'f') return c - 'a' + 10;
//     return -1;
// }

// // Convert integer to hex character
// char intToHexChar(int val) {
//     if (val >= 0 && val <= 9) return '0' + val;
//     if (val >= 10 && val <= 15) return 'a' + (val - 10);
//     return '0';
// }

// // Convert hex string to integer vector
// vector<int> hexStringToIntVector(const string& hexStr) {
//     vector<int> result;
//     for (char c : hexStr) {
//         result.push_back(hexCharToInt(c));
//     }
//     return result;
// }

// int main() {
//     string plaintext, ciphertext;
//     cout << "Enter plaintext: ";
//     cin >> plaintext;
//     cout << "Enter ciphertext: ";
//     cin >> ciphertext;
    
//     vector<int> plain = hexStringToIntVector(plaintext);
//     vector<int> cipher = hexStringToIntVector(ciphertext);
    
//     int len = plain.size();
    
//     // Try each possible block size from 1 to 8
//     for (int blockSize = 1; blockSize <= 8; blockSize++) {
//         if (len % blockSize != 0) continue; // Block size must divide length evenly
        
//         vector<int> key(blockSize);
//         bool isValid = true;
        
//         // Calculate key for first block
//         for (int i = 0; i < blockSize; i++) {
//             key[i] = (cipher[i] - plain[i] + 16) % 16;
//         }
        
//         // Verify this key works for all blocks
//         for (int pos = 0; pos < len; pos++) {
//             int blockPos = pos % blockSize;
//             int expectedCipher = (plain[pos] + key[blockPos]) % 16;
//             if (expectedCipher != cipher[pos]) {
//                 isValid = false;
//                 break;
//             }
//         }
        
//         if (isValid) {
//             cout << blockSize << ", {";
//             for (int i = 0; i < blockSize; i++) {
//                 if (i > 0) cout << ", ";
//                 cout << key[i];
//             }
//             cout << "}" << endl;
//             return 0;
//         }
//     }
    
//     cout << "No valid block size found!" << endl;
//     return 0;
// }



#include <bits/stdc++.h>
using namespace std;

int main() {
    // Map hex characters to integers
    unordered_map<char, int> mp = {
        {'1',1},{'2',2},{'3',3},{'4',4},{'5',5},
        {'6',6},{'7',7},{'8',8},{'9',9},
        {'a',10},{'b',11},{'c',12},{'d',13},{'e',14},{'f',15}
    };

    string cipher = "cc4f13d63db7c5";
    string plain  = "f328c429ab42da";
    int len = cipher.size();
    vector<int> res;

    // Compute difference modulo 16
    for (int i = 0; i < len; i++) {
        int x = (mp[cipher[i]] - mp[plain[i]] + 16) % 16;
        res.push_back(x);
    }

    // Find the smallest repeating block
    vector<int> block;
    int n = res.size();
    for (int size = 1; size <= n; size++) {
        if (n % size != 0) continue; // block size must divide total length
        bool ok = true;
        for (int i = 0; i < n; i++) {
            if (res[i] != res[i % size]) {
                ok = false;
                break;
            }
        }
        if (ok) {
            block.assign(res.begin(), res.begin() + size);
            break; // smallest block found
        }
    }

    // Print number of blocks and block keys
    cout << "block: " << res.size() / block.size() << endl;
    cout << "keys: ";
    for (int x : block) cout << x << " ";
    cout << endl;

    return 0;
}
