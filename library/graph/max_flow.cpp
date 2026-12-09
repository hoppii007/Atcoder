#pragma once
/**
 * @brief 最大流・最小カット（Dinic 法）
 *
 *   max_flow g(n)              … 頂点 0..n-1 で初期化
 *   max_flow g(nexts)          … vvpll の隣接リスト nexts[u] = {{cap, v}, …} から作る
 *   g.add_edge(from, to, cap)  … 容量 cap の有向辺を追加し、辺番号を返す  O(1)
 *   g.flow(s, t)               … s→t の最大流（= 最小カットの容量）  O(V^2 E)（実用上かなり速い）
 *   g.flow(s, t, limit)        … 流量 limit で打ち切る（inf 辺が並ぶときのオーバーフロー対策）
 *   g.min_cut(s)               … flow 後に呼ぶ。残余グラフで s から到達できる頂点が true（= S 側）
 *   g.get_edge(i)              … 辺 i の {from, to, cap（元の容量）, flow（流した量）}
 *
 * @note 最大流 = 最小カット。min_cut(s)[u] && !min_cut(s)[v] な辺 u→v がカット辺
 * @note 無向辺（容量 c）は add_edge(u, v, c) と add_edge(v, u, c) の 2 本で表す
 *       （cing_ud_w の g は両向きが入っているので、そのまま渡せば無向グラフになる）
 *
 * @code
 * cing_d_w(g, edges, eidx, n, m);
 * max_flow mf(g);
 * ll f = mf.flow(0, n - 1);
 *
 * // 頂点数だけ決めて後から辺を張る形も使える
 * max_flow g(n);
 * g.add_edge(0, 1, 5);
 * g.add_edge(1, 2, 3);
 * ll f = g.flow(0, 2);       // 3
 * vb s_side = g.min_cut(0);  // {true, true, false}
 * @endcode
 */
struct max_flow {
public:
    struct edge {
        ll from, to, cap, flow;
    };

    max_flow(ll n) : n(n), g(n), level(n), iter(n) {}

    /// @brief 隣接リスト nexts[u] = {{cap, v}, …}（cing_d_w / cing_ud_w の g と同じ形）から作る
    /// @note 辺番号は u の昇順、同じ u の中は nexts[u] の順
    max_flow(const vvpll& nexts) : max_flow(nexts.size()) {
        rep(u, n) for (auto& [cap, v] : nexts[u]) add_edge(u, v, cap);
    }

    /// @brief 容量 cap の有向辺 from→to を追加する。@return 辺番号（追加順、0 始まり）
    ll add_edge(ll from, ll to, ll cap) {
        assert(0 <= from && from < n && 0 <= to && to < n && 0 <= cap);
        ll idx = pos.size();
        pos.push_back({from, (ll)g[from].size()});
        ll from_id = g[from].size();
        ll to_id = g[to].size();
        if (from == to) to_id++;  // 自己ループは逆辺が 1 つ後ろに入る
        g[from].push_back({to, to_id, cap});
        g[to].push_back({from, from_id, 0});
        return idx;
    }

    /// @brief s→t に流せるだけ流す（limit で打ち切り）。@return 流した量
    ll flow(ll s, ll t, ll limit = inf) {
        assert(s != t);
        ll total = 0;
        while (total < limit) {
            bfs(s);
            if (level[t] < 0) break;
            fill(all(iter), 0);
            while (total < limit) {
                ll f = dfs(s, t, limit - total);
                if (f == 0) break;
                total += f;
            }
        }
        return total;
    }

    /// @brief flow 後、残余グラフで s から到達できる頂点（S 側）を true にして返す
    vb min_cut(ll s) {
        vb visited(n, false);
        queue<ll> que;
        visited[s] = true;
        que.push(s);
        while (!que.empty()) {
            ll now = que.front();
            que.pop();
            for (auto& e : g[now]) {
                if (e.cap == 0 || visited[e.to]) continue;
                visited[e.to] = true;
                que.push(e.to);
            }
        }
        return visited;
    }

    /// @brief 辺 i の状態を返す
    edge get_edge(ll i) {
        auto& e = g[pos[i].fst][pos[i].snd];
        auto& re = g[e.to][e.rev];
        return {pos[i].fst, e.to, e.cap + re.cap, re.cap};
    }

private:
    struct inner_edge {
        ll to, rev, cap;  // rev … 逆辺が g[to] の何番目か。cap … 残余容量
    };

    ll n;
    vector<vector<inner_edge>> g;
    vpll pos;  // 辺番号 → {from, g[from] 内の位置}
    vll level, iter;

    // s からの残余グラフ上の BFS 距離（到達不能は -1）
    void bfs(ll s) {
        fill(all(level), -1);
        queue<ll> que;
        level[s] = 0;
        que.push(s);
        while (!que.empty()) {
            ll now = que.front();
            que.pop();
            for (auto& e : g[now]) {
                if (e.cap == 0 || level[e.to] >= 0) continue;
                level[e.to] = level[now] + 1;
                que.push(e.to);
            }
        }
    }

    // level が 1 ずつ増える辺だけを辿って、now→t に最大 up 流す
    ll dfs(ll now, ll t, ll up) {
        if (now == t) return up;
        for (ll& i = iter[now]; i < (ll)g[now].size(); i++) {
            auto& e = g[now][i];
            if (e.cap == 0 || level[now] >= level[e.to]) continue;
            ll d = dfs(e.to, t, min(up, e.cap));
            if (d == 0) continue;
            e.cap -= d;
            g[e.to][e.rev].cap += d;
            return d;
        }
        return 0;
    }
};
