#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/Math/ceil.cpp"

int main(){
    cinll(n, m);
    ll ans = inf;
    for(ll i=1;(i-1)*(i-1) <= m && i <= n;i++){
        ll j = ceil(m,i);
        if(j <= n) chmin(ans, i*j);
    }
    cout << (ans==inf?-1:ans) << endl;
    return 0;
}