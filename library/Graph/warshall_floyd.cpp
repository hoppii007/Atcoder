#pragma once
/**
 * @brief ワーシャルフロイド（全点対最短距離）
 *
 *   warshall_floyd(nexts) … dp[i][j] = i から j への最短距離（到達不能は inf、dp[i][i] = 0）  O(V^3)
 *
 * @param nexts 隣接リスト nexts[u] = {cost, v}
 * @note 負閉路があれば、その上の頂点 i で dp[i][i] < 0 になる
 * @note 「i を通る最短閉路」が欲しいときは、対角を 0 にせず inf のまま回す（dp[i][i] が閉路長になる）
 * @note 経由点 k で「迂回路があるか」を見るときは、k が端点と一致する場合を除くこと（dp[a][a] = 0 なので k = a で必ず成り立つ）
 *
 * @code
 * vvpll nexts(n);
 * vvll dp = warshall_floyd(nexts);
 * @endcode
 */
vvll warshall_floyd(vector<vpll> &nexts){
    vvll dp(nexts.size(), vll(nexts.size(),inf));
    rep(i,nexts.size()) dp[i][i] = 0;
    rep(i,nexts.size()) for(pll p: nexts[i]) dp[i][p.second] = min(dp[i][p.second], p.first);
    rep(k, nexts.size()) rep(i, nexts.size()) rep(j, nexts.size()) dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]);
    return dp;
}
