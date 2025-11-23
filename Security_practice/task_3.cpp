#include <bits/stdc++.h>
using namespace std;

void printFreq(const string &s) {
    map<char,double> freq;
    for(char c : s) freq[c]++;
    for(auto &p : freq)
        cout << p.first << " -> " 
             << fixed << setprecision(2) 
             << (p.second / s.size()) * 100 << "%\n";
}

string generateString(map<char,double> table) {
    double total = 0;
    for(auto &p : table) total += p.second;
    cout<<total<<endl;
    if(total < 10000) table['#'] = 10000 - total;

    string s = "";
    for(auto &p : table) {
        int count = p.second;
        s.append(count, p.first);
    }
    random_shuffle(s.begin(), s.end());
    return s;
}

int main() {
    int n;
    cin >> n;
    map<char,double> table;
    for(int i=0;i<n;i++){
        char c; double p;
        cin >> c >> p;
        table[c] = p*100;
    }
    string s = generateString(table);
    cout << s << "\n\n";
    printFreq(s);
}