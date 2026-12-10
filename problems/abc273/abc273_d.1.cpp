#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include <algorithm>

int main(){
	cinll(h, w, rs, cs);
	map<ll,set<ll>> wi, wj;

	cinll(n);
	rep(i, n){
		cinll(r, c);
		wi[r].insert(c);
		wj[c].insert(r);
		wi[r].insert(0);
		wi[r].insert(w+1);
		wj[c].insert(0);
		wj[c].insert(h+1);
	}

	cinll(q);
	while(q--){
		cinchar(d);
		cinll(l);
		if(d == 'U'){
			if(wj.count(cs) > 0){
				ll nxt = *prev(wj[cs].lower_bound(rs));
				rs = max(nxt+1, rs-l);
			}
			else{
				rs = max(rs-l, 1LL);
			}
		}
		else if(d == 'D'){
			if(wj.count(cs) > 0){
				ll nxt = *wj[cs].upper_bound(rs);
				rs = min(nxt-1, rs+l);
			}
			else{
				rs = min(rs+l, h);
			}
		}
		else if(d == 'L'){
			if(wi.count(rs) > 0){
				ll nxt = *prev(wi[rs].lower_bound(cs));
				cs = max(nxt+1, cs-l);
			}
			else{
				cs = max(cs-l, 1LL);
			}
		}
		else{
			if(wi.count(rs) > 0){
				ll nxt = *wi[rs].upper_bound(cs);
				cs = min(nxt-1, cs+l);
			}
			else{
				cs = min(cs+l, w);
			}
		}
		cout << rs << " " << cs << endl;
	}

	return 0;
}