#include<bits/stdc++.h>
using namespace std;
long long h(char ch){
    if(ch=='.'){
        return 0LL;
    }
    else if(ch==','){
        return 1LL;
    }
    else if(ch=='?'){
        return 2LL;
    }
    else if(ch>='a'&&ch<='z'){
        return ch-'a'+3LL;
    }
    return ch-'0'+29LL;
}
char to_char(long long val){
    if(val==0LL){
        return '.';
    }
    else if(val==1LL){
        return ',';
    }
    else if(val==2LL){
        return '?';
    }
    else if(val>=3LL&&val<=28LL){
        return (char)(val-3LL+'a');
    }
    return (char)(val-29LL+'0');
}
long long encrypt(long long msg,long long e,long long n){
    long long result=1LL;
    while(e>0LL){
        if(e&1LL){
            result=(result*msg)%n;
        }
        msg=(msg*msg)%n;
        e>>=1LL;
    }
    return result;
}
int main(){
    long long n,e,d;
    cin>>n>>e>>d;
    long long p=-1,q=-1;
    for(long long i=2;i*i<=n;i++){
        if(n%i==0){
            p=i;
            q=n/i;
        }
    }
    cout<<p<<" "<<q<<endl;
    long long pi_n=(p-1)*(q-1);
    string plaintext;
    cin>>plaintext;
    string ciphertext="";
    for(char ch:plaintext){
        long long hash=h(ch);
        cout<<hash<<endl;
        long long cipher=encrypt(hash,e,n);
        cout<<cipher<<endl;
        ciphertext+=to_char(cipher);
    }
    cout<<ciphertext<<endl;
}