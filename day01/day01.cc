#include <iostream>
#include <fstream>
#include <unordered_map>
#include <utility>
#include <climits>

using namespace std;

void part1(string);
void part2(string);

int main() {
    string file_name = "input.txt";
    part1(file_name);
    part2(file_name);

    return 0;
}

void part1(string file_name) {
    ifstream input_file(file_name);
    if (!input_file.is_open()) {
        cerr << "Failed to open file" << endl;
        exit(1);
    }


    unordered_map<int, int> nums;

    string line;
    int n;
    while (getline(input_file, line)) {
        n = stoi(line);
        nums[n]++;
    }

    pair<int, int> top_nums[3];

    pair<int, int> curr_num, temp;
    for (auto it = nums.begin(); it != nums.end(); it++) {
        curr_num = make_pair(it->first, it->second);
        for (int i = 0; i < 3; i++) {
            if (curr_num.second > top_nums[i].second) {
                temp = curr_num;
                curr_num = top_nums[i];
                top_nums[i] = temp;
            }
        }
    }

    int res = 1;
    for (int i = 0; i < 3; i++) {
        res *= top_nums[i].first;
    }

    cout << res << endl;
}


void part2(string file_name) {
    ifstream input_file(file_name);
    if (!input_file.is_open()) {
        cerr << "Failed to open file" << endl;
        exit(1);
    }


    unordered_map<int, int> nums;

    string line;
    int n;
    while (getline(input_file, line)) {
        n = stoi(line);
        nums[n]++;
    }

    pair<int, int> top_nums[3];
    for (int i = 0; i < 3; i++) {
        top_nums[i] = make_pair(0, INT_MAX);
    }

    pair<int, int> curr_num, temp;
    for (auto it = nums.begin(); it != nums.end(); it++) {
        curr_num = make_pair(it->first, it->second);
        for (int i = 0; i < 3; i++) {
            if (curr_num.second < top_nums[i].second) {
                temp = curr_num;
                curr_num = top_nums[i];
                top_nums[i] = temp;
            }
        }
    }

    int res = 1;
    for (int i = 0; i < 3; i++) {
        res *= top_nums[i].first;
    }

    cout << res << endl;
}
