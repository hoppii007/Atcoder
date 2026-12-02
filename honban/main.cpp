#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

#include "library/interval_set.cpp"

int main(){
	cinll(n,q);
	cinvll(a, n);
	interval_set is;
	map<ll,ll> cnt;
	rep(i, n) {
		is.insert(a[i], a[i]+1);
		cnt[a[i]]++;
	}
	while(q--){
		cinll(i,x);
		i--;
		cnt[a[i]]--;
		if(cnt[a[i]] == 0) is.erase(a[i], a[i]+1);
		cnt[x]++;	
		is.insert(x, x+1);
		a[i] = x;
		auto it = is.find(0);
		if(it == is.sets.end()) cout << 0 << endl;
		else cout << (*it).snd << endl;
		//for(auto [t,tt]: cnt) cout << t << " " << tt << endl;
	}
	return 0;
}