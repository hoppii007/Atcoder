#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/tree/union_find.cpp"

int main(){
    cinll(n, m);
    vpll e(m);
    rep(i, m) {
        cin >> e[i].fst >> e[i].snd;
        e[i].fst--;
        e[i].snd--;
    }
    union_find uf(n);

    ll ans = 0;
    rep(i,m){
        if(uf.is_same(e[i].fst, e[i].snd)) ans++;
        else uf.unite(e[i].fst, e[i].snd);
    }
    cout << ans << endl;

    return 0;
}