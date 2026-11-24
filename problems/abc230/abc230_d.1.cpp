#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/interval_set.cpp"

//trueだったら第1引数が手前に来る
//p1 < p2として作ると昇順になる
//p2 < p1として作ると降順になる

//sort(all(v), compf);みたいに使ってね
bool compf(const pll &p1,const pll &p2) {
    if(p1.snd == p2.snd) return p1.fst < p2.fst;
    return p1.snd < p2.snd;
}



int main(){
    cinll(n, d);
    cinvpll(p, n);
    rep(i, n) p[i].snd++;
    sort(all(p), compf);
    interval_set is;
    ll ans = 0;
    rep(i, n){
        if(is.have_intersection(p[i])) continue;
        is.insert(p[i].snd-1, p[i].snd-1+d);
        ans++;
    }
    cout << ans << endl;
    return 0;
}