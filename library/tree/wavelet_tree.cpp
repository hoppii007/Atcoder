#pragma once
/**
 * @brief Wavelet Tree（学習用。実戦では library/tree/wavelet_matrix.cpp を使う）
 *
 *   wavelet_tree wt(a)            … 配列 a（各要素 0 以上 2^62 未満）から構築  O(N log V)
 *   wt.kth_smallest(l, r, k)      … [l, r) で k 番目（0-indexed）に小さい値（無ければ inf）  O(log V)
 *
 * @note 区間は半開区間 [l, r)（0-indexed）。k も 0-indexed（k = 0 が最小）。
 *
 * 仕組み: 上位ビットから段 d ごとに、いまの並びを「d ビット目が 0 → 1」の順に **ノードごとに** 安定に並べ替える。
 *   ノード = d より上のビット（cur[i] >> (d+1)）が等しい連続区間。
 *   rank0[d][i] = 段 d の並びの先頭 i 個のうち、d ビット目が 0 の個数
 *   クエリでは、いまいるノード [a, b) と、その中の区間 [l, r) を持って降りる（B = ノード内の 0 の個数）。
 *     0 側: ノード [a, a+B)、 l' = a     + (rank0(l) - rank0(a))
 *     1 側: ノード [a+B, b)、 l' = a + B + ((l - a) - (rank0(l) - rank0(a)))
 *   Matrix との違いは、並べ替えを段全体で行うか（Matrix）ノードごとに行うか（Tree）だけ。
 *
 * @code
 * vll a = {5, 3, 7, 1, 4, 1, 8, 2};
 * wavelet_tree wt(a);
 * wt.kth_smallest(1, 5, 1);  // 3   （[3, 7, 1, 4] の 2 番目）
 * @endcode
 */
struct wavelet_tree{
    ll n;
    ll LOG;
    vvll rank0;  // rank0[d][i] = 段 d の並びの先頭 i 個のうち、d ビット目が 0 の個数

    wavelet_tree(const vll& a): n(a.size()), LOG(0){
        ll ma = n ? *max_element(all(a)) : 0;
        while((1LL << LOG) <= ma) LOG++;
        rank0.assign(LOG, vll(n + 1, 0));

        vll cur = a;
        for(ll d = LOG - 1; d >= 0; d--){
            // 1. いまの cur の d ビット目で累積和を作る
            rep(i, n) rank0[d][i + 1] = rank0[d][i] + ((cur[i] >> d & 1) ? 0 : 1);

            // 2. ノードごとに安定に並べ替える（0 → 1 の順）
            vll nxt;
            nxt.reserve(n);
            ll s = 0;
            while(s < n){
                ll t = s;
                while(t < n && (cur[t] >> (d + 1)) == (cur[s] >> (d + 1))) t++;
                // ノード [s, t)
                rep(i, s, t) if(!(cur[i] >> d & 1)) nxt.pb(cur[i]);
                rep(i, s, t) if(cur[i] >> d & 1) nxt.pb(cur[i]);
                s = t;
            }
            cur = nxt;
        }
    }

    /**
     * @brief [l, r) で k 番目（0-indexed）に小さい値（0 <= k < r-l でなければ inf）
     */
    ll kth_smallest(ll l, ll r, ll k){
        if(k < 0 || k >= r - l) return inf;
        ll a = 0, b = n;  // いまいるノード [a, b)
        ll ret = 0;
        for(ll d = LOG - 1; d >= 0; d--){
            const vll& z = rank0[d];
            ll c = z[r] - z[l];          // 区間 [l, r) の中の 0 の個数
            ll num_zero = z[b] - z[a];   // ノード [a, b) の中の 0 の個数（= B）
            if(k < c){
                // 左（0 側）へ。ノード内で手前にある 0 の個数で位置を決める
                ll nl = a + (z[l] - z[a]);
                ll nr = a + (z[r] - z[a]);
                l = nl, r = nr;
                b = a + num_zero;  // 左の子 [a, a+B)
            }else{
                // 右（1 側）へ。ノード内で手前にある 1 の個数で位置を決める
                ret |= 1LL << d;
                k -= c;
                ll nl = a + num_zero + ((l - a) - (z[l] - z[a]));
                ll nr = a + num_zero + ((r - a) - (z[r] - z[a]));
                l = nl, r = nr;
                a = a + num_zero;  // 右の子 [a+B, b)
            }
        }
        return ret;
    }
};
