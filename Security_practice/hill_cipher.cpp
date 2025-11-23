#include<bits/stdc++.h>
using namespace std;
int mod = 26;
pair<long long, pair<long long, long long>> extendedGCD(long long a, long long b) {
    if (b == 0) {
        return {a, {1, 0}};
    }
    auto result = extendedGCD(b, a % b);
    long long gcd = result.first;
    long long x1 = result.second.first;
    long long y1 = result.second.second;

    long long x = y1;
    long long y = x1 - (a / b) * y1;

    return {gcd, {x, y}};
}

long long modInv(long long a, long long m) {
    auto result = extendedGCD(a, m);
    long long gcd = result.first;

    if (gcd != 1) return -1;

    long long x = result.second.first;
    return (x % m + m) % m;   
}

vector<vector<int>> inverseMatrixGauss(vector<vector<int>> A) {
    int n = 4;
    vector<vector<int>> aug(n, vector<int>(2*n));
    for (int i=0;i<n;i++) {
        for (int j=0;j<n;j++) aug[i][j] = (A[i][j] % mod + mod) % mod;
        for (int j=n;j<2*n;j++) aug[i][j] = (i == j-n) ? 1 : 0;
    }

    for (int col=0; col<n; col++) {
        int pivotRow = -1;
        for (int r = col; r < n; r++) {
            int val = aug[r][col];
            if (val != 0 && modInv(val,mod) != -1) { pivotRow = r; break; }
        }
        if (pivotRow == -1) {
            cerr << "Matrix not invertible modulo 26!\n";
            exit(0);
        }
        if (pivotRow != col) swap(aug[pivotRow], aug[col]);

        int inv = modInv(aug[col][col],mod);

        for (int j=0;j<2*n;j++) aug[col][j] = (aug[col][j] * inv) % mod;

        for (int r=0;r<n;r++) {
            if (r==col) continue;
            int factor = aug[r][col];
            if (factor == 0) continue;
            for (int j=0;j<2*n;j++) {
                aug[r][j] = (aug[r][j] - factor * aug[col][j]) % mod;
                if (aug[r][j] < 0) aug[r][j] += mod;
            }
        }
    }

    vector<vector<int>> inv(n, vector<int>(n));
    for (int i=0;i<n;i++) for (int j=0;j<n;j++) inv[i][j] = aug[i][j+n];
    return inv;
}
vector<int> encrypt(vector<int>block,vector<vector<int>>key){
    vector<int>cipherblock(4,0);
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            cipherblock[i]+=(key[i][j]*block[j]);
        }
        cipherblock[i]%=26;
    }
    return cipherblock;
}
int main(){
    string plaintext;
    cin>>plaintext;
    vector<vector<int>>key(4,vector<int>(4));
    for(int i=0;i<4;i++){
        for(int j=0;j<4;j++){
            cin>>key[i][j];
        }
    }
    string ciphertext="";
    for(int i=0;i<plaintext.size();i+=4){
        vector<int>block(4);
        for(int j=0;j<4;j++){
            block[j]=plaintext[i+j]-'a';
        }
        vector<int>cipherblock=encrypt(block,key);
        for(int j=0;j<4;j++){
            ciphertext+=cipherblock[j]+'a';
        }
    }
    cout<<ciphertext<<endl;
    vector<vector<int>>invkey=inverseMatrixGauss(key);
    string text="";
    for(int i=0;i<ciphertext.size();i+=4){
        vector<int>block(4);
        for(int j=0;j<4;j++){
            block[j]=ciphertext[i+j]-'a';
        }
        vector<int>cipherblock=encrypt(block,invkey);
        for(int j=0;j<4;j++){
            text+=cipherblock[j]+'a';
        }
    }
    cout<<text<<endl;
}