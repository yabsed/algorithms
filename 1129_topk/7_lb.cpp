#include <bits/stdc++.h>
using namespace std; 

typedef long long ll; 

void test(){

    multiset<ll> s = {3,3,3,4,5};

    auto lt = s.lower_bound(3); 
    auto rt = s.upper_bound(3); 

    // 3 이상인 것 최솟값
    if (lt != s.end()){
        cout << (*lt) << endl; // 3
    }

    // 3 초과인 것 중 최솟값 
    if (rt != s.end()){
        cout << (*rt) << endl; // 4
    }

    // 3 미만인 것 중 최댓값
    if (lt != s.begin()){   
        cout << *prev(lt) << endl; // skip
    }
    
    // 3 이하인 것 중 최댓값 
    if (rt != s.begin()){
        cout << *prev(rt) << endl; // 3
    }

}