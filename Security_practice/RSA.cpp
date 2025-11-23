#include<bits/stdc++.h>
using namespace std;
pair<long long,pair<long long,long long>> extendedGCD(long long a,long long b){
    if(b==0){
        return {a,{1,0}};
    }
    auto result=extendedGCD(b,a%b);
    long long gcd=result.first;
    long long x1=result.second.first;
    long long y1=result.second.second;
    long long x=y1;
    long long y=x1-(a/b)*y1;
    return {gcd,{x,y}};
}
long long modInverse(long long a,long long m){
    auto result=extendedGCD(a,m);
    long long x=result.second.first;
    return (x%m+m)%m;
}
bool is_prime(long long n){
    if(n<2){
        return false;
    }
    if(n%2==0){
        return n==2LL;
    }
    for(long long i=3LL;1LL*i*i<=n;i+=2LL){
        if(n%i==0){
            return false;
        }
    }
    return true;
}
long long hash_func(string text){
    long long curr_hash=0LL;
    long long hash_value;
    for(auto ch:text){
        hash_value=(curr_hash*193+(ch-'a'))%1000000007LL;
        curr_hash=hash_value;
    }
    return hash_value;
}
long long modmul(long long a, long long b, long long mod) {
    long long res = 0;
    a %= mod;

    while (b > 0) {
        if (b & 1)
            res = (res + a) % mod;

        a = (a + a) % mod;
        b >>= 1;
    }
    return res;
}

long long binexp(long long a, long long b, long long mod) {
    long long ans = 1;
    a %= mod;

    while (b > 0) {
        if (b & 1)
            ans = modmul(ans, a, mod);

        a = modmul(a, a, mod);
        b >>= 1;
    }
    return ans;
}

long long gcd(long long a, long long b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}
int main(){
    long long start=10000001;
    vector<long long>primes;
    int cnt=0;
    for(long long i=start;cnt<2;i++){
        if(is_prime(i)){
            cnt++;
            primes.push_back(i);
        }
    }
    long long n=primes[0]*1LL*primes[1];
    long long  pi_n=(primes[0]-1LL)*1LL*(primes[1]-1LL);
    bool find=false;
    long long e;
    for(long long i=start;!find;i++){
        if(gcd(i,pi_n)==1){
            find =true;
            e=i;
        }
    }
    long long d=modInverse(e,pi_n);
    cout<<d<<" "<<e<<" "<<pi_n<<endl;
    string text="abcdef";
    long long h=hash_func(text);
    cout<<h<<endl;
    long long cipher_hash=binexp(h,e,n);
    cout<<cipher_hash<<endl;
    long long final_hash=binexp(cipher_hash,d,n);
    cout<<final_hash<<endl;
}