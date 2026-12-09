#pragma once
#include "library/math/monoid.cpp"
/**
 * @brief 永続セグメント木（点更新・区間取得・範囲コピー。過去のどの版にも操作できる）
 *
 *   persistent_segment_tree<M> st(a) … 配列 a から構築し、それを版 0 とする  O(N)
 *   persistent_segment_tree<M> st(n) … 長さ n・全要素 M::e() を版 0 とする  O(1)
 *   st.change(t, i, x)        … 版 t の a[i] を x にした新しい版を作り、その版番号を返す  O(log N)
 *   st.copy(from, to, l, r)   … 版 to の [l, r) を版 from の [l, r) に差し替えた新しい版を作り、その版番号を返す  O(log N)
 *   st.get(t, l, r)           … 版 t の [l, r) の M::merge による集約（l == r なら M::e()）  O(log N)
 *   st.get(t, i)              … 版 t の a[i]  O(log N)
 *
 * @tparam M モノイド monoid<T, op, e>
 * @note 区間は半開区間 [l, r)（0-indexed）。版番号は作られた順の通し番号（版 0 が初期状態）
 * @note 元の版は書き換わらない。版同士の親子関係は持たないので、必要なら使う側で記録する
 * @note 1 回の change / copy で新規ノードが O(log N) 個増える。操作 Q 回で O(N + Q log N) 個
 * @note copy は区間をずらしたコピー（from の [l, r) → to の [l+d, r+d)）には使えない
 *
 * @code
 * ll op_sum(ll a, ll b){ return a + b; }
 * ll e_sum(){ return 0; }
 * using sum_monoid = monoid<ll, op_sum, e_sum>;
 *
 * persistent_segment_tree<sum_monoid> st(vll{1, 2, 3, 4});  // 版 0: 1 2 3 4
 * ll v1 = st.change(0, 1, 10);     // 版 1: 1 10 3 4
 * ll v2 = st.change(0, 2, 20);     // 版 2: 1 2 20 4（版 0 から分岐）
 * ll v3 = st.copy(v1, v2, 0, 2);   // 版 3: 1 10 20 4（版 2 の [0, 2) を版 1 のものに）
 * ll s = st.get(v3, 0, 4);         // 35
 * ll s0 = st.get(0, 0, 4);         // 10（版 0 は変わらない）
 * @endcode
 */
template<typename M>
struct persistent_segment_tree {
	using T = typename M::value_type;
	// roots[t] := 版 t の根のノード番号。roots[0] は初期状態
	vll roots;
	// val[v] := ノード v の値
	vector<T> val;
	// lch[v], rch[v] := ノード v の左・右の子のノード番号
	vll lch, rch;
	// n := 対象の配列の長さ
	ll n;

	persistent_segment_tree(ll n): n(n) {
		// ノード 0 は番兵：値 e、子は自分自身（どの区間でも全要素 e の部分木として振る舞う）
		roots.pb(create_node());
	}

	persistent_segment_tree(const vector<T>& a) {
		create_node();  // ノード 0（番兵）
		n = a.size();
		if(a.size() != 0) roots.pb(build(a, 0, n));
		else roots.pb(0);
	}

	/// @brief 値 e・子が番兵のノードを作り、その番号を返す
	ll create_node(){
		ll now = val.size();
		val.pb(M::e());
		lch.pb(0);
		rch.pb(0);
		return now;
	}

	/// @brief 配列 a から、区間 [nl, nr) を担当するノードを作り、その番号を返す
	ll build(const vector<T>& a, ll nl, ll nr){
		ll now = create_node();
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

	/**
	 * @brief 版 t の a[i] を x にした新しい版を作り、その版番号を返す
	 * 再帰（nl != -1）では「a[i] = x にした完成形の木で [nl, nr) を担当するノード」の番号を返す。
	 * prev は元の版で [nl, nr) を担当するノード。nl 以降の引数は内部用
	 */
	ll change(ll t, ll i, T x, ll nl=-1, ll nr=-1, ll prev=-1){
		if(nl == -1){
			roots.pb(change(t, i, x, 0, n, roots[t]));
			return roots.size()-1;
		}
		ll now = create_node();
		if(nr-nl == 1){
			val[now] = x;
			return now;
		}
		ll mid = (nl+nr)/2;
		if(i < mid){
			lch[now] = change(t, i, x, nl, mid, lch[prev]);
			rch[now] = rch[prev];
		}
		else {
			lch[now] = lch[prev];
			rch[now] = change(t, i, x, mid, nr, rch[prev]);
		}
		val[now] = M::merge(val[lch[now]], val[rch[now]]);
		return now;
	}

	/**
	 * @brief 版 t の [l, r) の集約を返す
	 * 再帰（nl != -1）では、区間 [nl, nr) を担当するノード now のうち [l, r) に入る部分の集約を返す。
	 * nl 以降の引数は内部用
	 */
	T get(ll t, ll l, ll r, ll nl=-1, ll nr=-1, ll now=-1){
		if(nl == -1){
			nl = 0;
			nr = n;
			now = roots[t];
		}
		if(r <= nl || nr <= l) return M::e();
		if(l <= nl && nr <= r) return val[now];

		ll mid = (nl+nr)/2;
		T l_val = get(t, l, r, nl, mid, lch[now]);
		T r_val = get(t, l, r, mid, nr, rch[now]);
		return M::merge(l_val, r_val);
	}

	/// @brief 版 t の a[i] を返す
	T get(ll t, ll i){ return get(t, i, i+1); }

	/**
	 * @brief 版 to の [l, r) を版 from の [l, r) に差し替えた新しい版を作り、その版番号を返す
	 * 再帰（nl != -1）では「完成形の木で [nl, nr) を担当するノード」の番号を返す。
	 * [nl, nr) が [l, r) の中なら from 側のノード now_f、外なら to 側のノード now_t をそのまま使い、
	 * 一部だけ重なるときだけ新しいノードを作る。nl 以降の引数は内部用
	 * @note 引数の順は (from, to)。to 側が土台で、[l, r) だけ from になる
	 */
	ll copy(ll from, ll to, ll l, ll r, ll nl=-1, ll nr=-1, ll now_f=-1, ll now_t=-1){
		if(nl == -1){
			roots.pb(copy(from, to, l, r, 0, n, roots[from], roots[to]));
			return roots.size()-1;
		}
		if(l <= nl && nr <= r) return now_f;
		if(r <= nl || nr <= l) return now_t;

		ll now = create_node();
		ll mid = (nl+nr)/2;
		lch[now] = copy(from, to, l, r, nl, mid, lch[now_f], lch[now_t]);
		rch[now] = copy(from, to, l, r, mid, nr, rch[now_f], rch[now_t]);
		val[now] = M::merge(val[lch[now]], val[rch[now]]);
		return now;
	}
};
