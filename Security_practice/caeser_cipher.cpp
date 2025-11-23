#include<bits/stdc++.h>
using namespace std;
int main(){
    string ciphertext="zljbypafhukwypchjfptwvzljvuayhkpjavyfylxbpyltluazavmbsmps";
    for(int i=0;i<26;i++){
        string decrypted="";
        for(auto ch:ciphertext){
            char dec_ch=((ch-'a')-i+26)%26+'a';
            decrypted+=dec_ch;
        }
        cout<<"Shift "<<i<<": "<<decrypted<<endl;
    }
}