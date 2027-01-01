#include <bits/stdc++.h>
using namespace std;
int main(){
    ios:: sync_with_stdio(false);
    cin.tie(nullptr);
    
    int t;
    cin>>t;
    while(t--){
        long long a, d, l, r, k;
        cin>>a>>d>>l>>r>>k;
        long long cur = a;
        long long ans = a;
        for(int i= 1; i<=k; i++){
            if(cur>=1&& cur<=r){
                cur=r+1;
            }
            ans = cur;
            cur += d;
        }
        cout << ans << '\n';
        }
        return 0;
}