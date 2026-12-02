#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n, k);
	cinvll(a, n);
	set<ll> s;
	s.insert(0);
	while(k >= 0){
		ll now = *s.begin();
		s.erase(*s.begin());
		rep(i, a.size()) s.insert(now+a[i]);
		while(s.size() > k) s.erase(prev(s.end()));
		if(k == 0) cout << now << endl;
		k--;
	}
	return 0;
}