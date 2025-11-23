#include<bits/stdc++.h>
using namespace std;

string decrypt(string text, string key) {
    int k = key.size();
    int len = text.size();
    string ans;

    for(int i = 0; i < len; i++) {
        int x = text[i] - 'a';
        int y = key[i % k] - 'a';
        int z= (x - y + 26 ) % 26;
        ans += z + 'a';
    }

    return ans;
}

string encrypt(string text, string key) {
    int k = key.size();
    int len = text.size();
    string ans;

    for(int i = 0; i < len; i++) {
        int x = text[i] - 'a';
        int y = key[i % k] - 'a';
        int z= (x + y ) % 26;
        ans += z + 'a';
    }

    return ans;
}

int main() {
    string text = "GEEKSFORGEEKS", key = "AYUSH";
    // text.to_lower();
    // key.to_lower();
    for(int i = 0; i < text.size(); i++)
        text[i] = tolower(text[i]);

    for(int i = 0; i < key.size(); i++)
        key[i] = tolower(key[i]);

    string cipher = encrypt(text, key);
    cout << cipher << "\n";

    string plain = decrypt(cipher, key);
    cout << plain << "\n";

    return 0;
}