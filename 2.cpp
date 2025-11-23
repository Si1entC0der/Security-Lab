#include <bits/stdc++.h>
using namespace std;

int main() {
    string cipher;
    cout << "Enter cipher text (single line, use _ instead of newline if multiline):\n";
    getline(cin, cipher);

    map<char, int> freq;
    int total = 0;

    for (char c : cipher) {
        if (isalpha(c)) {
            freq[tolower(c)]++;
            total++;
        }
    }

    vector<pair<char,int>> v(freq.begin(), freq.end());
    sort(v.begin(), v.end(), [](auto &a, auto &b){
        return a.second > b.second;
    });

    cout << "\nLetter Frequency Analysis:\n";
    for (auto &p : v) {
        cout << p.first << " : " << p.second << " (" 
             << fixed << setprecision(2) << (p.second * 100.0 / total) << "%)\n";
    }

    // Example mapping section (user manually updates)
    map<char,char> key; // cipher -> real letter mapping
    cout << "\nEnter mapping pairs like a=e (type 0 to stop):\n";
    while (true) {
        string s;
        cin >> s;
        if (s == "0") break;
        if (s.size()==3 && s[1]=='=') key[s[0]] = s[2];
    }

    cout << "\nDecrypted Output (approx based on mapping):\n";
    for (char c : cipher) {
        char x = tolower(c);
        if (key.count(x)) cout << (isupper(c) ? char(toupper(key[x])) : key[x]);
        else cout << c;
    }
    cout << "\n";
}
 