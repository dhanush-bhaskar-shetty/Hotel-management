#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
using namespace std;

struct Item {
    string name;
    int price;
    int available;
    int sold;
};

// Initial inventory
vector<Item> inventory = {
    {"rooms", 1200, 10, 0},
    {"pasta", 120, 20, 0},
    {"burger", 100, 15, 0},
    {"noodles", 200, 25, 0},
    {"shake", 50, 30, 0},
    {"chicken", 250, 20, 0}
};

// Load inventory from file
void load_inventory() {
    ifstream fin("inventory.txt");
    if (!fin) return;
    string name;
    int price, avail, sold;
    inventory.clear();
    while(fin >> name >> price >> avail >> sold) {
        inventory.push_back({name, price, avail, sold});
    }
    fin.close();
}

// Save inventory to file
void save_inventory() {
    ofstream fout("inventory.txt");
    for(auto &it : inventory) {
        fout << it.name << " " << it.price << " " << it.available << " " << it.sold << endl;
    }
    fout.close();
}

// Find item index by name
int find_item(string name) {
    for(int i=0;i<inventory.size();i++) {
        if(inventory[i].name == name) return i;
    }
    return -1;
}

// Display inventory
void status() {
    for(auto &it : inventory) {
        cout << it.name << " Price:" << it.price 
             << " Available:" << it.available 
             << " Sold:" << it.sold << endl;
    }
}

// Reset inventory to initial stock
void reset_day() {
    inventory = {
        {"rooms", 1200, 10, 0},
        {"pasta", 120, 20, 0},
        {"burger", 100, 15, 0},
        {"noodles", 200, 25, 0},
        {"shake", 50, 30, 0},
        {"chicken", 250, 20, 0}
    };
    save_inventory();
    cout << "Inventory has been reset for new day." << endl;
}

// Place order
void order(string name, int days, vector<pair<string,int>> orders) {
    int total = 0;
    cout << "Customer: " << name << endl;
    cout << "Days stayed: " << days << endl;
    for(auto &p : orders) {
        int idx = find_item(p.first);
        if(idx == -1) {
            cout << p.first << " not found!" << endl;
            continue;
        }
        if(inventory[idx].available >= p.second) {
            inventory[idx].available -= p.second;
            inventory[idx].sold += p.second;
            int cost = p.second * inventory[idx].price;
            total += cost * (p.first=="rooms"?days:1); // rooms multiplied by days
            cout << p.second << " " << p.first << " -> " << cost * (p.first=="rooms"?days:1) << endl;
        } else {
            cout << "Only " << inventory[idx].available << " " << p.first << " available!" << endl;
        }
    }
    cout << "Total Bill: " << total << endl;
    save_inventory();
}

int main(int argc, char* argv[]) {
    load_inventory();
    if(argc < 2) {
        cout << "Usage: hotel_management <command> [parameters]" << endl;
        return 0;
    }
    string cmd = argv[1];
    if(cmd=="status") {
        status();
    } else if(cmd=="reset") {
        reset_day();
    } else if(cmd=="order") {
        if(argc < 5) {
            cout << "Usage: hotel_management order <name> <days> <item1>:<qty1> [item2:qty2 ...]" << endl;
            return 0;
        }
        string customer_name = argv[2];
        int days = stoi(argv[3]);
        vector<pair<string,int>> orders;
        for(int i=4;i<argc;i++) {
            string s = argv[i];
            size_t pos = s.find(':');
            if(pos==string::npos) continue;
            string item = s.substr(0,pos);
            int qty = stoi(s.substr(pos+1));
            orders.push_back({item, qty});
        }
        order(customer_name, days, orders);
    } else {
        cout << "Unknown command!" << endl;
    }
    return 0;
}
