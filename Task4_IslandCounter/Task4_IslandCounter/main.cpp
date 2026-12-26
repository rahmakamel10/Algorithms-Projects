// Island Counter: flood fill with BFS. 1 = land, 0 = water (4 directions)
#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

int bfs(vector<string>& g, int r, int c, char label) {
    int size = 0;
    queue<pair<int, int>> q;
    q.push({r, c});
    g[r][c] = label;  // mark as visited when pushed
    int dr[] = {-1, 1, 0, 0}, dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [x, y] = q.front();
        q.pop();
        size++;
        for (int k = 0; k < 4; k++) {
            int nx = x + dr[k], ny = y + dc[k];
            if (nx >= 0 && nx < (int)g.size() && ny >= 0 && ny < (int)g[nx].size() && g[nx][ny] == '1') {
                g[nx][ny] = label;
                q.push({nx, ny});
            }
        }
    }
    return size;
}

int main(int argc, char* argv[]) {
    string file = argc > 1 ? argv[1] : "grid.txt";
    ifstream in(file);
    if (!in) { cerr << "Cannot open " << file << "\n"; return 1; }
    vector<string> g;
    string line;
    while (in >> line) g.push_back(line);

    int count = 0, largest = 0;
    for (int r = 0; r < (int)g.size(); r++)
        for (int c = 0; c < (int)g[r].size(); c++)
            if (g[r][c] == '1') {
                char label = 'A' + count % 26;
                int size = bfs(g, r, c, label);
                count++;
                largest = max(largest, size);
                cout << "Island " << label << ": size " << size << "\n";
            }

    cout << "\nMap (~ = water):\n";
    for (const string& row : g) {
        for (char ch : row) cout << (ch == '0' ? '~' : ch) << ' ';
        cout << "\n";
    }
    cout << "\nNumber of islands: " << count << "\nLargest island: " << largest << "\n";
}
