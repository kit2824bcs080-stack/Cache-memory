#include <iostream>
#include <unordered_map>
#include <fstream>
#include <string>
using namespace std;

class Cache {
    unordered_map<string, string> data;
    string filename;

public:
    Cache(string fname = "cache.txt") : filename(fname) {}

    // Insert key-value
    void put(const string& key, const string& value) {
        data[key] = value;
    }

    string get(const string& key) {
        return data.count(key) ? data[key] : "Not Found";
    }

    Cache(Cache&& other) noexcept {
        data = move(other.data);
        filename = move(other.filename);
    }

    Cache& operator=(Cache&& other) noexcept {
        if (this != &other) {
            data = move(other.data);
            filename = move(other.filename);
        }
        return *this;
    }

    ~Cache() {
        ofstream out(filename);
        for (auto& pair : data)
            out << pair.first << " " << pair.second << endl;
        cout << "Cache saved to " << filename << endl;
    }
};

int main() {
    Cache c1("cache.txt");
    c1.put("Name", "Lathiga");
    c1.put("Dept", "CSE");

    Cache c2 = move(c1); 

    cout << c2.get("Name") << endl;
    return 0;
}

