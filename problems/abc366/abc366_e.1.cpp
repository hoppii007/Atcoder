#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/tree/segment_tree.cpp"

vll fs(vll& x, ll d){
	ll n = x.size();
	sort(all(x));
	// x座標の基準となる点。
	ll rx = x[0]-d;
	rep(i, n) x[i] -= rx;
	multiset<ll> sx;
	rep(i, n) sx.insert(x[i]);
	// 現状のi以下のxの個数
	ll cntx = 0;
	// 現状の i から全xへの距離の総和
	ll fx = accumulate(all(x), 0LL);
	vll fxs;
	rep(i, x[n-1]+d+1){
		fxs.pb(fx);
		if(sx.count(i) > 0) cntx += sx.count(i);
		// 今から右に動く時、fxがどう変わるか?
		fx += cntx;
		fx -= (n-cntx);
	}
	return fxs;
}

ll op_sum(ll a, ll b){ return a + b; }
ll e_sum(){ return 0; }
using sum_monoid = monoid<ll, op_sum, e_sum>;

// ソート済み配列の中から、〇〇以下の個数を調べる
ll cnt(vll& a, ll t){
	return upper_bound(all(a), t) - a.begin();
}

int main(){
	cinll(n, d);
	vll x(n), y(n);
	rep(i, n) cin >> x[i] >> y[i];
	
	vll fxs = fs(x, d);
	vll fys = fs(y, d);
	
	sort(all(fxs));
	sort(all(fys));

	ll ans = 0;
	rep(i, fxs.size()){
		// 残り使える数値
		ll td = d-fxs[i];
		if(td < 0) continue;
		ans += cnt(fys, td);
	}
	cout << ans << endl;

	return 0;
}