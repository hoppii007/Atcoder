#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/graph/bfs01.cpp"

int main(){
	cinll(n, q);
	vvpll nexts(n+1);
	rep(i, q){
		cinll(u, v);
		u--; v--;
		nexts[u].pb({1,v+1});
		nexts[v+1].pb({1, u});
	}
	vll d = bfs01(nexts, {0});
	if(d[n] == inf) cout << "No" << endl;
	else cout << "Yes" << endl;
	return 0;
}