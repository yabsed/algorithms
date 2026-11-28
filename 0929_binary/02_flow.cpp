#include <bits/stdc++.h>
using namespace std; 

typedef long long ll; 

//===============

// const int INF = 1e9; 
// const int INF = INT_MAX; 

// const ll LINF = 1e18; 
// const ll LINF = LLONG_MAX; 

//===============

int n; // 노드의 갯수
int m; // 엣지의 갯수

int s, e; // start ---(flow)---> end

// 전제: 입력이 행복하게 0-based로 잘 들어옴

struct Edge {
    int to; 
    int revIdx; 
    ll cap; 
}; 

vector<vector<Edge>> adj; 

void append(int start, int end, ll cap){

    // 자기 자신으로 가는 간선은 무시
    if (start == end) return;   

    int startIdx = adj[start].size(); 
    int endIdx   = adj[end].size(); 

    adj[start].push_back({end, endIdx, cap}); 
    adj[end].push_back({start, startIdx, 0}); 
}

//===============

bool bfs(vector<int> &parent, vector<int> &parentEdge){

    // 부모 노드 초기화 
    parent.assign(n+5, -1); 
    parent[s] = s;

    // 부모 엣지 초기화 
    parentEdge.assign(n+5, -1);

    // queue 초기화
    queue<int> q; 
    q.push(s); 

    // BFS 돌리기 
    while(!q.empty()){

        // 원소 제거 
        int from = q.front(); 
        q.pop(); 

        // 경로 탐색 
        for(auto [to, revIdx, cap]: adj[from]){

            // cap > 0
            if (!cap) continue; 

            // 이미 방문했음
            if (parent[to] != -1) continue; 
            
            // BFS를 계속 이어간다
            parent    [to] = from; 
            parentEdge[to] = adj[to][revIdx].revIdx; 
            q.push(to); 
        
            if (to == e){
                return true; 
            }
        
        }
    
    }
    return false; 
}

ll getFlow(vector<int> &parent, vector<int> &parentEdge){

    ll flow = LLONG_MAX; 

    int to = e; 

    while(to != s){
    
        int from = parent    [to]; 
        int idx  = parentEdge[to]; 

        flow = min(
            flow, 
            adj[from][idx].cap 
        ); 

        to = from; 
    }
    return flow; 
}

ll exhaustFlow(vector<int> &parent, vector<int> &parentEdge){

    ll flow = getFlow(parent, parentEdge); 

    int to = e; 

    while(to != s){
    
        int from = parent    [to]; 
        int idx  = parentEdge[to]; 
        int revIdx = adj[from][idx].revIdx; 

        adj[from][idx] .cap -= flow; 
        adj[to][revIdx].cap += flow; 

        to = from; 
    }

    return flow; 
}

int main(){

    scanf("%d %d", &n, &m); 
    adj.assign(n, {}); 

    scanf("%d %d", &s, &e); 

    for(int i=0;i<m;i++){

        int start, end; 
        ll cap; 
        scanf("%d %d %lld", &start, &end, &cap); 

        append(start, end, cap); 
    }

    ll maxFlow = 0; 

    vector<int> parent; 
    vector<int> parentEdge; 

    while(bfs(parent, parentEdge)){
    
        maxFlow += exhaustFlow(parent, parentEdge); 
    
    }

    printf("%lld\n", maxFlow); 

}