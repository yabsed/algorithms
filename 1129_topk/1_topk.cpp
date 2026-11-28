#include <bits/stdc++.h>
using namespace std; 

typedef long long ll; 

vector<ll> topK(int k, vector<ll> values){

    nth_element(
        values.begin(), values.begin() + k, 
        values.end(), 
        greater<int>()
    ); 

    values.resize(k); 
    return values;    
}