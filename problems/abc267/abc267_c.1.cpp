#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/prefix_sum.cpp"

int main(){
	cinll(n, m);
	cinvll(a, n);
	vll ra = prefix_sum(a);
	ll total = 0;
	rep(i, m) total += a[i]*(i+1);
	ll ans = -inf;
	rep(i, n-m+1) {
		chmax(ans, total);
		if(i == n-m) break;
		total -= a[i];
		total += a[i+m]*m;
		total -= ra[i+m]-ra[i+1];
	}
	cout << ans << endl;
	return 0;
}