#include <bits/stdc++.h>
using namespace std; 

typedef long long ll; 

int k; 
multiset <ll> hi, lo; 

void balance(){

    // lo ---(data)---> hi 
    while(!lo.empty() && hi.size() < k){
        auto it = prev(lo.end()); 

        hi.insert(*it); 
        lo.erase(it); 
    }

    // hi ---(data)---> lo
    while(k < hi.size()){
        auto it = hi.begin(); 

        lo.insert(*it); 
        hi.erase(it); 
    }

}

void insert(ll value){

    hi.insert(value); 
    balance(); 

}

void remove(ll value){

    auto ht = hi.find(value); 
    auto lt = lo.find(value); 

    if (ht != hi.end()){
        hi.erase(ht); 
    }
    else if (lt != lo.end()){
        lo.erase(lt); 
    }

    balance(); 

}

ll get_ith_largest(int rank) {
    return *prev(hi.end(), rank);
}

vector<ll> get_topK(){
    return vector<ll>(hi.rbegin(), hi.rend()); 
}