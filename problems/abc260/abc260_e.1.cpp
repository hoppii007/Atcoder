#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
	cinll(n, m);
	cinvpll(p, n);
	rep(i,n) {
		p[i].fst--;
		p[i].snd--;
	}
	vvll table(m);
	rep(i, n) {
		table[p[i].fst].pb(i);
		table[p[i].snd].pb(i);
	}

	ll l = 0;
	ll r = 0;
	// 今含んでいる区間の個数
	ll cnt_itv = 0;
	// 今その区間の値をいくつ含んでいるか？
	vll cnt(n, 0);
	vll ans(m+2, 0);
	while(l < m){
		// [l,r)にはn個の区間全てを含まれるようになるまでrを伸ばす
		while(cnt_itv < n && r <= m){
			if(r == m) {
				r++;
				break;
			}
			for(ll t: table[r]){
				cnt[t]++;
				if(cnt[t] == 1) cnt_itv++;
			}
			r++;
		}
		//cout << "lr:" << l << " " << r << endl;
		// もう新しく含む区間がないなら終わり
		if(r > m) break;
		// [l,r)が初めて含んだ区間なので、答えの後ろに全部+1
		ans[r-l]++;
		ans[m-l+1]--;
		//cout << (r-l) << " " << (m-l+1) << endl;
		for(ll t: table[l]){
			cnt[t]--;
			if(cnt[t] == 0) cnt_itv--;
		}
		l++;
		chmax(r,l);
		//cout << "ngo" << endl;
	}
	rep(i, m+1) ans[i+1] += ans[i];
	rep(i, 1, m+1) cout << ans[i] << " "; 

	return 0;
}