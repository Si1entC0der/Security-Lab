#include<bits/stdc++.h>
using namespace std;
int main(){
    map<char,int>freq;
    map<int,char>freq1;
    map<char,char>replace={{'a','s'},{'b','b'},{'c','c'},{'d','d'},{'e','e'},{'f','f'},
                           {'g','g'},{'h','h'},{'i','i'},{'j','j'},{'k','k'},{'l','l'},
                           {'m','t'},{'n','n'},{'o','i'},{'p','p'},{'q','q'},{'r','r'},
                           {'s','s'},{'t','t'},{'u','n'},{'v','v'},{'w','a'},{'x','x'},
                           {'y','y'},{'z','d'}};
    string text="cej amxziu, gobxm om zbz uij kiqhmj wfwqdx'a gwqubuh, zbz uij jobul ik bj gbjo wud hqmwj zmhqmm ik niunmujqwjbiu. oba kiqjbmjo cbqjozwd nwfm wuz gmuj--gbjo jom eaewx vadnoixihbnwx cxig. kiqjd! om gwa uij dieuh wud xiuhmq. xbkm ui xiuhmq ajqmjnomz cmkiqm obf wa w ywaj eunowqjmz kbmxz, bja oiqbpiu xiaj bu jom zbajwunm. om owz cmmu iu jqwujiq kiq mbhoj dmwqa wuz jom jbfm owz vwaamz tebnlxd. wuijomq mbhoj dmwqa wuz om giexz cm umwqxd kbkjd. ixz whm giexz cm xiifbuh. wuz om owz uij mymu fwzm w zmnmuj cmhbuubuh bu vadnoiobajiqd! dehi wfwqdx avilm cqbhojxd ik xwga wuz giqlmz iej oba mtewjbiua cd fwlbuh zwqbuh waaefvjbiua cwamz iu bujebjbiu. cej oig niexz ium viaabcxd jmaj joiam waaefvjbiua? vadnoiobajiqd gwa uij dmj wu msvmqbfmujwx anbmunm. jom nifvxmjm ajezd ik vadnoiobajiqd giexz qmtebqm msvmqbfmuja jowj giexz buyixym giqxza ik vmivxm, nmujeqbma ik jbfm--wuz w jijwx xwnl ik mjobnwx qmaviuabcbxbjd. bj viamz wu bfviaabcxm vqicxmf wuz om qmamujmz owybuh ji avmuz wud jbfm gowjmymq iu zmvwqjfmujwx jwala, ai om gwxlmz oifm wj jom muz ik jom zwd bu w fiqiam fiiz. iqzbuwqbxd om niexz wxgwda nieuj iu w gwxl joqieho jom nwfvea ji qieam oba avbqbja. ajqmmxbuh eubymqabjd gwa obhozifmz wuz jom nwfvea hwym jom kmmxbuh ik cmbuh iej bu jom ivmu gbjoiej jom umnmaabjd ik muzeqbuh jom lbuz ik gmwjomq om owz msvmqbmunmz iu oba ium (wuz iuxd) ybabj ji jom bfvmqbwx vwxwnm. jomqm gmqm jqmma, xwgua, gwxla, wxfiaj wa joieho om gmqm iu jom nwfvea ik oba ixz nixxmhm iu oba oifm giqxz ik omxbniu. jom bxxeabiu ik nxiezbumaa owz cmmu wqqwuhmz kiq jom zwd gbjo jom aeuxbhoj (ui aeu, ik nieqam, reaj aeuxbhoj) wvvmwqbuh wuz zbawvvmwqbuh wj izz bujmqywxa. wuz bj gwa w xbjjxm niix, reaj w xbjjxm. bj ammfmz ji amxziu jowj jom niix zwda nwfm w xbjjxm fiqm kqmtemujxd jowu jomd eamz ji. gwa jqwujiq awybuh mumqhd? gwa bj bunqmwabuh bumkkbnbmund? iq (wuz om anigxmz bugwqzxd wa om joiehoj bj) gwa om hmjjbuh ixz wuz gwa oba cxiiz hmjjbuh jobu? om vxwnmz oba owuza bu";
    for(char ch:text){
        if(ch>='a'&&ch<='z'){
            freq[ch]++;
        }
    }
    for(auto it:freq){
        freq1[it.second]=it.first;
    }
    for(int i=0;i<text.size();i++){
        if(text[i]>='a'&&text[i]<='z'){
            text[i]=replace[text[i]];
        }

    }
    cout<<text<<endl;
    for(auto it:freq1){
        cout<<it.first<<" "<<it.second<<endl;
    }
}