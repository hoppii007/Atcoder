#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

template<typename  M>
struct persistent_segment_tree {
	using T = typename M::value_type;
	// 各版のroot。roots[0]はすべて単位元の木
	vll roots;
	// val[i] := ノード i の値
	vector<T> val;
	// lch[i] := ノード i の左側の子供のノード番号
	// rch[i] := ノード i の右側の子供のノード番号
	vll lch, rch;
	// n := 対象の配列の長さ
	ll n;
	
	persistent_segment_tree(const vector<T>& a) {
		build_0();
		n = a.size();
		if(a.size() != 0) roots.pb(build(a, 0, n));
		else roots.pb(0);
	}

	// 版0を構築
	void build_0(){
		roots.pb(0);
		val.pb(M::e());
		lch.pb(0);
		rch.pb(0);
	}
	ll build(const vector<T>& a, ll nl, ll nr){
		ll now = val.size();
		val.pb(M::e());
		lch.pb(-1);
		rch.pb(-1);
		// 葉にたどり着いたら元の配列からその値を返す
		if(nr-nl == 1) {
			val[now] = a[nl];
			return now;
		}
		ll mid = (nl+nr)/2;
		lch[now] = build(a, nl, mid);
		rch[now] = build(a, mid, nr);
		val[now] = M::merge(val[lch[now]], val[rch[now]]);
		return now;
	}
};