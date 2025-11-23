#include<bits/stdc++.h>
using namespace std;

string decrypt_(string s, int i) {
    string res;
    for(auto &it: s) {
        char ch = (it - 'a' - i + 26) % 26 + 'a';
        res += ch;
    }
    return res;=
}

int main() {
    string s = "zljbypafhukwypchjfptwvzljvuayhkpjavyfylxbpyltluazavmbsmps";

    for(int i = 1; i < 26; i++) 
        cout << "Shift " << i << ": " << decrypt_(s, i) << "\n";


    return 0;
}