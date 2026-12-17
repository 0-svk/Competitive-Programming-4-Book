#include<bits/stdc++.h>
#define LSOne(s) ((s) & (-s))
using namespace std;
class FenWickTree{
    public:
    vector<int> ft;
    FenWickTree(int m){
        ft.assign(m+1, 0);
    }
    int rsq(int i){
        int s = 0;
        for(i; i>0; i -= LSOne(i)){
            s += ft[i];
        }
        return s;
    }
    int rsq(int i, int j){
        return rsq(j) - rsq(i-1);
    }
    void update(int i, int v){
        for(i; i<ft.size(); i += LSOne(i)){
            ft[i] += v;
        }
    }
    
};
int main(){
    vector<int>nums = {1,2,3,4,5};
    FenWickTree ft(5);
    for(int i=0; i<nums.size(); i++){
        ft.update(i+1, nums[i]);
    }
    cout<<ft.rsq(5)<<"\n";
    cout<<ft.rsq(2, 4);
    return 0;    
}