#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/Graph/dijkstra.cpp"

int main(){
	cinll(n, m);
	cinvll(h, n);
	vvpll nexts(n);
	rep(i, m){
		cinll(u, v);
		u--; v--;
		if(h[u] < h[v]) swap(u, v);
		nexts[u].pb({0, v});
		nexts[v].pb({h[u]-h[v], u});
	}
	vll d = dijkstra(nexts, {0});
	ll ans = -inf;
	rep(i, n) chmax(ans, h[0]-h[i]-d[i]);
	cout << ans << endl;

	return 0;
}