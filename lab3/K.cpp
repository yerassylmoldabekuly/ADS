#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main(){
    int t;
    cin >> t;

    vector<int> queries(t);

    for(int i = 0; i < t; ++i){
        cin >> queries[i];
    }

    int n, m;
    cin >> n >> m;

    unordered_map<int, pair<int, int>> position;

    for(int i = 0; i < n; ++i){
        for(int j = 0; j < m; ++j){
            int x;
            cin >> x;

            position[x] = {i, j};
        }
    }

    for(int x : queries){

        if(position.find(x) == position.end()){
            cout << -1 << '\n';
        }
        else{
            cout << position[x].first << " "
                 << position[x].second << '\n';
        }
    }

    return 0;
}