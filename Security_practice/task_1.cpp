#include<bits/stdc++.h>
using namespace std;
int hexi(char ch){
    if(ch>='0'&&ch<='9'){
        return ch-'0';
    }
    return ch-'a'+10;
}
int main(){
    string plaintext,ciphertext;
    cin>>ciphertext>>plaintext;
    int n=ciphertext.size();
    for(int i=1;i<=8;i++){
        if((n%i)!=0){
            continue;
        }
        bool possible =true;
        vector<int>key(i);
        for(int j=0;j<i;j++){
            int c=hexi(ciphertext[j]);
            int p=hexi(plaintext[j]);
            key[j]=(c-p+16)%16;
        }
        for(int j=0;j<n;j++){
            int c=hexi(ciphertext[j]);
            int expect=(c-key[j%i]+16)%16;
            if(hexi(plaintext[j])!=expect){
                possible=false;
                break;
            }           
        }
        if(possible){
            cout<<i<<",  {";
            for(int j=0;j<i;j++){
                cout<<key[j]<<(j==i-1?' ':',');
            }
            cout<<'}'<<endl;
            break;
        }
    }
}