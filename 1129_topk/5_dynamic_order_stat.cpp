#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

// 등장 가능한 값들
vector<ll> values;

// 좌표 압축
int n;
vector<ll> idxToValue;
map<ll, int> valueToIdx;

// Fenwick Tree
vector<int> tree;
int total;

// 준비하기
void prepare(){

    idxToValue = values;

    sort(idxToValue.begin(), idxToValue.end());

    idxToValue.erase(
        unique(idxToValue.begin(), idxToValue.end()),
        idxToValue.end()
    );

    n = idxToValue.size();

    valueToIdx.clear();

    for(int idx = 0; idx < n; idx++){
        valueToIdx[idxToValue[idx]] = idx + 1;
    }

    tree.assign(n + 1, 0);
    total = 0;
}

// 빈도 업데이트
void update(ll value, int delta){

    int idx = valueToIdx.at(value);

    total += delta;

    while(idx <= n){
        tree[idx] += delta;
        idx += idx & (-idx);
    }
}

// 누적 빈도
int prefix(int idx){

    int result = 0;

    while(0 < idx){
        result += tree[idx];
        idx -= idx & (-idx);
    }

    return result;
}

// 삽입
void insert(ll value){
    update(value, 1);
}

// 삭제
void remove(ll value){
    update(value, -1);
}

// rank번째 최솟값
ll ith_smallest(int rank){

    // assume 1 <= rank <= total

    int idx = 0;
    int step = 1;

    while(step <= n / 2){
        step *= 2;
    }

    while(step > 0){

        int next = idx + step;

        if(next <= n && tree[next] < rank){
            rank -= tree[next];
            idx = next;
        }

        step /= 2;
    }

    return idxToValue[idx];
}

// rank번째 최댓값
ll ith_largest(int rank){
    return ith_smallest(total - rank + 1);
}