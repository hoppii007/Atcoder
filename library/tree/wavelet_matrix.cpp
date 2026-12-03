#pragma once
/**
 * @brief Wavelet Matrix（静的な数列に対する区間の順序統計クエリ）
 *
 *   wavelet_matrix wm(a)              … 配列 a（各要素 0 以上 2^62 未満）から構築  O(N log V)
 *   wm.access(i)                      … a[i]  O(log V)
 *   wm.kth_smallest(l, r, k)          … [l, r) で k 番目（0-indexed）に小さい値（無ければ inf）  O(log V)
 *   wm.kth_largest(l, r, k)           … [l, r) で k 番目（0-indexed）に大きい値（無ければ inf）  O(log V)
 *   wm.sum_k_smallest(l, r, k)        … [l, r) の小さい方から k 個の和（k が 0〜r-l の外なら inf）  O(log V)
 *   wm.sum_k_largest(l, r, k)         … [l, r) の大きい方から k 個の和（k が 0〜r-l の外なら inf）  O(log V)
 *   wm.range_freq(l, r, upper)        … [l, r) で値が upper 未満の個数  O(log V)
 *   wm.range_freq(l, r, lower, upper) … [l, r) で値が [lower, upper) の個数  O(log V)
 *   wm.range_sum(l, r, upper)         … [l, r) で値が upper 未満のものの和  O(log V)
 *   wm.range_sum(l, r, lower, upper)  … [l, r) で値が [lower, upper) のものの和  O(log V)
 *   wm.count(l, r, x)                 … [l, r) で値が x の個数  O(log V)
 *   wm.prev_value(l, r, upper)        … [l, r) で upper 未満の最大値（無ければ inf）  O(log V)
 *   wm.next_value(l, r, lower)        … [l, r) で lower 以上の最小値（無ければ inf）  O(log V)
 *
 * @note 区間はすべて半開区間 [l, r)（0-indexed）。k も 0-indexed（k = 0 が最小）。
 * @note 負の値や疎な大きい値は、座標圧縮（library/math/coordinate_compression.cpp）してから渡す。
 * @note 和は ll で持つので、値の総和が ll に収まること。
 * @note 該当する値が無いときは inf を返す（値が inf 以上になりうる問題では区別できないので注意）。
 *       prev_value / next_value で x との距離を取るときは abs(x - p) で取れば、無い側は自然に巨大になる。
 *
 * 仕組み: 上位ビットから段 d ごとに、いまの並びを「d ビット目が 0 → 1」の順に段全体で安定に並べ替える。
 *   rank0[d][i] = 段 d の並びの先頭 i 個のうち、d ビット目が 0 の個数
 *   zeros[d]    = 段 d の 0 の総数（並べ替え後の 1 側の開始位置）
 *   区間 [l, r) は次の段で  0 側: [rank0(l), rank0(r))
 *                         1 側: [zeros + (l - rank0(l)), zeros + (r - rank0(r)))  に移る。
 *
 * @code
 * vll a = {5, 3, 7, 1, 4, 1, 8, 2};
 * wavelet_matrix wm(a);
 * wm.kth_smallest(1, 5, 1);     // 3   （[3, 7, 1, 4] の 2 番目）
 * wm.kth_largest(0, 8, 0);      // 8
 * wm.range_freq(0, 8, 2, 5);    // 3   （2, 3, 4）
 * wm.sum_k_smallest(0, 8, 3);   // 4   （1 + 1 + 2）
 * wm.prev_value(0, 8, 5);       // 4
 * wm.next_value(0, 8, 6);       // 7
 * wm.count(0, 8, 1);            // 2
 * @endcode
 */
struct wavelet_matrix{
    ll n;
    ll LOG;
    vvll rank0;   // rank0[d][i] = 段 d の並びの先頭 i 個のうち、d ビット目が 0 の個数
    vll zeros;    // zeros[d] = 段 d の 0 の総数
    vvll sum;     // sum[d][i] = 段 d で並べ替えた後の並びの、先頭 i 個の値の和
    vll prefix;   // prefix[i] = 元の配列の先頭 i 個の和

    wavelet_matrix(const vll& a): n(a.size()), LOG(0){
        ll ma = n ? *max_element(all(a)) : 0;
        while((1LL << LOG) <= ma) LOG++;
        rank0.assign(LOG, vll(n + 1, 0));
        zeros.assign(LOG, 0);
        sum.assign(LOG, vll(n + 1, 0));
        prefix.assign(n + 1, 0);
        rep(i, n) prefix[i + 1] = prefix[i] + a[i];

        vll cur = a;
        for(ll d = LOG - 1; d >= 0; d--){
            // 1. いまの並びの d ビット目で累積和を作る
            rep(i, n) rank0[d][i + 1] = rank0[d][i] + ((cur[i] >> d & 1) ? 0 : 1);
            zeros[d] = rank0[d][n];

            // 2. 段全体で安定に並べ替える（0 → 1 の順）
            vll nxt;
            nxt.reserve(n);
            rep(i, n) if(!(cur[i] >> d & 1)) nxt.pb(cur[i]);
            rep(i, n) if(cur[i] >> d & 1) nxt.pb(cur[i]);
            cur = nxt;

            // 3. 並べ替えた後の並びで値の累積和（sum_k_smallest / range_sum 用）
            rep(i, n) sum[d][i + 1] = sum[d][i] + cur[i];
        }
    }

    /**
     * @brief a[i]
     */
    ll access(ll i){
        ll ret = 0;
        for(ll d = LOG - 1; d >= 0; d--){
            const vll& z = rank0[d];
            if(z[i + 1] - z[i] == 1){
                i = z[i];
            }else{
                ret |= 1LL << d;
                i = zeros[d] + (i - z[i]);
            }
        }
        return ret;
    }

    /**
     * @brief [l, r) で k 番目（0-indexed）に小さい値（0 <= k < r-l でなければ inf）
     */
    ll kth_smallest(ll l, ll r, ll k){
        if(k < 0 || k >= r - l) return inf;
        ll ret = 0;
        for(ll d = LOG - 1; d >= 0; d--){
            const vll& z = rank0[d];
            ll c = z[r] - z[l];  // [l, r) の中の 0 の個数
            if(k < c){
                l = z[l];
                r = z[r];
            }else{
                ret |= 1LL << d;
                k -= c;
                l = zeros[d] + (l - z[l]);
                r = zeros[d] + (r - z[r]);
            }
        }
        return ret;
    }

    /**
     * @brief [l, r) で k 番目（0-indexed）に大きい値（0 <= k < r-l でなければ inf）
     */
    ll kth_largest(ll l, ll r, ll k){
        if(k < 0 || k >= r - l) return inf;
        return kth_smallest(l, r, r - l - 1 - k);
    }

    /**
     * @brief [l, r) の小さい方から k 個の和（0 <= k <= r-l）
     * @note 1 側へ降りるとき、0 側に行く分（全部 k 個に含まれる）の和を足す。
     *       降りきった区間の値はすべて同じ（= k 番目の値）なので、残りの k 個分を最後に足す。
     */
    ll sum_k_smallest(ll l, ll r, ll k){
        if(k < 0 || k > r - l) return inf;
        ll ret = 0, val = 0;
        for(ll d = LOG - 1; d >= 0; d--){
            const vll& z = rank0[d];
            ll c = z[r] - z[l];
            if(k <= c){
                l = z[l];
                r = z[r];
            }else{
                ret += sum[d][z[r]] - sum[d][z[l]];  // 0 側に行く c 個の和
                val |= 1LL << d;
                k -= c;
                l = zeros[d] + (l - z[l]);
                r = zeros[d] + (r - z[r]);
            }
        }
        return ret + val * k;
    }

    /**
     * @brief [l, r) の大きい方から k 個の和（0 <= k <= r-l）
     */
    ll sum_k_largest(ll l, ll r, ll k){
        if(k < 0 || k > r - l) return inf;
        return sum_k_smallest(l, r, r - l) - sum_k_smallest(l, r, r - l - k);
    }

    /**
     * @brief [l, r) で値が upper 未満の {個数, 和}
     * @note upper のビットが 1 の段では、0 側に行く要素はすべて upper 未満なので数えてから 1 側へ。
     *       降りきった区間は値がちょうど upper の要素なので数えない。
     */
    pll freq_sum_less(ll l, ll r, ll upper){
        if(upper <= 0) return {0, 0};
        if(upper >> LOG) return {r - l, prefix[r] - prefix[l]};
        ll cnt = 0, s = 0;
        for(ll d = LOG - 1; d >= 0; d--){
            const vll& z = rank0[d];
            if(upper >> d & 1){
                cnt += z[r] - z[l];
                s += sum[d][z[r]] - sum[d][z[l]];
                l = zeros[d] + (l - z[l]);
                r = zeros[d] + (r - z[r]);
            }else{
                l = z[l];
                r = z[r];
            }
        }
        return {cnt, s};
    }

    /**
     * @brief [l, r) で値が upper 未満の個数
     */
    ll range_freq(ll l, ll r, ll upper){
        return freq_sum_less(l, r, upper).fst;
    }

    /**
     * @brief [l, r) で値が [lower, upper) の個数
     */
    ll range_freq(ll l, ll r, ll lower, ll upper){
        if(lower >= upper) return 0;
        return range_freq(l, r, upper) - range_freq(l, r, lower);
    }

    /**
     * @brief [l, r) で値が upper 未満のものの和
     */
    ll range_sum(ll l, ll r, ll upper){
        return freq_sum_less(l, r, upper).snd;
    }

    /**
     * @brief [l, r) で値が [lower, upper) のものの和
     */
    ll range_sum(ll l, ll r, ll lower, ll upper){
        if(lower >= upper) return 0;
        return range_sum(l, r, upper) - range_sum(l, r, lower);
    }

    /**
     * @brief [l, r) で値が x の個数
     */
    ll count(ll l, ll r, ll x){
        if(x < 0) return 0;
        return range_freq(l, r, x, x + 1);
    }

    /**
     * @brief [l, r) で upper 未満の最大値（無ければ inf）
     */
    ll prev_value(ll l, ll r, ll upper){
        ll c = range_freq(l, r, upper);
        if(c == 0) return inf;
        return kth_smallest(l, r, c - 1);
    }

    /**
     * @brief [l, r) で lower 以上の最小値（無ければ inf）
     */
    ll next_value(ll l, ll r, ll lower){
        ll c = range_freq(l, r, lower);
        if(c == r - l) return inf;
        return kth_smallest(l, r, c);
    }
};
