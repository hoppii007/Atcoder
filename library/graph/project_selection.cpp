#pragma once
#include "library/graph/max_flow.cpp"
/**
 * @brief 燃やす埋める（Project Selection）。0/1 変数への条件つきコストの総和を最小化する
 *
 *   各変数 x_i ∈ {0, 1} に対して、次の形のコスト（負なら利得）を足し合わせた総和の最小値を求める。
 *   内部では x_i = 0 ⇔ 頂点 i が S 側、x_i = 1 ⇔ T 側 として最小カットに帰着する。
 *
 *   project_selection ps(n)              … 変数 x_0..x_{n-1} で初期化
 *   ps.add_cost(i, v, c)                 … x_i == v なら c 払う（c は負でもよい = 利得）
 *   ps.add_cost(i, vi, j, vj, c)         … x_i == vi かつ x_j == vj なら c 払う
 *                                           ・vi != vj なら c ≥ 0 のみ（コスト）
 *                                           ・vi == vj なら c ≤ 0 のみ（利得）
 *                                           それ以外は最小カットで表せない（assert で落ちる）
 *   ps.add_profit_all(ids, v, p)         … ids の全変数が v なら p 得する（p ≥ 0、補助頂点を 1 つ使う）
 *   ps.forbid(i, v)                      … x_i == v を禁止
 *   ps.forbid(i, vi, j, vj)              … x_i == vi かつ x_j == vj を禁止（vi != vj のみ）
 *   ps.solve()                           … コスト総和の最小値。条件を満たす割当が無ければ inf
 *   ps.get(i)                            … solve 後、最適解での x_i の値（0 / 1）
 *
 * @note 「x_i == vi かつ x_j == vj で c ≥ 0 払う（vi == vj）」は表せない。
 *       片方の変数の 0/1 を読み替える（x_j' = 1 - x_j）と vi != vj の形にできることが多い。
 *       ただし全体で矛盾なく読み替えられるのは、読み替え後の制約がすべて表せる形になる場合だけ（例：二部グラフで片側を反転）
 * @note 有限のコストの絶対値の総和は BIG（約 1.15×10^18）未満であること
 * @note 計算量は max_flow（Dinic）に依存。頂点数 n + 2 + add_profit_all の呼び出し回数
 *
 * @code
 * // x_i = 1 を「選ぶ」とする。選ぶと a[i] 得、i を選んで j を選ばないなら c 払う
 * project_selection ps(n);
 * rep(i, n) ps.add_cost(i, 1, -a[i]);
 * ps.add_cost(i, 1, j, 0, c);
 * ll ans = -ps.solve();  // 利得の最大値
 * @endcode
 */
struct project_selection {
public:
    static constexpr ll BIG = 1LL << 60;

    project_selection(ll n) : n(n), vertex_count(n + 2), s(n), t(n + 1), offset(0) {}

    /// @brief x_i == v なら c 払う（c < 0 なら -c 得する）
    void add_cost(ll i, ll v, ll c) {
        assert(0 <= i && i < n && (v == 0 || v == 1));
        if (c < 0) {
            // 「x_i == v で -|c|」=「常に -|c|」+「x_i != v で +|c|」
            offset += c;
            add_cost(i, 1 - v, -c);
            return;
        }
        if (v == 0) edges.push_back({i, t, c});  // i が S 側に残ると i→t が切られる
        else edges.push_back({s, i, c});         // i が T 側に行くと s→i が切られる
    }

    /// @brief x_i == vi かつ x_j == vj なら c 払う
    void add_cost(ll i, ll vi, ll j, ll vj, ll c) {
        assert(0 <= i && i < n && 0 <= j && j < n);
        assert((vi == 0 || vi == 1) && (vj == 0 || vj == 1));
        if (vi == vj) {
            assert(c <= 0 && "同じ値どうしのコストは最小カットで表せない");
            add_profit_all({i, j}, vi, -c);
            return;
        }
        assert(c >= 0 && "異なる値どうしの利得は最小カットで表せない");
        // x = 0 (S 側) の頂点 → x = 1 (T 側) の頂点 の辺が切られる
        if (vi == 0) edges.push_back({i, j, c});
        else edges.push_back({j, i, c});
    }

    /// @brief ids の全変数が v なら p 得する（p ≥ 0）
    void add_profit_all(const vll& ids, ll v, ll p) {
        assert(p >= 0 && (v == 0 || v == 1));
        offset -= p;
        ll w = vertex_count++;  // 補助頂点 w：w が v 側にいれば「全員 v」を強制し、そうでなければ p を払い戻す
        if (v == 0) {
            edges.push_back({s, w, p});                        // w が T 側なら p 払う
            for (ll i : ids) edges.push_back({w, i, BIG});    // w が S 側なら全員 S 側
        } else {
            edges.push_back({w, t, p});                        // w が S 側なら p 払う
            for (ll i : ids) edges.push_back({i, w, BIG});    // w が T 側なら全員 T 側
        }
    }

    void forbid(ll i, ll v) { add_cost(i, v, BIG); }
    void forbid(ll i, ll vi, ll j, ll vj) {
        assert(vi != vj);
        add_cost(i, vi, j, vj, BIG);
    }

    /// @brief コスト総和の最小値。実行可能な割当が無ければ inf
    ll solve() {
        max_flow g(vertex_count);
        for (auto& [u, v, c] : edges) g.add_edge(u, v, c);
        ll f = g.flow(s, t, BIG);
        side = g.min_cut(s);
        if (f >= BIG) return inf;
        return offset + f;
    }

    /// @brief solve 後、最適解での x_i（S 側なら 0、T 側なら 1）
    ll get(ll i) {
        assert(!side.empty());
        return side[i] ? 0 : 1;
    }

private:
    ll n, vertex_count, s, t, offset;
    vector<tuple<ll, ll, ll>> edges;
    vb side;
};
