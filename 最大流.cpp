#include<bits/stdc++.h>
using namespace std;
using ll=long long;
const int V=105;
const int E=5e3+5;

template<typename T> struct FlowGraph{
	int s,t,vtot;
	int head[V],cur[V],etot;
	int dis[V];

	struct Edge{
		int v,nxt;
		T f;
	}e[E+E];

	void add_edge(int u,int v,T f,T f2=0){
		e[etot]={v,head[u],f},head[u]=etot++;
		e[etot]={u,head[v],f2},head[v]=etot++;
	}

	bool bfs(){
		memset(dis+1,0,vtot*sizeof(int));
		for(int i=1;i<=vtot;i++)
			cur[i]=head[i];
		queue<int> q;
		q.push(s);
		dis[s]=1;
		while(!q.empty()){
			int u=q.front();
			q.pop();
			for(int i=head[u];~i;i=e[i].nxt){
				if(e[i].f&&!dis[e[i].v]){
					int v=e[i].v;
					dis[v]=dis[u]+1;
					if(v==t) return true;
					q.push(v);
				}
			}
		}
		return false;
	}

	T dfs(int u,T m){
		if(u==t) return m;
		T flow=0;
		for(int i=cur[u];~i;cur[u]=i=e[i].nxt){
			if(e[i].f&&dis[e[i].v]==dis[u]+1){
				T f=dfs(e[i].v,min(m,e[i].f));
				e[i].f-=f;
				e[i^1].f+=f;
				m-=f;
				flow+=f;
				if(!m) break;
			}
		}
		if(!flow) dis[u]=-1;
		return flow;
	}

	T dinic(){
		T flow=0;
		while(bfs())
			flow+=dfs(s,numeric_limits<T>::max());
		return flow;
	}

	void init(int s_,int t_,int vtot_){
		s=s_,t=t_,vtot=vtot_,etot=0;
		for(int i=1;i<=vtot;i++)
			head[i]=-1;
	}
};

int n,m,s,t;
FlowGraph<ll> g;

int main(){
	scanf("%d%d%d%d",&n,&m,&s,&t);
	g.init(s,t,n);
	for(int i=1,u,v,w;i<=m;i++){
		scanf("%d%d%d",&u,&v,&w);
		g.add_edge(u,v,w);
	}
	printf("%lld\n",g.dinic());
}