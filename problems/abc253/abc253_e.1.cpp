#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）
#include "library/math/modll.cpp"

int main(){
	cinll(n, m, k);
	vector<vector<modll>> dpu(n+1, vector<modll>(m+1));
	vector<vector<modll>> dpl(n+1, vector<modll>(m+1));
	rep(j, 1, m+1) dpu[1][j] = m-j+1;
	rep(j, 1, m+1) dpl[1][j] = j;
	rep(i, 2, n+1){
		mrep(j, m, 1){
			if(j+1 <= m) dpu[i][j] += dpu[i][j+1];
			if(k == 0){
				dpu[i][j] += dpu[i-1][1];
			}
			else{
				if(j-k >= 1) dpu[i][j] += dpl[i-1][j-k];
				if(j+k <= m) dpu[i][j] += dpu[i-1][j+k];
			}
		}
		rep(j, 1, m+1){
			if(j-1 >= 1) dpl[i][j] += dpl[i][j-1];
			if(k == 0){
				dpl[i][j] += dpu[i-1][1];
			}
			else{
				if(j-k >= 1) dpl[i][j] += dpl[i-1][j-k];
				if(j+k <= m) dpl[i][j] += dpu[i-1][j+k];
			}
		}
	}
	cout << dpu[n][1] << endl;
	return 0;
}