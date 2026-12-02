#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）


vpll dijkstra(vector<vpll> &nexts, vll& a, vll starts){
	struct S {
		// 頂点番号、そこまでの最短距離、そこまでの最大スコア
		ll i, d, s;
	};
    struct dijk_comp{
        bool operator()(const S &p1,const S &p2) const{
			if(p1.d == p2.d) return p1.s < p2.s;
            return p1.d > p2.d;
        }
    };
	// {最短、スコア}
    vpll dijk(nexts.size(), {inf, 0});
    priority_queue<S,vector<S>,dijk_comp> q;
    for(ll s: starts){
        dijk[s] = {0, a[s]};
        q.push({s,0,a[s]});
    }
    while(!q.empty()){
        S now = q.top();
        q.pop();
        //すでに更新されていれば無視
        if(now.d > dijk[now.i].fst) continue;
		if(now.d == dijk[now.i].fst && now.s < dijk[now.i].snd) continue;
        for(pll next: nexts[now.i]){
            ll ncost = next.first + now.d;
			ll nscore = a[next.snd] + now.s;
            if(dijk[next.second].fst > ncost || (dijk[next.snd].fst == ncost && dijk[next.snd].snd < nscore)){
                dijk[next.second] = {ncost, nscore};
                q.push({next.snd, ncost, nscore});
            }
        }
    }
    return dijk;
}

int main(){
	cinll(n);
	cinvll(a, n);
	cinvs(s, n);
	vvpll nexts(n);
	rep(i, n) {
		rep(j, n) if(s[i][j] == 'Y') nexts[i].pb({1,j});
	}
	cinll(q);
	vvpll ds(n);
	rep(i,n){
		ds[i] = dijkstra(nexts, a, {i});
	}
	while(q--){
		cinll(u, v);
		u--; v--;
		if(ds[u][v].fst == inf) cout << "Impossible" << endl;
		else cout << ds[u][v] << endl;
	}
	return 0;
}