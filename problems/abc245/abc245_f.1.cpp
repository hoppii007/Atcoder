#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/graph/scc.cpp"
#include "library/graph/bfs01.cpp"

int main(){
	cinll(n, m);
	cing_d_uw(nexts, edges, eidx, n, m);
	vll sc = scc(nexts);
	vll cnt(n);
	rep(i, n) cnt[sc[i]]++;
	vvpll inexts(n);
	rep(i, n) for(ll nxt: nexts[i]) inexts[nxt].pb({1,i});
	vll starts;
	rep(i, n) if(cnt[sc[i]] > 1) starts.pb(i);
	vll bfs = bfs01(inexts, starts);
	ll ans = 0;
	rep(i, n) if(bfs[i] != inf) ans++;
	cout << ans << endl;
	return 0;
}