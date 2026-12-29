class Solution {
public:
    void dfs(int src,unordered_map<int,bool>&vis,int n,vector<vector<int>>&isConnected){
        vis[src]=true;
        int col=n;
        int row=src;
        for(int nbrindex=0;nbrindex<col;nbrindex++){
            int nbr=nbrindex;
            if(src!=nbr && isConnected[row][nbrindex]==1){
                if(!vis[nbr]){
                    dfs(nbr,vis,n,isConnected);
                }
            }
        }





    }
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n=isConnected.size();
        int count=0;
        unordered_map<int,bool>vis;
        for(int  i=0;i<n;i++){
            if(!vis[i]){
                dfs(i,vis,n,isConnected);
                count++;
            }
        }
        return count;
        
    }
};