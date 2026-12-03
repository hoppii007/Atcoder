#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/grid/neighbors.cpp"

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
    std::function<ll(ll,ll,ll)> dfs = [&](ll now, ll prev, ll depth){
        ret[now].fst = order++;
        for(ll next: nexts[now]) if(next != prev){
            if(ret[next].fst == -1){
                ll result = dfs(next, prev, depth+1);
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
				if(next == root && depth >= 3){
                    cycle.push_back(now);
                    return next;
                }
            }
        }
        ret[now].snd = order;
        return -1LL;
    };
    dfs(root,-1,0);
    //最後についたところから保存されるので、ループ順にするには逆にしないといけない
    reverse(all(cycle));
    return cycle;
}

int main(){
	cinll(h, w);
	cinvs(s, h);
	vvll nexts(h*w);
	ll start = 0;
	rep(i, h) rep(j, w) for(auto [ni, nj]:kinbo4(h, w, i, j)){
		if(s[ni][nj] != '#') nexts[i*w+j].pb({ni*w+nj});
		if(s[i][j] == 'S') start = i*w+j;
	}
	vll c = find_cycle(nexts, start);
	if(c.size() >= 4) cout << "Yes" << endl;
	else cout << "No" << endl;
	return 0;
}