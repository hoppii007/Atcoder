#include "template.hpp"  // 先頭に置くこと（プリコンパイル済みヘッダが効く条件）

int main(){
    cinll(n,m);
    cinvvll(a, n, m);
    vll mo(m);
    rep(j, m) {
        mo[j] = a[0][j]%7;
        rep(i, n){
            if(a[i][j]%7 != mo[j]) {
                cout << "No" << endl;
                return 0;
            }
            if(i > 0 && a[i][j] != a[i-1][j]+7){
                cout << "No" << endl;
                return 0;
            }
        }
        if(mo[j] == 0) mo[j] = 7;
    }
    rep(i, n){
        rep(j, m-1) if(a[i][j] != a[i][j+1]-1){
            cout << "No" << endl;
            return 0;
        }
    }
    rep(i, m-1) if(mo[i]+1 != mo[i+1]) {
        cout << "No" << endl;
        return 0;
    }
    cout << "Yes" << endl;
    return 0;
}