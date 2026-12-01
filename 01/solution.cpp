#include <algorithm>
#include <fstream> 
#include <string>
#include <unordered_map>
#include <iostream>
#include <vector>

using namespace std;

struct Item {
    int id;
    int count;
};

int x_top_items(vector<Item> items, int x) {
    int product = 1;
    for (int i = 0; i < x; i++) {
        product *= items.front().id;
        items.erase(items.begin());
    }

    return product;
}

int x_bottom_items(vector<Item> items, int x) {
    int product = 1;
    for (int i = 0; i < x; i++) {
        product *= items.back().id;
        cout << "hosannah: "<<  items.back().id << endl; 
        items.pop_back();
    }

    return product;
}

int main () {
    unordered_map<int, int> counts{};
    vector<Item> items;

    string text;
    ifstream input("input.txt");

    while (getline(input, text)) {
        int id = stoi(text);
        counts[id]++;
    }

    for (const auto& [id, count] : counts) {
        items.push_back({id, count});
        cout << "pushing item. id: " << id << "; count: " << count << endl;
    }

    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.count > b.count;
    });
    

    cout << "front_product: " << x_top_items(items, 3) << endl;
    cout << "back_product: " << x_bottom_items(items, 3) << endl;

    return 0;
}