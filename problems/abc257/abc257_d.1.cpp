#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/graph/bfs01.cpp"

ll manhat(pll a, pll b){
    return abs(a.fst-b.fst) + abs(a.snd-b.snd);
}


int main(){
    cinll(n);
    vll p(n);
    vpll xy(n);
    rep(i, n) cin >> xy[i].fst >> xy[i].snd >> p[i];


    //二分探索のジャッジ用のやつ
    auto nibutan_judge = [&](ll mid){
        // 強化をmid回した時、全頂点に到達できるか？
        vvpll nexts(n);
        rep(i, n){
            rep(j, n){
                // i -> jに到達できるか？
                if((__int128)p[i]*mid >= manhat(xy[i], xy[j])) nexts[i].pb({1, j});
            }
        }
        rep(i, n){
            vll d = bfs01(nexts, {i});
            if(count(all(d), inf) == 0) return true;
        }
        return false;
    };
    ll ok = 1000000000000LL;
    ll ng = -1;
    while(abs(ok-ng) > 1){
        ll mid = (ok+ng)/2;
        if(nibutan_judge(mid)) ok = mid;
        else ng = mid;
    }
    cout << ok << endl;
    return 0;
}