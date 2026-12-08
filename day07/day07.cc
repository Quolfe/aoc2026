#include <iostream>
#include <regex>
#include <fstream>
#include <vector>
#include <map>
#include <set>

using namespace std;

class Point {
    public:
        int x;
        int y;

        Point(int x = 0, int y = 0) {
            this->x = x;
            this->y = y;
        }

        void assign(Point other) {
            x = other.x;
            y = other.y;
        }
};

void part1(vector<string> input_lines);
void part2(vector<string> input_lines);

Point get_point_p1(map<string, string> definitions, map<string, Point>& points, string name);
bool get_point_p2(map<string, vector<string>> definitions, set<string> call_stack, map<string, Point>& points, string name);

regex at_regex("(\\w+) is at (\\d+),(\\d+)");
regex from_regex("(\\w+) is ([+-]\\d+),([+-]\\d+) from (\\w+)");
regex between_regex("(\\w+) is between (\\w+) and (\\w+)");

int main() {
    string fname = "input.txt";
    ifstream input_file(fname);

    string line;
    vector<string> lines;
    while (getline(input_file, line))
        lines.push_back(line);

    part1(lines);
    part2(lines);

    return 0;
}

void part1(vector<string> input_lines) {
    map<string, string> definitions;

    smatch matches;
    for (string line : input_lines) {
        regex_search(line, matches, at_regex) || regex_search(line, matches, from_regex) || regex_search(line, matches, between_regex);
        string name = matches[1].str();
        definitions[name] = line;
    }

    map<string, Point> points;

    Point p = get_point_p1(definitions, points, "SHOVEL");
    cout << p.x << "," << p.y << endl;
}

void part2(vector<string> input_lines) {
    map<string, vector<string>> definitions;

    smatch matches;
    for (string line : input_lines) {
        if (regex_search(line, matches, between_regex)) {
            string names[3] = {matches[1].str(), matches[2].str(), matches[3].str()};
            for (string name : names) {
                if (definitions.count(name) == 0) {
                    vector new_vec{line};
                    definitions[name] = new_vec;
                } else {
                    if (name.compare(matches[1].str()) == 0)
                        definitions[name].insert(definitions[name].begin(), line);
                    else
                        definitions[name].push_back(line);
                }
            }
        } else if (regex_search(line, matches, from_regex)) {
            string names[2] = {matches[1].str(), matches[4].str()};
            for (string name : names) {
                if (definitions.count(name) == 0) {
                    vector new_vec{line};
                    definitions[name] = new_vec;
                } else {
                    if (name.compare(matches[1].str()) == 0)
                        definitions[name].insert(definitions[name].begin(), line);
                    else
                        definitions[name].push_back(line);
                }
            }
        } else {
            regex_search(line, matches, at_regex);
            string name = matches[1].str();
            if (definitions.count(name) == 0) {
                vector new_vec{line};
                definitions[name] = new_vec;
            } else {
                definitions[name].insert(definitions[name].begin(), line);
            }
        }
    }

    map<string, Point> points;
    set<string> call_stack;
    Point p = get_point_p2(definitions, call_stack, points, "X");
    cout << p.x << "," << p.y << endl;
}

Point get_point_p1(map<string, string> definitions, map<string, Point>& points, string name) {
    smatch matches;
    if (regex_search(definitions[name], matches, at_regex)) {
        int x = stoi(matches[2].str());
        int y = stoi(matches[3].str());
        points[name] = Point(x, y);
    } else if (regex_search(definitions[name], matches, from_regex)) {
        string from_str = matches[4].str();
        Point from;
        if (points.count(from_str) == 0)
            from.assign(get_point_p1(definitions, points, from_str));
        int dist_x = stoi(matches[2].str());
        int dist_y = stoi(matches[3].str());
        points[name] = Point(from.x + dist_x, from.y + dist_y);
    } else if (regex_search(definitions[name], matches, between_regex)) {
        string p1_str = matches[2].str();
        string p2_str = matches[3].str();
        Point p1;
        Point p2;
        if (points.count(p1_str) == 0) {
            p1.assign(get_point_p1(definitions, points, p1_str));
        } else {
            p1.assign(points[p1_str]);
        }
        if (points.count(p2_str) == 0) {
            p2.assign(get_point_p1(definitions, points, p2_str));
        } else {
            p2.assign(points[p2_str]);
        }
        points[name] = Point((p1.x + p2.x) / 2, (p1.y + p2.y) / 2);
    } else {
        cerr << "Line doesn't match any of them: " << definitions[name] << endl;
        exit(1);
    }
    return points[name];
}

bool get_point_p2(map<string, vector<string>> definitions, set<string> call_stack, map<string, Point>& points, string name) {
    cout << name << endl;
    vector<string> definition_lines = definitions[name];
    for (string line : definition_lines) {
        smatch matches;
        if (regex_search(line, matches, at_regex)) {
            int x = stoi(matches[2].str());
            int y = stoi(matches[3].str());
            points[name] = Point(x, y);
            break;
        } else if (regex_search(line, matches, from_regex)) {
            string str1 = matches[1].str();
            string str2 = matches[4].str();

            if (name.compare(str1) == 0) {
                Point from;
                if (points.count(str2) == 0) {
                    if (call_stack.count(str2) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str2)) from.assign(points[str2]); else continue;
                    call_stack.erase(name);
                } else {
                    from.assign(points[str2]);
                }
                int dist_x = stoi(matches[2].str());
                int dist_y = stoi(matches[3].str());
                points[name] = Point(from.x + dist_x, from.y + dist_y);
                break;
            } else if (name.compare(str2) == 0) {
                Point from;
                if (points.count(str1) == 0) {
                    if (call_stack.count(str1) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str1)) from.assign(points[str1]); else continue;
                    call_stack.erase(name);
                } else {
                    from.assign(points[str1]);
                }
                int dist_x = stoi(matches[2].str());
                int dist_y = stoi(matches[3].str());
                points[name] = Point(from.x - dist_x, from.y - dist_y);
                break;
            }
        } else if (regex_search(line, matches, between_regex)) {
            string str1 = matches[1].str();
            string str2 = matches[2].str();
            string str3 = matches[3].str();
            if (name.compare(str1) == 0) {
                Point p1;
                Point p2;
                if (points.count(str2) == 0) {
                    if (call_stack.count(str2) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str2)) p1.assign(points[str2]); else continue;
                    call_stack.erase(name);
                } else {
                    p1.assign(points[str2]);
                }
                if (points.count(str3) == 0) {
                    if (call_stack.count(str3) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str3)) p2.assign(points[str3]); else continue;
                    call_stack.erase(name);
                } else {
                    p2.assign(points[str3]);
                }
                points[name] = Point((p1.x + p2.x) / 2, (p1.y + p2.y) / 2);
                break;
            } else if (name.compare(str2) == 0) {
                Point p1;
                Point p2;
                if (points.count(str1) == 0) {
                    if (call_stack.count(str1) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str1)) p1.assign(points[str1]); else continue;
                    call_stack.erase(name);
                } else {
                    p1.assign(points[str1]);
                }
                if (points.count(str3) == 0) {
                    if (call_stack.count(str3) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str3)) p2.assign(points[str3]); else continue;
                    call_stack.erase(name);
                } else {
                    p2.assign(points[str3]);
                }
                points[name] = Point(p1.x - (p2.x - p1.x), p1.y - (p2.y - p1.y));
                break;
            } else if (name.compare(str3) == 0) {
                Point p1;
                Point p2;
                if (points.count(str1) == 0) {
                    if (call_stack.count(str3) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str1)) p1.assign(points[str1]); else continue;
                    call_stack.erase(name);
                } else {
                    p1.assign(points[str1]);
                }
                if (points.count(str2) == 0) {
                    if (call_stack.count(str2) == 1) continue;
                    call_stack.insert(name);
                    if (get_point_p2(definitions, call_stack, points, str2)) p2.assign(points[str2]); else continue;
                    call_stack.erase(name);
                } else {
                    p2.assign(points[str2]);
                }
                points[name] = Point(p1.x + (p1.x - p2.x), p1.y + (p1.y - p2.y));
                break;
            }
        } else {
            cerr << "Line doesn't match any of them: " << line << endl;
            exit(1);
        }
    }
    if (points.count(name) == 1) {
        cout << name << ": (" << points[name].x << ", " << points[name].y << ")" << endl;
        return true;
    } else {
        return false;
    }
}
