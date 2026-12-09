#pragma once
/**
 * @brief Mo's algorithm（区間クエリをオフラインでまとめて処理する）
 *
 *   mo_alg mo(n)         … 長さ n の列に対するクエリ集合を作る
 *   mo.add_query(l, r)   … 半開区間 [l, r) のクエリを追加（追加順が答えの添字になる）
 *   mo.solve(s)          … 全クエリの答えを追加順に返す  O(N√Q × (add/del の計算量))
 *
 * s は次の3つのメンバ関数を持つ「状態」の struct（問題ごとに書く）:
 *   void add(ll i)  … 要素 i を区間に入れる
 *   void del(ll i)  … 要素 i を区間から外す
 *   T value()       … 今の区間の答え（T が答えの vector の要素型になる）
 * 区間を広げる操作を先に行うので、add / del は空でない区間 [l, r) の上でだけ呼ばれる。
 * 左端・右端で処理が変わる問題（区間の転倒数など）には、この形のままでは使えない。
 *
 * @note add / del は合計 N√Q 回程度呼ばれる。N = Q = 5×10^5 だと 3.5×10^8 回ほどになるので、
 *       状態は map ではなく配列で持つ（値が大きいなら座標圧縮してから渡す）。出力は endl を避ける。
 *
 * @code
 * // 区間の種類数（a_i ≤ N）
 * struct distinct_count {
 *     const vll& a;
 *     vll cnt;
 *     ll kind = 0;
 *     distinct_count(const vll& a): a(a), cnt(a.size() + 1, 0) {}
 *     void add(ll i){ if(cnt[a[i]]++ == 0) kind++; }
 *     void del(ll i){ if(--cnt[a[i]] == 0) kind--; }
 *     ll value(){ return kind; }
 * };
 *
 * mo_alg mo(n);
 * mo.add_query(0, 3);                          // [0, 3)
 * vll ans = mo.solve(distinct_count(a));       // 一時オブジェクトのまま渡せる
 * @endcode
 */
struct mo_alg {
    struct query {
        ll l, r, i;
    };
    ll n;
    vector<query> q;

    mo_alg(ll n): n(n) {}

    /**
     * @brief クエリ [l, r) を追加する
     */
    void add_query(ll l, ll r){
        q.push_back({l, r, (ll)q.size()});
    }

    /**
     * @brief 全クエリを処理し、答えを追加順に返す
     * @param s add(i) / del(i) / value() を持つ状態。変数でも一時オブジェクトでも渡せる（S&& は forwarding reference）
     * @return value() の型の vector
     */
    template<class S>
    auto solve(S&& s){
        // ブロック幅 D = N / √Q で、移動量 O(N√Q)
        ll d = max(1LL, ll(n / sqrt(max<size_t>(1, q.size()))));
        // 奇数番目のブロックだけ r を降順にして、右端の往復を減らす
        sort(q.begin(), q.end(), [&](const query& x, const query& y){
            if(x.l / d != y.l / d) return x.l / d < y.l / d;
            return ((x.l / d) & 1) ? x.r > y.r : x.r < y.r;
        });

        vector<decltype(s.value())> ret(q.size());
        ll nl = 0, nr = 0;  // 今の区間 [nl, nr)
        for(auto it = q.begin(); it != q.end(); it++){
            auto [l, r, i] = *it;
            while(nl > l) s.add(--nl);
            while(nr < r) s.add(nr++);
            while(nl < l) s.del(nl++);
            while(nr > r) s.del(--nr);
            ret[i] = s.value();
        }
        return ret;
    }
};
