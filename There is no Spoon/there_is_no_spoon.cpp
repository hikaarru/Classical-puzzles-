#include <iostream>
#include <vector>
#include <string>

using namespace std;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int width, height;
    cin >> width >> height;

    vector<string> grid(height);
    for (int y = 0; y < height; y++)
        cin >> grid[y];

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (grid[y][x] != '0') continue;

            // Search right neighbour (same row, next '0' to the right)
            int rx = -1, ry = -1;
            for (int nx = x + 1; nx < width; nx++) {
                if (grid[y][nx] == '0') { rx = nx; ry = y; break; }
            }

            // Search bottom neighbour (same column, next '0' below)
            int bx = -1, by = -1;
            for (int ny = y + 1; ny < height; ny++) {
                if (grid[ny][x] == '0') { bx = x; by = ny; break; }
            }

            cout << x << " " << y << " "
                 << rx << " " << ry << " "
                 << bx << " " << by << endl;
        }
    }

    return 0;
}
