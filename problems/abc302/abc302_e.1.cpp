#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n,q);
	vll cnt(n, 0);
	ll ans = n;
	vector<set<ll>> nexts(n);
	while(q--){
		cinll(t);
		if(t == 1){
			cinll(u, v);
			u--; v--;
			cnt[u]++;
			cnt[v]++;
			if(cnt[u] == 1) ans--;
			if(cnt[v] == 1) ans--;
			nexts[u].insert(v);
			nexts[v].insert(u);
			cout << ans << endl;
		}
		else{
			cinll(v);
			v--;
			for(ll nxt: nexts[v]){
				cnt[v]--;
				cnt[nxt]--;
				if(cnt[v] == 0) ans++;
				if(cnt[nxt] == 0) ans++;
				nexts[nxt].erase(v);
			}
			nexts[v].clear();
			cout << ans << endl;
		}
	}
	return 0;
}