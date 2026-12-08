#include <iostream>
#include <regex>
#include <fstream>
#include <vector>
#include <map>
#include <set>

using namespace std;

enum LineType {
    RELATIVE,
    BETWEEN,
};

class Point {
    public:
        int x;
        int y;

        Point(int x = 0, int y = 0) {
            this->x = x;
            this->y = y;
        }

        Point up()    { return Point(x, y - 1); }
        Point down()  { return Point(x, y + 1); }
        Point left()  { return Point(x - 1, y); }
        Point right() { return Point(x + 1, y); }
};

regex absolute_regex ("(\\w+) is at (\\d+),(\\d+)");
regex relative_regex ("(\\w+) is ([+-]\\d+),([+-]\\d+) from (\\w+)");
regex between_regex  ("(\\w+) is between (\\w+) and (\\w+)");

void part1(vector<string> input_lines);

Point get_point_simple(map<string, Point>& defined_points, map<string, string> definitions, string target_name);

int main() {
    string fname = "input.txt";
    ifstream input_file(fname);

    vector<string> input_lines;
    string line;
    while (getline(input_file, line))
        input_lines.push_back(line);

    part1(input_lines);

    return 0;
}

void part1(vector<string> input_lines) {
    map<string, Point> defined_points;
    map<string, string> definitions;

    smatch match;
    for (string line : input_lines) {
        if (
                !regex_search(line, match, absolute_regex)
                && !regex_search(line, match, relative_regex)
                && !regex_search(line, match, between_regex)
           ) {
            cerr << "line does not match: " << line << endl;
            exit(1);
        }

        definitions[match[1].str()] = line;
    }

    Point p = get_point_simple(defined_points, definitions, "SHOVEL");
    cout << p.x << "," << p.y << endl;
}

Point get_point_simple(map<string, Point>& defined_points, map<string, string> definitions, string target_name) {
    if (defined_points.count(target_name) == 1)
        return defined_points[target_name];

    string definition = definitions[target_name];
    smatch match;

    if (regex_search(definition, match, absolute_regex)) {
        int px = stoi(match[2].str());
        int py = stoi(match[3].str());
        Point p(px, py);
        defined_points[target_name] = p;
        return p;
    }

    vector<string> prerequisites;
    LineType line_type;
    if (regex_search(definition, match, relative_regex)) {
        line_type = RELATIVE;
        prerequisites.push_back(match[4].str());
    } else if (regex_search(definition, match, between_regex)) {
        line_type = BETWEEN;
        prerequisites.push_back(match[2].str());
        prerequisites.push_back(match[3].str());
    } else {
        cerr << "definition does not match: " << definition << endl;
        exit(1);
    }

    for (string name : prerequisites) {
        get_point_simple(defined_points, definitions, name);
    }

    int px, py;
    if (line_type == RELATIVE) {
        int dx = stoi(match[2].str());
        int dy = stoi(match[3].str());
        px = defined_points[prerequisites[0]].x + dx;
        py = defined_points[prerequisites[0]].y + dy;
    } else if (line_type == BETWEEN) {
        Point p1 = defined_points[prerequisites[0]];
        Point p2 = defined_points[prerequisites[1]];
        px = (p1.x + p2.x) / 2;
        py = (p1.y + p2.y) / 2;
    }
    Point p(px, py);
    defined_points[target_name] = p;
    return p;
}
