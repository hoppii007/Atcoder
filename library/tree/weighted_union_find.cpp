#pragma once
/**
 * @brief 重み付き（ポテンシャル付き）Union-Find
 *
 * 各要素に値 x_i があり、「x_b − x_a = d」という差の制約を併合しながら、矛盾判定と差の取得を行う。
 *
 *   weighted_union_find uf(n) … 要素 0..n-1 で初期化
 *   uf.unite(a, b, d)        … x_b − x_a = d を追加。矛盾すれば false（何も変えない）、それ以外は true  ほぼ O(1)
 *   uf.is_same(a, b)         … a と b が同じグループか（差が決まっているか）  ほぼ O(1)
 *   uf.diff(a, b)            … x_b − x_a（同じグループのときだけ呼ぶ）  ほぼ O(1)
 *   uf.root(x)               … x のグループの根  ほぼ O(1)
 *   uf.weight(x)             … x_x − x_root(x)（根から見た x の値）  ほぼ O(1)
 *   uf.size(x)               … x のグループの要素数  ほぼ O(1)
 *   uf.size()                … グループ数  O(1)
 *
 * @note diff の向きは unite と同じ「b の値 − a の値」。区間和 [l, r] = d なら累積和で unite(l-1, r, d)
 * @note 値の和は |d| × 辺数 まで積み上がるので ll で持つ
 *
 * @code
 * weighted_union_find uf(n);
 * uf.unite(0, 1, 5);              // x_1 − x_0 = 5
 * uf.unite(1, 2, -2);             // x_2 − x_1 = −2
 * ll d = uf.diff(0, 2);           // 3
 * bool ok = uf.unite(0, 2, 4);    // false（x_2 − x_0 は 3 で決まっている）
 * @endcode
 */
struct weighted_union_find {
public:
	vll par;
	vll diff_weight;  // diff_weight[x] = x_x − x_par[x]
	vll count_size;
	ll count_group;

	weighted_union_find(int n) : par(n), diff_weight(n, 0), count_size(n, 1), count_group(n) {
		for (int i = 0; i < n; i++) par[i] = i;
	}

	ll root(ll x) {
		if (par[x] == x) return x;
		ll r = root(par[x]);
		// 親が根につながった後に、親の重み（親 − 根）を足し込む
		diff_weight[x] += diff_weight[par[x]];
		return par[x] = r;
	}

	ll weight(ll x) {
		root(x);
		return diff_weight[x];
	}

	bool unite(ll a, ll b, ll d) {
		ll ra = root(a);
		ll rb = root(b);
		if (ra == rb) return diff(a, b) == d;

		// x_rb − x_ra = d + weight(a) − weight(b)
		ll w = d + weight(a) - weight(b);
		if (count_size[ra] < count_size[rb]) {
			swap(ra, rb);
			w = -w;
		}
		// rb を ra の下に付ける（x_rb − x_ra = w）
		par[rb] = ra;
		diff_weight[rb] = w;
		count_size[ra] += count_size[rb];
		count_group--;
		return true;
	}

	bool is_same(ll a, ll b) {
		return root(a) == root(b);
	}

	ll diff(ll a, ll b) {
		return weight(b) - weight(a);
	}

	ll size(ll x) {
		return count_size[root(x)];
	}

	ll size() {
		return count_group;
	}
};
