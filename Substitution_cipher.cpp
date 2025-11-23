#include<bits/stdc++.h>
using namespace std; 

int main() {
    string s = "cz uczsdj qv lcf day vjqyq vdos ws kwz icwavgo ygsm sq zcm fqqy-lmd sq skd fgdzsz. jguqgjz qv zsjcafd dedasz kcy lm aqn zijdcy coo qedj skd vwdoy, lgs vjqyq nqgoy qaom zcm aq yqgls dedjmskwaf nwoo ld todcjdy gi wa skd uqjawaf. clqgs uwyawfks tcjjwcfdz tcud vqj skd wuiqjscas vqox. qad lm qad skdm jqoody cncm, vwoody nwsk vgoo lgs edjm gazcswzvwdy kqllwsz. fcjydadjz tcud lm cjjcafdudas, cay jduqedy wa nkddo-lcjjqnz skqzd skcs kcy wacyedjsdasom jducwady ldkway. awfks zoqnom";

    // string s;
    // getline(cin,s);

    map<char,int> mp;


    for(auto &it: s) 
        if(isalpha(it))
            mp[it]++;

    vector<pair<char,int>> v(mp.begin(),mp.end());

    sort(v.begin(), v.end(), [](auto &a, auto &b){
        return a.second > b.second;
    });

    for(auto &it: v)
        cout << it.first << " " << it.second << "\n";

    return 0;
}


/*
cz uczsdj qv lcf day vjqyq vdos ws kwz icwavgo ygsm sq zcm fqqy-lmd sq skd fgdzsz. jguqgjz qv zsjcafd dedasz kcy lm aqn zijdcy coo qedj skd vwdoy, lgs vjqyq nqgoy qaom zcm aq yqgls dedjmskwaf nwoo ld todcjdy gi wa skd uqjawaf. clqgs uwyawfks tcjjwcfdz tcud vqj skd wuiqjscas vqox. qad lm qad skdm jqoody cncm, vwoody nwsk vgoo lgs edjm gazcswzvwdy kqllwsz. fcjydadjz tcud lm cjjcafdudas, cay jduqedy wa nkddo-lcjjqnz skqzd skcs kcy wacyedjsdasom jducwady ldkway. awfks zoqnom 
*/


