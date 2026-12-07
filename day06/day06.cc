#include <iostream>
#include <fstream>
#include <map>
#include <set>
#include <vector>
#include <cmath>

using namespace std;

int farthest = 1;

class Point {
    public:
        int x;
        int y;

        Point(int x = 0, int y = 0) {
            this->x = x;
            this->y = y;
        }

        Point up() {
            return Point(x, y - 1);
        }
        Point down() {
            return Point(x, y + 1);
        }
        Point left() {
            return Point(x - 1, y);
        }
        Point right() {
            return Point(x + 1, y);
        }

        void assign(const Point& other) {
            x = other.x;
            y = other.y;
        }
        void assign(int x, int y) {
            this->x = x;
            this->y = y;
        }
};

class Grid {
    private:
        int *data;
        int h;
        int w;

    public:
        Grid(int width, int height) {
            w = width;
            h = height;
            data = (int*)malloc(w * h * sizeof(int));
            for (int x = 0; x < w; x++)
                for (int y = 0; y < h; y++)
                    set(x, y, 0);
        }

        int get(int x, int y) {
            if (!is_valid(x, y))
                return 0;
            return data[y * w + x];
        }
        int get(Point p) {
            return get(p.x, p.y);
        }

        void set(int x, int y, int val) {
            if (!is_valid(x, y))
                return;
            data[y * w + x] = val;
        }
        void set(Point p, int val) {
            set(p.x, p.y, val);
        }

        bool is_valid(int x, int y) {
            return x >= 0 && x < w && y >= 0 && y < h;
        }
        bool is_valid(Point p) {
            return is_valid(p.x, p.y);
        }

        int width() { return w; }
        int height() { return h; }

        void print() {
            for (int y = 0; y < h; y++) {
                for (int x = 0; x < w; x++) {
                    cout << get(x, y);
                }
                cout << endl;
            }
        }
};

void part1(vector<string> input);
void part2(vector<string> input);

map<int, set<int>> parse_input(vector<string> input_lines);
bool construct_grid(map<int, set<int>> nodes, set<int> used_points, Grid& grid, Point p);
bool check_grid(Grid& g);

int x_offset, y_offset;

int main() {
    string fname = "input.txt";
    ifstream input_file(fname);
    if (!input_file.is_open()) {
        cerr << "Failed to open input file" << endl;
        exit(1);
    }

    string line;
    vector<string> input_lines;
    while (getline(input_file, line))
        input_lines.push_back(line);

    part1(input_lines);
    part2(input_lines);

    return 0;
}

void part1(vector<string> input_lines) {
    auto input = parse_input(input_lines);

    vector<int> nums_to_remove;
    while (input.size() > 1) {
        for (auto iter = input.begin(); iter != input.end(); iter++) {
            if (iter->second.size() <= 2)
                nums_to_remove.push_back(iter->first);
        }
        for (int n : nums_to_remove)
            input.erase(n);
        for (auto input_iter = input.begin(); input_iter != input.end(); input_iter++) {
            set<int>& tos = input_iter->second;
            for (int n : nums_to_remove)
                tos.erase(n);
        }
        nums_to_remove.clear();
    }

    for (auto iter = input.begin(); iter != input.end(); iter++) {
        cout << iter->first << endl;
    }
}

void part2(vector<string> input_lines) {
    auto input = parse_input(input_lines);

    int side_length = (int)sqrt(input.size());

    Grid grid(side_length, side_length);
    int starting_val = -1;
    bool res = false;
    for (auto iter = input.begin(); iter != input.end(); iter++) {
        if (iter->second.size() <= 2) {
            starting_val = iter->first;
            grid.set(0, 0, starting_val);
            set<int> used_points;
            used_points.insert(starting_val);
            if ((res = construct_grid(input, used_points, grid, Point(1, 0))))
                break;
        }
    }

    for (int x = 0; x < grid.width(); x++) {
        for (int y = 0; y < grid.width(); y++) {
            if (grid.get(x, y) == 2026) {
                cout << "" << x + x_offset << "," << y + y_offset << endl;
            }
        }
    }
}

map<int, set<int>> parse_input(vector<string> input_lines) {
    map<int, set<int>> res;
    int cur_idx;
    int dash_idx;
    int comma_idx;
    int to, from;
    for (string line : input_lines) {
        dash_idx = line.find('-');
        from = stoi(line.substr(0, dash_idx));
        if (res.count(from) == 0) {
            set<int> new_vec;
            res[from] = new_vec;
        }
        cur_idx = dash_idx + 1;
        comma_idx = cur_idx + 1;
        while (comma_idx != string::npos) {
            comma_idx = line.find(',', cur_idx);
            if (comma_idx != string::npos)
                to = stoi(line.substr(cur_idx, comma_idx - cur_idx));
            else
                to = stoi(line.substr(cur_idx));
            res[from].insert(to);
            if (res.count(to) == 0) {
                set<int> new_vec{from};
                res[to] = new_vec;
            } else {
                res[to].insert(from);
            }
            cur_idx = comma_idx + 1;
        }
    }
    return res;
}

bool construct_grid(map<int, set<int>> nodes, set<int> used_points, Grid& grid, Point p) {
    if (!grid.is_valid(p.right()) && !grid.is_valid(p.down())) {
        set<int> up_neighbors = nodes[grid.get(p.up())];
        set<int> left_neighbors = nodes[grid.get(p.left())];
        bool good = false;
        for (auto iter = up_neighbors.begin(); iter != up_neighbors.end(); iter++) {
            if (left_neighbors.count(*iter) == 1 && used_points.count(*iter) != 1) {
                grid.set(p, *iter);
                if (check_grid(grid)) {
                    good = true;
                    break;
                }
            }
        }
        return good;
    }
    Point next;
    if (grid.is_valid(p.down().left())) {
        next.assign(p.down().left());
    } else {
        next.assign(p.x + p.y + 1, 0);
        while (!grid.is_valid(next))
            next.assign(next.down().left());
    }
    if (grid.is_valid(p.left()) && grid.is_valid(p.up())) {
        set<int> up_neighbors = nodes[grid.get(p.up())];
        set<int> left_neighbors = nodes[grid.get(p.left())];
        for (auto iter = up_neighbors.begin(); iter != up_neighbors.end(); iter++) {
            if (left_neighbors.count(*iter) != 1 || used_points.count(*iter) == 1)
                continue;
            set<int> new_used_points = used_points;
            new_used_points.insert(*iter);
            grid.set(p, *iter);
            if (construct_grid(nodes, new_used_points, grid, next))
                return true;
        }
    } else if (grid.is_valid(p.left())) {
        set<int> neighbors = nodes[grid.get(p.left())];
        for (auto iter = neighbors.begin(); iter != neighbors.end(); iter++) {
            if (used_points.count(*iter) == 1)
                continue;
            set<int> new_used_points = used_points;
            new_used_points.insert(*iter);
            grid.set(p, *iter);
            if (construct_grid(nodes, new_used_points, grid, next))
                return true;
        }
    } else if (grid.is_valid(p.up())) {
        set<int> neighbors = nodes[grid.get(p.up())];
        for (auto iter = neighbors.begin(); iter != neighbors.end(); iter++) {
            if (used_points.count(*iter) == 1)
                continue;
            set<int> new_used_points = used_points;
            new_used_points.insert(*iter);
            grid.set(p, *iter);
            if (construct_grid(nodes, new_used_points, grid, next))
                return true;
        }
    }
    grid.set(p, 0);
    return false;
}

bool check_grid(Grid& g) {
    x_offset = 0;
    y_offset = 0;
    for (int x = 0; x < g.width(); x++) {
        for (int y = 0; y < g.width(); y++) {
            if (g.get(x, y) == 1) {
                x_offset = 47 - x;
                y_offset = 30 - y;
                break;
            }
        }
    }
    for (int x = 0; x < g.width(); x++) {
        for (int y = 0; y < g.width(); y++) {
            if (g.get(x, y) == 2 && (x + x_offset != 29 || y + y_offset != 59)) return false;
            if (g.get(x, y) == 3 && (x + x_offset != 56 || y + y_offset != 35)) return false;
        }
    }
    return true;
}
