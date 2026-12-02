#pragma once
/**
 * @brief 根付き木の部分木のサイズ
 *
 *   subtree_size(nexts, root) … s[v] := root を根としたときの v の部分木の頂点数（v 自身を含む。到達不能は 0）  O(N)
 *
 * @note nexts は無向木の隣接リスト（0-indexed）。s[root] = 木全体の頂点数
 * @note 辺 (親 p, 子 c) で切ると、c 側が s[c] 個、p 側が (全体 − s[c]) 個に分かれる
 *
 * @code
 * vll s = subtree_size(nexts, 0);
 * // 子 c の側の方が多いか（親子の判定は s[c] < s[p] でできる）
 * bool child_larger = s[c] > n - s[c];
 * @endcode
 */
vll subtree_size(vvll &nexts, ll root){
    vll ret(nexts.size(), 0);
    std::function<void(ll,ll)> sub_dfs = [&](ll now, ll parent){
        ret[now] = 1;
        for(ll next: nexts[now]) if(next != parent){
            sub_dfs(next, now);
            ret[now] += ret[next];
        }
    };
    sub_dfs(root, -1);
    return ret;
}
