#include <iostream>
#include <tuple>
#include <vector>
#include <fstream>
#include <set>

using namespace std;

typedef int(*Button)(int&, int, int);

void part1(string);
void part2(string);

int btn_push(int& n, int arg1, int arg2);
int btn_mult(int& n, int arg1, int arg2);
int btn_div(int& n, int arg1, int arg2);
int btn_swap(int& n, int arg1, int arg2);
int btn_oct(int& n, int arg1, int arg2);
int btn_bksp(int& n, int arg1, int arg2);

vector<tuple<Button, int, int>> parse_input(string);

int main() {
    string fname = "input.txt";
    ifstream input_file(fname);
    if (!input_file.is_open()) {
        fprintf(stderr, "Failed to open file\n");
        exit(1);
    }

    string input;
    getline(input_file, input);

    part1(input);
    part2(input);

    return 0;
}

void part1(string input) {
    auto buttons = parse_input(input);

    int num;
    set<int> nums;
    for (int i = 0; i <= buttons.size(); i++) {
        for (int j = 0; j <= buttons.size(); j++) {
            for (int k = 0; k <= buttons.size(); k++) {
                num = 0;
                int indices[3] = {i, j, k};
                for (int idx : indices) {
                    if (idx == buttons.size())
                        continue;
                    get<0>(buttons[idx])(num, get<1>(buttons[idx]), get<2>(buttons[idx]));
                }
                nums.insert(num);
            }
        }
    }
    int total = 0;
    for (auto iter = nums.begin(); iter != nums.end(); ++iter) {
        total += *iter;
    }
    cout << total << endl;
}

void part2(string input) {
    auto buttons = parse_input(input);

    int num;
    set<int> nums;

    vector<int> num_paths{0};
    vector<int> new_paths;
    int i;
    while (!num_paths.empty()) {
        for (int n : num_paths) {
            auto res = nums.insert(n);
            if (!res.second)
                continue;
            for (i = 0; i < buttons.size(); i++) {
                int new_n = n;
                get<0>(buttons[i])(new_n, get<1>(buttons[i]), get<2>(buttons[i]));
                if (new_n >= 10000)
                    continue;
                new_paths.push_back(new_n);
            }
        }
        num_paths = new_paths;
        new_paths.clear();
    }

    int total = 0;
    for (auto iter = nums.begin(); iter != nums.end(); iter++) {
        total += *iter;
    }
    cout << total << endl;
}

vector<tuple<Button, int, int>> parse_input(string input) {
    vector<tuple<Button, int, int>> res;
    int idx = 0;
    int end_idx = 0;
    int arg1, arg2;
    int i;
    bool swap;
    while (idx < input.size()) {
        if (input[idx] != '[') {
            idx++;
            continue;
        }
        end_idx = idx;
        while (input[++end_idx] != ']');
        idx++;
        switch (input[idx]) {
            case '*':
                res.push_back(make_tuple(btn_mult, stoi(input.substr(idx + 1, end_idx - (idx + 1))), -1));
                break;
            case '/':
                res.push_back(make_tuple(btn_div, stoi(input.substr(idx + 1, end_idx - (idx + 1))), -1));
                break;
            case 'o':
                res.push_back(make_tuple(btn_oct, -1, -1));
                break;
            case 'b':
                res.push_back(make_tuple(btn_bksp, -1, -1));
                break;
        }
        if (input[idx] == '*' || input[idx] == '/' || input[idx] == 'o' || input[idx] == 'b') {
            idx = end_idx + 1;
            continue;
        }
        swap = false;
        arg1 = stoi(input.substr(idx, end_idx - idx));
        for (i = idx; i < end_idx; i++) {
            if (input[i] == '-') {
                swap = true;
                break;
            }
        }
        if (swap) {
            arg2 = stoi(input.substr(i + 2, end_idx - i));
            res.push_back(make_tuple(btn_swap, arg1, arg2));
        } else {
            res.push_back(make_tuple(btn_push, arg1, -1));
        }
        idx = end_idx + 1;
    }
    return res;
}

int btn_push(int& n, int arg1, int arg2) {
    n *= 10;
    n += arg1;
    return n;
}
int btn_mult(int& n, int arg1, int arg2) {
    n *= arg1;
    return n;
}
int btn_div(int& n, int arg1, int arg2) {
    n /= arg1;
    return n;
}
int btn_swap(int& n, int arg1, int arg2) {
    if (n == 0 && arg1 == 0) {
        n = arg2;
        return n;
    }
    int num = n;
    int res = 0;
    int place = 0;
    int mult;
    int digit;
    while (num > 0) {
        mult = 1;
        for (int i = 0; i < place; i++) mult *= 10;
        digit = num % 10;
        if (digit == arg1)
            digit = arg2;
        res += digit * mult;
        num /= 10;
        place++;
    }
    n = res;
    return n;
}
int btn_oct(int& n, int arg1, int arg2) {
    int num = n;
    int octal = 0;
    int place = 0;
    int mult;
    while (num > 0) {
        mult = 1;
        for (int i = 0; i < place; i++) mult *= 10;
        octal += (num % 8) * mult;
        num /= 8;
        place++;
    }
    n = octal;
    return n;
}
int btn_bksp(int& n, int arg1, int arg2) {
    n /= 10;
    return n;
}
