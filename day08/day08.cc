#include <iostream>
#include <vector>
#include <fstream>

using namespace std;

void part1(string seed, long start, long length);
void part2(string seed, long start, long length);

long binary_search(vector<long> nums, long num);
bool all_less_than(vector<long> nums, long max);

void print_vector(vector<long> nums);

int main() {
    string fname = "input.txt";
    ifstream input_file(fname);
    if (!input_file.is_open()) {
        cerr << "Failed to open file" << endl;
        exit(1);
    }

    string seed;
    int start, length;

    string line;
    getline(input_file, line);
    seed = line.substr(6);
    getline(input_file, line);
    start = stoi(line.substr(16));
    getline(input_file, line);
    length = stoi(line.substr(17));

    part1(seed, start, length);
    part2(seed, start, length);

    // part1(seed, 27, 7);

    // cout << endl;
    // string s = "abcdeacbedccaedebcaecdebcaaccdebc";
    // for (int i = 1; i <= s.size(); i++) {
        // cout << i % 10;
    // }
    // cout << endl;
    // cout << s << endl;

    return 0;
}

void part1(string seed, long start, long length) {
    // int initial_size = seed.size();
    // for (int n = 1; n < initial_size; n++) {
        // for (int i = 2 * n - 1; i >= n; i--) {
            // seed += seed[i - 1];
        // }
    // }
    // int calculated_size = seed.size() - initial_size;

    vector<long> triangulars;
    long res = 0;
    for (long i = 1; res < start + length; i++) {
        res = i * (i + 1) / 2;
        triangulars.push_back(res);
    }

    vector<long> needed_nums;
    for (long n = start; n < start + length; n++) {
        needed_nums.push_back(n);
    }

    while (!all_less_than(needed_nums, seed.size())) {
        //print_vector(needed_nums);
        for (int i = 0; i < needed_nums.size(); i++) {
            if (needed_nums[i] <= seed.size())
                continue;
            long fixed_idx = needed_nums[i] - seed.size();
            long closest_idx = binary_search(triangulars, fixed_idx);
            long diff = triangulars[closest_idx] - fixed_idx;
            long new_idx = closest_idx + diff + 1;
            needed_nums[i] = new_idx;
        }
    }

    for (int idx : needed_nums) {
        cout << seed[idx - 1];
    }
    cout << endl;
}

void part2(string seed, long start, long length) {
    part1(seed, start + 100000000000000, length);
}

/* 
 * returns index of n in nums, or the index of
 * the number closest above n
*/
long binary_search(vector<long> nums, long n) {
    long min = 0, max = nums.size() - 1;
    long mid;
    while (min <= max) {
        mid = (max + min) / 2;
        if (nums[mid] > n) {
            max = mid - 1;
        } else if (nums[mid] < n) {
            min = mid + 1;
        } else {
            return mid;
        }
    }
    return min;
}

bool all_less_than(vector<long> nums, long max) {
    for (long n : nums) {
        if (n > max)
            return false;
    }
    return true;
}

void print_vector(vector<long> nums) {
    cout << '[';
    for (int i = 0; i < nums.size(); i++) {
        cout << nums[i];
        if (i != nums.size() - 1) {
            cout << ", ";
        }
    }
    cout << ']' << endl;
}
