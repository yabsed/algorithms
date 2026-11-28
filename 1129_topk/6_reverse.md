```c++
sort(v.begin(), v.end(), greater<>()); 

     set<ll, greater<>> s; 
multiset<ll, greater<>> ms;

     map<ll, ll, greater<>> m;
multimap<ll, ll, greater<>> mm;   

priority_queue<ll, vector<ll>, greater<>> pq; 
```

```c++

sort(v.begin(), v.end()); 

v.erase(
    unique(v.begin(), v.end()), 
    v.end()
); 
```


```c++

sort(v.begin(), v.end(), greater<>());

v.erase(
    unique(v.begin(), v.end()), 
    v.end()
); 
```