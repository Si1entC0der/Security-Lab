#include<bits/stdc++.h>
using namespace std;

int main() {
    unordered_map<char,double> mp = {
        {'p', 3},
        {'q', 5.5},
        {'x', 7},
        {'z', 0.55},
        {'a', 20},
        {'e', 25}
    };

    double cnt = 0;
    for(auto &it: mp) 
        it.second *= 100, cnt += it.second;

    string s;
    for(auto &it: mp) {
        s.append(int(it.second), it.first);
    }

    s.append(10000-cnt, '#');

    unordered_map<char,int> freq;

    cout << s << "\n";

    for(auto &it: s) 
        freq[it]++;
    
    for(auto &it: freq)
        cout << it.first << " " << it.second / 100.0 << "%\n";


    return 0;
}