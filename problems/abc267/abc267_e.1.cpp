#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/tree/segment_tree.cpp"
#include "library/math/random.cpp"

pll op_min(pll a, pll b){ return min(a, b); }
pll e_min(){ return {inf,-1}; }
using min_monoid = monoid<pll, op_min, e_min>;

// O(N! * (N+M))
ll greedy(ll n, ll m, vll& a, vvll& nexts){
	// 頂点をすべて削除することを考えて、その最小コスト
	// この順番に頂点を削除することを考える
	vll p(n);
	rep(i, n) p[i] = i;
	ll ans = inf;

	//順列全列挙
	//列挙するvectorは昇順sortしてから使ってね
	do{
		ll cost = -inf;
		vb is_del(n, false);
		rep(i, n){
			ll c = 0;
			is_del[p[i]] = true;
			for(ll nxt: nexts[p[i]]) if(is_del[nxt] == false){
				c += a[nxt];
			}
			chmax(cost, c);
		}
		chmin(ans, cost);
	}while(next_permutation(all(p)));
	return ans;
}

ll solve(ll n, ll m, vll& a, vvll& nexts){

	segtree<min_monoid> st(n);
	vb is_del(n, false);
	ll del = 0;
	rep(i, n){
		ll t = 0;
		for(ll nxt: nexts[i]) t += a[nxt];
		st.change(i, {t, i});
	}
	ll ans = 0;
	while(del < n){
		auto [c, i] = st.get(0, n);
		chmax(ans, c);
		// 頂点 i を削除
		is_del[i] = true;
		st.change(i, {inf,i});
		del++;
		for(ll nxt: nexts[i]) if(is_del[nxt] == false){
			st.change(nxt, {st.get(nxt).fst-a[i], nxt});
		}
	}
	return ans;
}

int main(){
	cinll(n, m);
	cinvll(a, n);

	cing_ud_uw(nexts, edges, eidx, n, m);

	//cout << solve(n,m,a,nexts) << " " << greedy(n,m,a,nexts) << endl;
	cout << solve(n,m,a,nexts) << endl;
	// rep(_, 10){
	// 	ll n = randll(1,20);
	// 	ll m = randll(0, n*(n-1)/2+1);
	// 	vpll ps;
	// 	rep(i, n) rep(j, i+1, n) ps.pb({i,j});
	// 	shuffle(all(ps), rndmt);
	// 	vll u(m), v(m);
	// 	rep(i, m) {
	// 		u[i] = ps[i].fst;
	// 		v[i] = ps[i].snd;
	// 	}
	// 	vvll nexts(n);
	// 	rep(i, m){
	// 		nexts[u[i]].pb(v[i]);
	// 		nexts[v[i]].pb(u[i]);
	// 	}
	// 	vll a(n);
	// 	rep(i, n) a[i] = randll(1, 1000000001);

	// 	if(solve(n,m,a,nexts) != greedy(n,m,a,nexts)) {
	// 		cout << n << " " << m << endl;
	// 		cout << a << endl;
	// 		rep(i, m) cout << u[i]+1 << " " << v[i]+1 << endl;
	// 		cout << "----" << endl;
	// 	}
	// }

	
	return 0;
}