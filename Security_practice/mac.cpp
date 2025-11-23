#include <bits/stdc++.h>
using namespace std;

void decrypt(string cipher){
   
    for(int shift=0;shift<26;shift++){
    string res="";
    for(char x: cipher){
        char dec=(x-'a'-shift+26)%26+'a';
        res+=dec;
    }
    cout<<"shift:" <<shift<<" "<<res<<endl;
}
}
void printstring(string  s){
    map<char,double>mp;
    for(char c:s){
        mp[c]++;
    }
    for(auto p:mp){
        cout<<p.first<<" "<<(p.second/s.size())*100<<endl;
    }
}

string generateString(map<char,double> table){
    double sum=0;
    for(auto x: table){
        sum+=x.second;
    }
    if(sum<100) table['#']=100-sum;
    int N=10000;
    string s = "";
    for(auto p : table) {   
        int count = round((p.second / 100.0) * N);
        s.append(count, p.first);
    }
    random_shuffle(s.begin(), s.end());
    return s;

}

unsigned long long generateMAC(string messages, string kes){
    unsigned long long mac=0;
    const unsigned long long p= 1315423911ULL;
    string combind= messages+kes;
    for (char c: combind){
        mac=mac*131+(unsigned char)c;
        mac^=p;
    }
    return mac;
}

//long long modpow(long long base , )

int main() {
    //string cipher = "zljbypafhukwypchjfptwvzljvuayhkpjavyfylxbpyltluazavmbsmps";
    //decrypt(cipher);
    // int n;
    // cin >> n;
    // map<char,double> table;
    // for(int i=0;i<n;i++){
    //     char c; double p;
    //     cin >> c >> p;
    //     table[c] = p;
    // }
    // string s= generateString(table);
    // printstring(s);
    
    
    string message = "Hello Abdullah";
    string key = "secret123"; // shared secret key

    // Sender generates MAC
    unsigned long long macValue = generateMAC(message, key);
    cout << "Generated MAC: " << macValue << endl;

    // Receiver verifies MAC
    unsigned long long verifyMAC = generateMAC(message, key);

    if (macValue == verifyMAC) {
        cout << "MAC Verified: Message is authentic" << endl;
    } else {
        cout << "MAC Verification FAILED: Message was altered!" << endl;
    }
    
    
   
    return 0;
}