#include <bits/stdc++.h>
using namespace std; 

typedef long long ll; 

// topK 
int k; 

// min heap
priority_queue<ll, vector<ll>, greater<ll>> pq; 

void insert(ll value){

    // fill until k-th element
    if (pq.size() < k){
        pq.push(value); 
    }

    // replace smallest
    else if (pq.top() < value){
        pq.pop(); 
        pq.push(value); 
    }
}


