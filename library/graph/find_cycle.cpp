#pragma once
/**
 * @brief 有向グラフのサイクルを 1 つ取得
 *
 *   find_cycle(nexts, root) … root から到達できるサイクルの頂点列（無ければ空）  O(V+E)
 *
 * @note 返り値は cycle[0] → cycle[1] → … → cycle.back() → cycle[0] の順
 * @note root から到達できないサイクルは見つからない
 *
 * @code
 * vvll nexts(n);
 * vll cycle = find_cycle(nexts, 0);
 * @endcode
 */
vll find_cycle(vvll &nexts, ll root){
    vpll ret(nexts.size(), {-1,-1});
    ll order = 0;
    vll cycle;
    std::function<ll(ll)> dfs = [&](ll now){
        ret[now].fst = order++;
        for(ll next: nexts[now]){
            if(ret[next].fst == -1){
                ll result = dfs(next);
                //ループを見つけて帰ってきた時
                if(result != -1){
                    //ループ元に辿り着いてなければ自分もループの仲間
                    if(result != inf) cycle.push_back(now);
                    if(result == now) return inf;
                    else return result;
                }
            }
            else{
                //きたことはあって終わってないところに来たらループ！
                if(ret[next].snd == -1){
                    cycle.push_back(now);
                    //自己ループならここで閉じている
                    if(next == now) return inf;
                    return next;
                }
            }
        }
        ret[now].snd = order;
        return -1LL;
    };
    dfs(root);
    //最後についたところから保存されるので、ループ順にするには逆にしないといけない
    reverse(all(cycle));
    return cycle;
}
/**
 * @brief 無向グラフのサイクルを 1 つ取得（来た辺をすぐ戻るものはサイクルに数えない）
 *
 *   find_cycle_undirected(nexts, root) … root と同じ連結成分にあるサイクルの頂点列（無ければ空）  O(V+E)
 *
 * @note 返り値は cycle[0] - cycle[1] - … - cycle.back() - cycle[0] の順
 * @note nexts は両向きに辺を張った隣接リスト（u-v なら nexts[u] に v、nexts[v] に u）
 * @note 親へ戻る辺は 1 本だけ飛ばす。多重辺 u-v があれば長さ 2 のサイクル {u, v}、自己ループは長さ 1 のサイクル {u} を返す
 * @note 見つけるのは「DFS 木のパス + 祖先への辺 1 本」のサイクル 1 つ。長さ K 以上のサイクルの検出には使えない
 *       （長さ 4 以上のサイクルがあっても、返るものは長さ 3 のことがある）
 *
 * @code
 * vvll nexts(n);
 * rep(i, m){ cinll(u, v); u--; v--; nexts[u].pb(v); nexts[v].pb(u); }
 * vll cycle = find_cycle_undirected(nexts, 0);
 * @endcode
 */
vll find_cycle_undirected(vvll &nexts, ll root){
    vpll ret(nexts.size(), {-1,-1});
    ll order = 0;
    vll cycle;
    std::function<ll(ll,ll)> dfs = [&](ll now, ll prev){
        ret[now].fst = order++;
        //親へ戻る辺は 1 本だけ飛ばす（2 本目以降は多重辺なのでサイクル）
        bool skipped = false;
        for(ll next: nexts[now]){
            if(next == prev && !skipped){
                skipped = true;
                continue;
            }
            if(ret[next].fst == -1){
                ll result = dfs(next, now);
                //ループを見つけて帰ってきた時
                if(result != -1){
                    //ループ元に辿り着いてなければ自分もループの仲間
                    if(result != inf) cycle.push_back(now);
                    if(result == now) return inf;
                    else return result;
                }
            }
            else{
                //きたことはあって終わってないところ（祖先）に来たらループ！
                if(ret[next].snd == -1){
                    cycle.push_back(now);
                    //自己ループならここで閉じている
                    if(next == now) return inf;
                    return next;
                }
            }
        }
        ret[now].snd = order;
        return -1LL;
    };
    dfs(root, -1);
    //最後についたところから保存されるので、ループ順にするには逆にしないといけない
    reverse(all(cycle));
    return cycle;
}
