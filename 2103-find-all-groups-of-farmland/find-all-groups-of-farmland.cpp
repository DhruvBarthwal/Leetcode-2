class Solution {
public:
int n, m;
vector<pair<int,int>> dis = {{1,0},{0,1},{-1,0},{0,-1}};
void dfs(int i, int j, int &minX, int &minY, int &maxiX, int &maxiY,vector<vector<int>>&land){
    land[i][j] = 0;

    minX = min(minX,i);
    minY = min(minY,j);
    maxiX = max(maxiX,i);
    maxiY = max(maxiY,j);

    for(auto &[dx,dy] : dis){
        int x = i + dx;
        int y = j + dy;

        if(x >= 0 && x <n && y>=0 && y<m && land[x][y] == 1){
            dfs(x,y,minX,minY,maxiX,maxiY,land);
        }
    }
}
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        n = land.size();
        m = land[0].size();
        vector<vector<int>>ans;
        for(int i = 0; i< n;i++){
            for(int j = 0;j<m;j++){
                if(land[i][j] == 1){
                    int maxX = 0, minX = n, maxY= 0, minY = m;
                    dfs(i,j,minX,minY,maxX, maxY,land);
                    ans.push_back({minX,minY,maxX,maxY});
                }
            }
        }
        return ans;
    }
};