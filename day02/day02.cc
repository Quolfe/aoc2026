#include <iostream>
#include <fstream>
#include <vector>
#include <cctype>
#include <unordered_map>

using namespace std;

void part1(vector<char>);
void part2(vector<char>);

int main() {
    string fname = "input.txt";
    ifstream input_file(fname);

    if (!input_file.is_open()) {
        cerr << "Unable to open file" << endl;
        exit(1);
    }

    vector<char> input;
    char ch;
    while (input_file.get(ch)) {
        if (isspace(ch)) break;
        input.push_back(ch);
    }

    part1(input);
    part2(input);
    return 0;
}

void part1(vector<char> input) {
    char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int curr_idx = 0;
    int total_distance = 0;

    for (char ch : input) {
        int idx;
        for (idx = 0; idx < sizeof(colors); idx++) if (colors[idx] == ch) break;
        int distance = idx - curr_idx;
        if (distance <= 0)
            distance += 6;
        total_distance += distance;
        curr_idx = idx;
    }

    cout << total_distance << endl;
}

void part2(vector<char> input) {
    char colors[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    char current_letter = 'r';
    int current_idx = 0;

    int total_distance = 0;

    unordered_map<char, int> available_letters;
    int available_amt = 0;
    for (char ch : input) {
        available_letters[ch]++;
        available_amt++;
    }


    while (available_amt > 0) {
        if (available_letters[current_letter] > 0) {
            available_letters[current_letter]--;
            available_amt--;
            total_distance += 6;
            continue;
        }

        int distance;
        for (int i = current_idx - 1; i != current_idx; i--) {
            if (i < 0) {
                i += 6;
            }
            if (available_letters[colors[i]] <= 0)
                continue;
            distance = i - current_idx;
            if (distance <= 0)
                distance += 6;
            total_distance += distance;
            current_letter = colors[i];
            current_idx = i;
            available_letters[current_letter]--;
            available_amt--;
            break;
        }
    }

    cout << total_distance << endl;
}
