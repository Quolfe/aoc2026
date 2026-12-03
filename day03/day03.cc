#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

class Grid {
    private:
        char *data;
        int h;
        int w;

        bool isValidPoint(int x, int y) {
            return x >= 0 && x < w && y >= 0 && y < h;
        }

    public:
        Grid(vector<string> data_lines) {
            w = data_lines[0].size();
            h = data_lines.size();

            data = (char*)malloc(w * h);

            for (int i = 0; i < data_lines.size(); i++) {
                string l = data_lines[i];
                if (l.size() != w) {
                    cerr << "Not all lines are the same w :(" << endl;
                    exit(1);
                }

                for (int j = 0; j < w; j++) {
                    data[i * h + j] = l[j];
                }
            }
        }

        char get(int x, int y) {
            if (!isValidPoint(x, y))
                return 0;
            return data[y * w + x];
        }

        int width() { return w; }
        int height() { return h; }
};

void part1(Grid);
void part2(Grid);

int main() {
    string fname = "input.txt";
    ifstream input_file(fname);
    if (!input_file.is_open()) {
        cerr << "Failed to open file" << endl;
        exit(1);
    }
    vector<string> input;
    string line;
    while (getline(input_file, line)) {
        input.push_back(line);
    }

    Grid g(input);

    part1(g);
    part2(g);

    return 0;
}

void part1(Grid g) {
    int total = 0;
    for (int x = 0; x < g.width(); x++) {
        for (int y = 0; y < g.height(); y++) {
            if (g.get(x, y) != '#') {
                continue;
            }

            for (int i = 1; i < min(g.width(), g.height()); i++) {
                char res;
                if ((res = g.get(x + i, y)) == 0) break;
                if (res != '#') continue;
                if ((res = g.get(x, y + i)) == 0) break;
                if (res != '#') continue;
                if ((res = g.get(x + i, y + i)) == 0) break;
                if (res != '#') continue;

                total++;
            }
        }
    }

    cout << total << endl;
}

void part2(Grid g) {
    int total = 0;
    char res;
    int x, y, i, dx, dy;
    for (x = 0; x < g.width(); x++) {
        for (y = 0; y < g.height(); y++) {
            if (g.get(x, y) != '#') {
                continue;
            }

            for (i = 1; i < max(g.width(), g.height()); i++) {
                for (dx = i; dx > 0; dx--) {
                    dy = i - dx;
                    if ((res = g.get(x + dx, y + dy)) == 0) continue;
                    if (res != '#') continue;
                    if ((res = g.get(x - dy, y + dx)) == 0) continue;
                    if (res != '#') continue;
                    if ((res = g.get(x + dx - dy, y + dy + dx)) == 0) continue;
                    if (res != '#') continue;

                    total++;
                }
            }
        }
    }

    cout << total << endl;
}
