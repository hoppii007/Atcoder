#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/tree/segment_tree.cpp"

ll op_min(ll a, ll b){ return min(a, b); }
ll e_min(){ return inf; }
using min_monoid = monoid<ll, op_min, e_min>;

int main(){
	cinll(n, q);
	vll l(n), r(n);
	l[0] = inf;
	rep(i,n-1) cin >> l[i+1];
	rep(i,n-1) cin >> r[i];
	r[n-1] = inf;

	segtree<min_monoid> stl(l);
	segtree<min_monoid> str(r);
	while(q--){
		cinll(s, t);
		s--; t--;
		if(s < t){
			// 直で行くか、一回左に振るか
			cout << min(r[s], l[s]+str.get(0,s)) << endl;
		}
		else{
			cout << min(l[s], r[s]+stl.get(s+1,n)) << endl;
		}
	}
	return 0;
}