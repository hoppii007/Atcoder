#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

ll ans = 0;
void dfs(vvll& nexts, ll now, vb& visit){
	ans++;
	visit[now] = true;
	if(ans == 1000000) return;
	for(ll nxt: nexts[now]) {
		if(visit[nxt]) continue;
		dfs(nexts, nxt, visit);
		if(ans == 1000000) return;
	}
	visit[now] = false;
}

int main(){
	cinll(n, m);
	cin_undirected_graph(nexts, n, m);
	vb vis(n, false);
	dfs(nexts, 0, vis);
	cout << ans << endl;
	return 0;
}