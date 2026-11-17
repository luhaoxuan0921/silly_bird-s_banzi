#include<bits/stdc++.h>
using namespace std;
const int N=2e5+5;

int n,q,dfn[N],dep[N],st[N][18],idx;
vector<int> e[N];

void dfs(int u,int fa){
	dfn[u]=++idx;
	st[idx][0]=fa;
	for(int v:e[u]) if(v!=fa){
		dep[v]=dep[u]+1;
		dfs(v,u);
	}
}

int dpn(int u,int v){
	return dep[u]<dep[v]?u:v;
}

int lca(int u,int v){
	if(u==v) return u;
	if(dfn[u]>dfn[v]) swap(u,v);
	int k=__lg(dfn[v]-dfn[u]);
	return dpn(st[dfn[u]+1][k],st[dfn[v]-(1<<k)+1][k]);
}

int main(){
    dfs(1,0);
    for(int j=1;j<18;j++){
    	for(int i=1;i+(1<<j)-1<=idx;i++){
    		st[i][j]=dpn(st[i][j-1],st[i+(1<<(j-1))][j-1]);
    	}
    }
}
