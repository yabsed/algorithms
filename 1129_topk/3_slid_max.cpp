#include <bits/stdc++.h>
using namespace std;

typedef long long ll; 

int length; 
deque<pair<int, ll>> q; 

void apply_time(int t){

    while(!q.empty() && q.front().first <= t-length){
        q.pop_front(); 
    }

}

void append_value(int t, ll value){

    apply_time(t); 

    // 가장 최근의 최댓값 보존 
    while(!q.empty() && q.back().second <= value){
        q.pop_back(); 
    }

    q.push_back({t, value}); 
}

pair<int, ll> max_value(){

    if (q.empty()){
        return {-1, -1}; 
    }

    return q.front(); 
}