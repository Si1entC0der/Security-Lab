#include<bits/stdc++.h>
using namespace std;
string encrypt(string text,string key){
    string cipher="";
    int k=key.size();
    for(int i=0;i<text.size();i++){
        int x=text[i]-'a';
        int y=key[i%k]-'a';
        cipher+=(x+y)%26+'a';
    }
    return cipher;
}
string decrypt(string cipher,string key){
    string text="";
    int k=key.size();
    for(int i=0;i<cipher.size();i++){
        int x=cipher[i]-'a';
        int y=key[i%k]-'a';
        text+=(x-y+26)%26+'a';
    }
    return text;
}
int main(){
    string text,key;
    cin>>text>>key;
    string cipher=encrypt(text,key);
    cout<<decrypt(cipher,key);
}