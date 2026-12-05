#include <algorithm>
#include <fstream> 
#include <unordered_map>
#include <iostream>
#include <vector>
#include <array>
#include <string>

using namespace std;

array<char, 6> chars {'r', 'o', 'y', 'g', 'b', 'v'};

int convert(char c) {
    auto it = find(chars.begin(), chars.end(), c);
    if (it == chars.end()) return -1;
    return it - chars.begin();
}

int part_one(string input) {
    int curr_char_idx = 0;

    int distance;
    int total_distance = 0;

    for (char ch : input) { // NOTE: efficient algo could be dynamic w. memoization
        for (size_t i = 0; i < chars.size(); i++) { // i = next character index
            if (ch == chars[i]) {
                distance = (curr_char_idx < i) ? i - curr_char_idx :  6 - (curr_char_idx - i);
                curr_char_idx = i;
                total_distance += distance;
                break;
            }
        }
    };

    return total_distance;
}

int part_two(string input) {
    unordered_map<char, int> counts;
    
    int distance;
    int total_distance = 0;
    int curr_char_idx = 0;

    for (char ch : input) {
        counts[ch]++;
    }

    for (size_t j = 0; j < chars.size(); j++) {
        int max_distance = 0;
        char max_dist_char = '\0';

        for (const auto& c : chars) {
            if (counts[c] == 0) continue;

            int idx = convert(c);

            distance = (curr_char_idx < idx) ? idx - curr_char_idx : 6 - (curr_char_idx - idx);

            if (distance > max_distance) {
                max_dist_char = c;
                max_distance = distance;
            }
        }

        if (max_dist_char == '\0') break;

        total_distance += max_distance + (counts[max_dist_char] - 1) * 6;
        counts[max_dist_char] = 0;
        curr_char_idx = convert(max_dist_char);
    }

    return total_distance;
}

int main () {
    ifstream input("input.txt");

    string text;
    getline(input, text);
    
    cout << "part 1: " << part_one(text) << endl;
    cout << "part 2: " << part_two(text) << endl;

    return 0;
}