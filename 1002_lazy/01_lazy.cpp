#include <bits/stdc++.h>
using namespace std; 

typedef long long ll; 

//--------------------

vector<ll> values; 

vector<ll> tree; 
vector<ll> lazy; 

//--------------------

void pull (int idx){
    tree[idx] = tree[2*idx] + tree[2*idx+1]; 
}

void apply(int idx, int l, int r, ll delta){
    tree[idx] += delta * (r - l + 1); 
    lazy[idx] += delta; 
}
 
void push(int idx, int l, int r){

    if (l == r)         return; 
    if (lazy[idx] == 0) return; 

    int mid = (l+r)/2; 

    apply(2*idx, l, mid, lazy[idx]); 
    apply(2*idx+1, mid+1, r, lazy[idx]); 

    lazy[idx] = 0; 
}

//--------------------

void build(
    int idx, int l, int r 
){

    if (l == r){
        tree[idx] = values[l]; 
        return; 
    }

    int mid = (l+r)/2; 

    build(
        2*idx, l, mid 
    ); 

    build(
        2*idx+1, mid+1, r 
    ); 

    pull(idx); 
}

//--------------------

int ux, uy; 
ll  delta; 

void update(
    int idx, int l, int r 
){

    if (r < ux || uy < l) {
        return; 
    }

    if (ux <= l && r <= uy) {
        apply(idx, l, r, delta); 
        return; 
    }

    int mid = (l+r)/2; 

    push(idx, l, r); 

    update(2*idx, l, mid); 
    update(2*idx+1, mid+1, r); 

    pull(idx); 
}

//--------------------

int sx, sy; 

ll search(
    int idx, int l, int r 
){

    if (r < sx || sy < l){
        return 0; 
    }

    if (sx <= l && r <= sy){
        return tree[idx]; 
    }

    int mid    = (l+r)/2; 
    ll  result = 0; 

    push(idx, l, r); 

    result += search(
        2*idx, l, mid 
    ); 

    result += search(
        2*idx+1, mid+1, r 
    ); 

    return result; 
}

//--------------------

int main(){

    int n; 
    scanf("%d", &n); 

    values.resize(n); 
    tree.resize(4*n); // initial values do not matter
    lazy.assign(4*n, 0); 

    for(int i=0;i<n;i++){
        scanf("%lld", &values[i]); 
    }

    build(1, 0, n-1); 

    // below comes queries

}

