#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）


vb dp;
vb d;
vb vis;
vvll nexts;
// f(now) := nowからスタートして、ループにたどり着けるか？
bool f(ll now){
	if(vis[now]) return dp[now];
	vis[now] = true;
	for(ll nxt: nexts[now]){
		if(vis[nxt]){
			if(d[nxt]) dp[now] = dp[now] || dp[nxt];
			else {
				dp[nxt] = true;
				d[nxt] = true;
				dp[now] = true;
			}
		}
		else{
			dp[now] = dp[now] || f(nxt);
		}
	}
	d[now] = true;
	return dp[now];
}

int main(){
	cinll(n);
	nexts.resize(n);
	vis.resize(n, false);
	d.resize(n, false);
	dp.resize(n, false);
	rep(i, n){
		cinll(a);
		a--;
		nexts[a].pb(i);
	}
	ll ans = 0;
	rep(i, n) if(f(i)) ans++;
	cout << ans << endl;
	return 0;
}