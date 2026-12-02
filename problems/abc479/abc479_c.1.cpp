#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n,w);
	cinvpll(ab, n);
	ll ans = 0;
	rep(state, 1LL << n){
		ll tw = 0;
		ll tv = 0;
		rep(i, n) if(state & (1LL << i)) {
			auto [v,b] = ab[i];
			tw += b;
			tv += v;
		}
		if(tw <= w) chmax(ans, tv);
	}
	cout << ans << endl;
	return 0;
}