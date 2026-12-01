#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/Graph/topological_sort.cpp"

int main(){
	cinll(n);
	vvll nexts(n);
	vvll inexts(n);
	rep(i, n){
		cinll(c);
		rep(j, c){
			cinll(p);
			p--;
			nexts[p].pb(i);
			inexts[i].pb(p);
		}
	}
	vll t = topological_sort(nexts);


	//型を入力
	queue<ll> q;
	vb visit(n, false);
	//ここでスタート地点を入れてく
	q.push(0);
	visit[0] = true;
	while(!q.empty()){
		ll now = q.front();
		q.pop();
	
		//ここで次の奴らを追加していく
		for(ll nxt: inexts[now]) if(visit[nxt] == false){
			visit[nxt] = true;
			q.push(nxt);
		}
	}
	rep(i, n) if(t[i] != 0 && visit[t[i]]) cout << t[i]+1 << " ";

	return 0;
}