#pragma once
#include "library/math/monoid.cpp"
/**
 * @brief 全方位木DP（全頂点を根としたときの木DP）。辺の値つきにもできる
 *
 *   rerooting_tree_dp<M> rd(nexts, values, aggrigate)                         … 頂点の値のみ  O(N log N)
 *   rerooting_tree_dp<M> rd(nexts, nvalues, evalues, aggrigate, apply_edge)   … 頂点 + 辺の値 O(N log N)
 *   rd.root_dp[v]     … v を根としたときの木全体の値
 *   rd.dp[v][i]      … v から出る i 番目の辺（行き先 c = nexts[v][i]）の先の値。
 *                       v を根としたときの c の部分木の値 sub(c) に、辺つきなら辺 v->c を付け足したもの。
 *                       i は隣接リストの添字であって頂点番号ではない（dp[v][c] とは書けない）
 *   rd.dpmap[{u, v}] … u から見て v 側の値（dp[u][v が何番目か] と同じ値。頂点番号で引きたいときに使う）
 *
 * 定義（u から v 側を見る値）:
 *   sub(v)     = aggrigate(nvalues[v], M::merge( u 以外の隣接 c について dp[v][c] ))
 *   dp[u][v]   = sub(v)                                  … 辺の値なし
 *              = apply_edge(evalues[{u, v}], sub(v))     … 辺の値あり
 *   root_dp[v] = aggrigate(nvalues[v], M::merge( 全隣接 c について dp[v][c] ))
 *
 * @tparam M           隣接側の値を集約するモノイド（library/math/monoid.cpp）。結合則が必要（可換でなくてよい）
 * @param  nvalues     頂点の値
 * @param  evalues     辺の値（向き付き）。辺 u->v を使うとき evalues[{u, v}] を見る。
 *                     木の全辺について両方向 {u, v}・{v, u} を入れること（無ければ assert）
 * @param  aggrigate   T aggrigate(T 頂点の値, T 隣接側の集約)：その頂点の値を作る
 * @param  apply_edge  T apply_edge(T 辺の値, T 辺の先の頂点の値)：辺を通した値を作る
 * @note nexts は無向木の隣接リスト（0-indexed、連結であること）
 *
 * @code
 * // 各頂点から最も遠い頂点までの距離（辺の値なし）
 * ll op_max(ll a, ll b){ return max(a, b); }
 * ll e_max(){ return 0; }   // 子が無いとき 0 になるよう単位元を 0 に
 * using max_monoid = monoid<ll, op_max, e_max>;
 * ll agg(ll own, ll c){ return c + 1; }
 *
 * rerooting_tree_dp<max_monoid> rd(nexts, vll(n, 0), agg);
 * ll ecc = rd.root_dp[v] - 1;
 *
 * // 重みつき木で、各頂点から最も遠い頂点までの距離（辺の値あり）
 * ll agg_w(ll own, ll c){ return c; }
 * ll through(ll w, ll s){ return w + s; }
 * map<pll, ll> ev;          // 入力の辺 (a, b, w) ごとに ev[{a, b}] = ev[{b, a}] = w
 * rerooting_tree_dp<max_monoid> rw(nexts, vll(n, 0), ev, agg_w, through);
 * ll ecc_w = rw.root_dp[v];
 * @endcode
 */
template <typename M>
struct rerooting_tree_dp{
    using T = typename M::value_type;
public:
    ll n;

    vector<vector<T>> dp;

    map<pll, T> dpmap;

    vector<T> root_dp;

    vvll nexts;

    vector<T> values;

    // evs[u][i] := 辺 u->nexts[u][i] の値（辺の値なしのときは空）
    vector<vector<T>> evs;

    vector<unordered_map<ll,ll>> edge_idx;

    T (*aggrigate)(T,T);

    // 辺の値なしのときは nullptr
    T (*apply_edge)(T,T) = nullptr;

    // 頂点の値のみ
    rerooting_tree_dp(const vvll& _nexts, const vector<T>& _values, T (*_aggrigate)(T,T))
        : nexts(_nexts), values(_values), aggrigate(_aggrigate){
        build();
    }

    // 頂点の値 + 辺の値
    rerooting_tree_dp(const vvll& _nexts, const vector<T>& _nvalues, const map<pll, T>& evalues,
                      T (*_aggrigate)(T,T), T (*_apply_edge)(T,T))
        : nexts(_nexts), values(_nvalues), aggrigate(_aggrigate), apply_edge(_apply_edge){
        // 辺の値を隣接リストと同じ並びで引けるようにしておく（向き付き。{u,v} が必ずあること）
        ll sz = nexts.size();
        evs.resize(sz);
        rep(u, sz){
            evs[u].resize(nexts[u].size());
            rep(i, nexts[u].size()){
                ll v = nexts[u][i];
                auto it = evalues.find(pll{u, v});
                assert(it != evalues.end());
                evs[u][i] = it->second;
            }
        }
        build();
    }

    rerooting_tree_dp(){}

    void build(){
        n = nexts.size();

        // 逆向きの辺インデックスを引けるようにしておく
        edge_idx.resize(n);
        rep(i, n) rep(j, nexts[i].size()) edge_idx[i][nexts[i][j]] = j;

        root_dp.resize(n);

        // dp を単位元で初期化
        dp.resize(n);
        rep(i,n) dp[i].resize(nexts[i].size(), M::e());

        // 頂点0を根とした通常の木DPで、根から葉に向かう辺の dp を埋める
        rep(i, nexts[0].size()) set_node_dfs(0, i);

        // BFSで逆向きの辺の dp と root_dp を求める
        rerooting_bfs();
    }

    // 辺 u->nexts[u][i] を通して先の頂点の値 x を見たときの値
    T through_edge(ll u, ll i, T x){
        if(apply_edge == nullptr) return x;
        return apply_edge(evs[u][i], x);
    }

    void set_node_dfs(ll parent, ll i){
        ll now = nexts[parent][i];
        T childs_value = M::e();
        rep(ni,  nexts[now].size()){
            if(nexts[now][ni] == parent) continue;
            set_node_dfs(now, ni);
            childs_value = M::merge(childs_value, dp[now][ni]);
        }
        dp[parent][i] = through_edge(parent, i, aggrigate(values[now], childs_value));
        dpmap[pll{parent,now}] = dp[parent][i];
        return;
    }

    void rerooting_bfs(){

        queue<ll> q;
        q.push(0);

        vb visit(nexts.size());
        visit[0] = true;

        while(q.empty() == false){
            // dp[now][*] は既に求まっている。dp[*][now] の側を求めていく。

            ll now = q.front();
            q.pop();

            // marge_r[i] := i 番目より後ろの隣接の dp を M::merge で連結した値
            vector<T> marge_r(nexts[now].size(), M::e());
            mrep(i, (ll)nexts[now].size()-2) marge_r[i] = M::merge(dp[now][i+1], marge_r[i+1]);

            // left := i 番目より前の隣接の dp を M::merge で連結した値（ループしながら更新）
            T left = M::e();

            // 左右からの累積を使い、i 番目の隣接頂点から now 側を見たときの dp を求める
            rep(i, nexts[now].size()){
                ll next = nexts[now][i];
                ll back = edge_idx[next][now];
                dp[next][back] = through_edge(next, back, aggrigate(values[now], M::merge(left, marge_r[i])));
                dpmap[pll{next,now}] = dp[next][back];
                left = M::merge(left, dp[now][i]);

                // まだ訪問していない隣接頂点はキューに積む
                if(visit[next] == false){
                    q.push(next);
                    visit[next] = true;
                }
            }

            // now を根としたときの全体の値（left は最終的に全隣接をマージした値）
            root_dp[now] = aggrigate(values[now], left);
        }

    }

};
