//DSU
#define ll int
class DSU
{
    public:
    vector <ll> parent,rnk;
    DSU(ll n)
    {
        parent.resize(n+5,0);
        rnk.resize(n+5,0);
        for(ll i=0;i<n+5;i++)
         parent[i]=i;
    }
    ll find_set(ll v)
    {
        if(parent[v]==v)
         return v;
        return parent[v]=find_set(parent[v]); 
    }
    void union_sets(ll a,ll b)
    {
        a=find_set(a);
        b=find_set(b);
        if(a!=b)
        {
            if(rnk[a]<rnk[b])
            swap(a,b);
            parent[b]=a; 
            if(rnk[a]==rnk[b])
             rnk[a]++; 
        }
    }
};

class Solution {
public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        DSU ds(n);
        vector <bool> ans;
        for(auto u:requests){
            int x=u[0],y=u[1];
            x=ds.find_set(x);
            y=ds.find_set(y);
            if(x==y){
                ans.push_back(true);
                continue;
            }
            bool flag=true;
            for(auto uu:restrictions){
                int p=ds.find_set(uu[0]);
                int q=ds.find_set(uu[1]);
                if((p==x and q==y) or (p==y and q==x)){
                    flag=false;
                    break;
                }
            }
            ans.push_back(flag);
            if(flag){
                ds.union_sets(x,y);
            }
        }
        return ans;
    }
};