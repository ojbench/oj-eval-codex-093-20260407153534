#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int N = 10;
    vector<vector<int>> a(N, vector<int>(N));
    int sr=-1, sc=-1;
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++){
            if(!(cin>>a[i][j])) return 0;
            if(a[i][j]==4){ sr=i; sc=j; }
        }
    }
    if(sr==-1){
        return 0;
    }
    // Directions: 0=Up,1=Right,2=Down,3=Left
    int dr[4] = {-1,0,1,0};
    int dc[4] = {0,1,0,-1};
    int dir = 0; // start facing up
    long long score = 0;

    // visited states by position and direction (dots don't affect movement decisions)
    bool vis[N][N][4];
    memset(vis, 0, sizeof(vis));

    auto inb = [&](int r,int c){ return r>=0 && r<N && c>=0 && c<N; };

    int r = sr, c = sc;
    while(true){
        if(vis[r][c][dir]){
            cout << "Silly Pacman";
            return 0;
        }
        vis[r][c][dir] = true;

        // Determine next direction by right-hand rule: right > straight > left > back
        int order[4] = {(dir+1)%4, dir, (dir+3)%4, (dir+2)%4};
        bool moved = false;
        for(int k=0;k<4;k++){
            int nd = order[k];
            int nr = r + dr[nd];
            int nc = c + dc[nd];
            if(!inb(nr,nc)) continue; // outside treated as wall
            if(a[nr][nc]==0) continue; // wall
            // move to (nr,nc) facing nd
            // check ghost
            if(a[nr][nc]==3){
                long long finalScore = score - 500;
                cout << finalScore;
                return 0;
            }
            // collect dot if present (2)
            if(a[nr][nc]==2){
                score += 2;
                a[nr][nc] = 1; // consumed
            }
            r = nr; c = nc; dir = nd; moved = true; break;
        }
        if(!moved){
            // No available move; treat as loop ended without ghost
            cout << "Silly Pacman";
            return 0;
        }
    }
}
