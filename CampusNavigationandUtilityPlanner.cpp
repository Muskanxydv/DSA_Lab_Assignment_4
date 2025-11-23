#include <bits/stdc++.h>
using namespace std;

struct Building{
    int id;
    string name;
    string location;
};

struct BSTNode{
    Building b;
    BSTNode *left,*right;
    BSTNode(Building x){ b=x; left=right=nullptr; }
};

struct AVLNode{
    Building b;
    AVLNode *left,*right;
    int height;
    AVLNode(Building x){ b=x; left=right=nullptr; height=1;}
};

BSTNode* insertBST(BSTNode* root, Building b){
    if(!root) return new BSTNode(b);
    if(b.id<root->b.id) root->left=insertBST(root->left,b);
    else root->right=insertBST(root->right,b);
    return root;
}

int height(AVLNode* n){ return n ? n->height : 0; }
int balance(AVLNode* n){
    if(!n) return 0;
    int lh = n->left ? height(n->left) : 0;
    int rh = n->right ? height(n->right) : 0;
    return lh - rh;
}

AVLNode* rotateRight(AVLNode* y){
    AVLNode* x=y->left;
    AVLNode* T=x->right;
    x->right=y; y->left=T;
    y->height=max(height(y->left),height(y->right))+1;
    x->height=max(height(x->left),height(x->right))+1;
    return x;
}

AVLNode* rotateLeft(AVLNode* x){
    AVLNode* y=x->right;
    AVLNode* T=y->left;
    y->left=x; x->right=T;
    x->height=max(height(x->left),height(x->right))+1;
    y->height=max(height(y->left),height(y->right))+1;
    return y;
}

AVLNode* insertAVL(AVLNode* node, Building b){
    if(!node) return new AVLNode(b);
    if(b.id<node->b.id) node->left=insertAVL(node->left,b);
    else node->right=insertAVL(node->right,b);
    node->height=1+max(height(node->left),height(node->right));
    int bf=balance(node);
    if(bf>1 && b.id<node->left->b.id) return rotateRight(node);
    if(bf<-1 && b.id>node->right->b.id) return rotateLeft(node);
    if(bf>1 && b.id>node->left->b.id){ node->left=rotateLeft(node->left); return rotateRight(node);}
    if(bf<-1 && b.id<node->right->b.id){ node->right=rotateRight(node->right); return rotateLeft(node);}
    return node;
}

void inorderBST(BSTNode* root){
    if(!root) return;
    inorderBST(root->left);
    cout<<root->b.id<<" "<<root->b.name<<" "<<root->b.location<<"\n";
    inorderBST(root->right);
}
void preorderBST(BSTNode* root){
    if(!root) return;
    cout<<root->b.id<<" "<<root->b.name<<" "<<root->b.location<<"\n";
    preorderBST(root->left);
    preorderBST(root->right);
}
void postorderBST(BSTNode* root){
    if(!root) return;
    postorderBST(root->left);
    postorderBST(root->right);
    cout<<root->b.id<<" "<<root->b.name<<" "<<root->b.location<<"\n";
}

void inorderAVL(AVLNode* root){
    if(!root) return;
    inorderAVL(root->left);
    cout<<root->b.id<<" "<<root->b.name<<" "<<root->b.location<<"\n";
    inorderAVL(root->right);
}
void preorderAVL(AVLNode* root){
    if(!root) return;
    cout<<root->b.id<<" "<<root->b.name<<" "<<root->b.location<<"\n";
    preorderAVL(root->left);
    preorderAVL(root->right);
}
void postorderAVL(AVLNode* root){
    if(!root) return;
    postorderAVL(root->left);
    postorderAVL(root->right);
    cout<<root->b.id<<" "<<root->b.name<<" "<<root->b.location<<"\n";
}

struct Edge{ int u,v,w; };
class Graph{
public:
    int V;
    vector<vector<int>> adjM;
    vector<vector<pair<int,int>>> adjL;
    Graph(int n){
        V=n;
        adjM.resize(n,vector<int>(n,INT_MAX));
        adjL.resize(n);
    }
    void addEdge(int u,int v,int w){
        adjM[u][v]=w; adjM[v][u]=w;
        adjL[u].push_back({v,w}); adjL[v].push_back({u,w});
    }
};

vector<int> dijkstraMatrix(Graph &g,int src){
    vector<int> dist(g.V,INT_MAX); dist[src]=0;
    set<pair<int,int>> s; s.insert({0,src});
    while(!s.empty()){
        auto it=*s.begin(); s.erase(s.begin());
        int u=it.second;
        for(int v=0;v<g.V;v++){
            if(g.adjM[u][v]!=INT_MAX && dist[v]>dist[u]+g.adjM[u][v]){
                s.erase({dist[v],v});
                dist[v]=dist[u]+g.adjM[u][v];
                s.insert({dist[v],v});
            }
        }
    }
    return dist;
}

struct subset{ int parent,rank; };
int findSet(vector<subset> &sub,int i){ return sub[i].parent!=i?(sub[i].parent=findSet(sub,sub[i].parent)):i; }
void unionSet(vector<subset> &sub,int x,int y){
    int xr=findSet(sub,x),yr=findSet(sub,y);
    if(sub[xr].rank<sub[yr].rank) sub[xr].parent=yr;
    else if(sub[xr].rank>sub[yr].rank) sub[yr].parent=xr;
    else { sub[yr].parent=xr; sub[xr].rank++; }
}
vector<Edge> kruskal(int V,vector<Edge> &edges){
    sort(edges.begin(),edges.end(),[](Edge a,Edge b){ return a.w<b.w; });
    vector<subset> sub(V);
    for(int i=0;i<V;i++){ sub[i].parent=i; sub[i].rank=0;}
    vector<Edge> res;
    for(auto e:edges){
        int x=findSet(sub,e.u),y=findSet(sub,e.v);
        if(x!=y){ res.push_back(e); unionSet(sub,x,y);}
    }
    return res;
}

struct ExprNode{
    string val;
    ExprNode *left,*right;
    ExprNode(string v){ val=v; left=right=nullptr;}
};
int evalExpr(ExprNode* root){
    if(!root->left && !root->right) return stoi(root->val);
    int l=evalExpr(root->left), r=evalExpr(root->right);
    if(root->val=="+") return l+r;
    if(root->val=="-") return l-r;
    if(root->val=="*") return l*r;
    if(root->val=="/") return l/r;
    return 0;
}

int main(){
    cout<<"2401840002 Muskan\n";
    BSTNode* bstRoot=nullptr;
    AVLNode* avlRoot=nullptr;
    vector<Building> buildings;
    int V;
    cout<<"Enter number of buildings (int): ";
    cin>>V;
    Graph g(V);
    vector<Edge> edges;

    while(true){
        cout<<"\n--- Campus Planner ---\n";
        cout<<"1 Add Building\n2 Tree Traversals\n3 Add Graph Edge\n4 Dijkstra\n5 Kruskal\n6 Expression Tree\n7 Exit\nEnter choice (int): ";
        int c; cin>>c;
        if(c==1){
            Building b;
            cout<<"Enter BuildingID (int): "; cin>>b.id;
            cout<<"Enter BuildingName (string): "; cin>>b.name;
            cout<<"Enter LocationDetails (string): "; cin>>b.location;
            buildings.push_back(b);
            bstRoot=insertBST(bstRoot,b);
            avlRoot=insertAVL(avlRoot,b);
        }
        else if(c==2){
            cout<<"Inorder BST:\n"; inorderBST(bstRoot);
            cout<<"Preorder BST:\n"; preorderBST(bstRoot);
            cout<<"Postorder BST:\n"; postorderBST(bstRoot);
            cout<<"Inorder AVL:\n"; inorderAVL(avlRoot);
            cout<<"Preorder AVL:\n"; preorderAVL(avlRoot);
            cout<<"Postorder AVL:\n"; postorderAVL(avlRoot);
        }
        else if(c==3){
            int u,v,w;
            cout<<"Enter edge from building index (int 0-based): "; cin>>u;
            cout<<"Enter edge to building index (int 0-based): "; cin>>v;
            cout<<"Enter weight (int): "; cin>>w;
            g.addEdge(u,v,w);
            edges.push_back({u,v,w});
        }
        else if(c==4){
            int s; cout<<"Enter source building index (int): "; cin>>s;
            vector<int> d=dijkstraMatrix(g,s);
            for(int i=0;i<V;i++) cout<<"Distance from "<<s<<" to "<<i<<" = "<<d[i]<<"\n";
        }
        else if(c==5){
            vector<Edge> mst=kruskal(V,edges);
            cout<<"Kruskal MST edges:\n";
            for(auto e:mst) cout<<e.u<<"-"<<e.v<<" w="<<e.w<<"\n";
        }
        else if(c==6){
            string expr;
            cout<<"Enter arithmetic expression in postfix (space separated): ";
            cin.ignore(); getline(cin,expr);
            stack<ExprNode*> st;
            stringstream ss(expr); string tok;
            while(ss>>tok){
                if(tok=="+"||tok=="-"||tok=="*"||tok=="/"){
                    ExprNode* r=st.top(); st.pop();
                    ExprNode* l=st.top(); st.pop();
                    ExprNode* n=new ExprNode(tok); n->left=l; n->right=r; st.push(n);
                }else st.push(new ExprNode(tok));
            }
            cout<<"Evaluated value: "<<evalExpr(st.top())<<"\n";
        }
        else break;
    }
}
