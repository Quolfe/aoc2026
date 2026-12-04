#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

void part1(string);
void part2(string);
bool try_code(string, int);
bool compare_codes(string&, string&);

int main() {
    string fname = "input.txt";
    part1(fname);
    part2(fname);

    return 0;
}

void part1(string fname) {
    ifstream input_file(fname);
    if (!input_file.is_open()) {
        cerr << "Failed to open file" << endl;
        exit(1);
    }

    string line;
    vector<string> codes;

    while (getline(input_file, line)) {
        codes.push_back(line);
    }


    int total = 0;
    for (string code : codes) {
        for (int size = 1; size <= code.size(); size++) {
            if (!try_code(code, size))
                continue;
            total += size;
            break;
        }
    }
    cout << total << endl;
}

void part2(string fname) {
    ifstream input_file(fname);
    if (!input_file.is_open()) {
        cerr << "Failed to open file" << endl;
        exit(1);
    }

    string code;
    string line;

    while (getline(input_file, line)) {
        code.append(line);
    }

    int size;
    for (size = 1; size <= code.size(); size++) {
        if (!try_code(code, size))
            continue;
        break;
    }
    cout << size << endl;
}

bool try_code(string code, int split_size) {
    string prev_segment = code.substr(0, split_size);
    string curr_segment;
    int idx;
    for (idx = split_size; idx < code.size(); idx += split_size) {
        curr_segment = code.substr(idx, split_size);
        if (!compare_codes(prev_segment, curr_segment))
            return false;
        prev_segment = curr_segment;
    }
    return true;
}

bool compare_codes(string& a, string& b) {
    for (int i = 0; i < min(a.size(), b.size()); i++) {
        if (a[i] == '?' && b[i] != '?') {
            a[i] = b[i];
            continue;
        }
        if (a[i] != '?' && b[i] == '?') {
            b[i] = a[i];
            continue;
        }
        if (a[i] == '?' && b[i] == '?')
            continue;
        if (a[i] != b[i])
            return false;
    }
    return true;
}
