#include <iostream>
#include <vector>
#include <list>
#include <cstdlib>
#include <ctime>
#include <stdexcept>

template<typename T>
struct node {
    int key;
    T value;
};

template<typename T>
class HashTable {
private:
    double A;
    std::vector<std::list<node<T>>> table;
    int size;

    int hash(int key) {
        return static_cast<int>(size * (key * A - int(key * A)));
    }

public:
    explicit HashTable(int size) {
        this->size = size;
        table.resize(size);

        std::srand(std::time(nullptr));
        A = double(std::rand()) / RAND_MAX;
    }

    void insert(int key, T value) {
        int index = hash(key);
        for (auto& node : table[index]) {
            if (node.key == key) {
                node.value = value;
                return;
            }
        }
        table[index].push_back({key, value});
    }

    T search(int key) {
        int index = hash(key);
        for(auto& node : table[index]){
            if(node.key == key)
                return node.value;
        }
        throw std::runtime_error("Key not found");
    }

    void deleteKey(int key) {
        int index = hash(key);
        auto &drop_node = table[index];

        for (auto it = drop_node.begin(); it != drop_node.end(); ++it) {
            if (it->key == key) {
                drop_node.erase(it);
                return;
            }
        }

        std::cout << "Key " << key << "not found\n";
    }

    void print() {
        for (int i = 0; i < size; i++) {
            std::cout << i << " -> ";

            if (table[i].empty()) {
                std::cout << "empty";
            }
            else {
                for (auto& node : table[i]) {
                    std::cout << "[k:" << node.key
                              << " v:" << node.value << "] ";
                }
            }

            std::cout << "\n";
        }
    }
};

int main() {
    HashTable<int> table(4);

    table.insert(1, 100);
    table.insert(2, 20);
    table.insert(3, 47);
    table.insert(4, 7);

    try {
        std::cout << "Search key 3: " << table.search(3) << "\n";
    } catch (std::runtime_error& e) {
        std::cout << e.what() << "\n";
    }

    table.print();
    table.deleteKey(5);
    table.deleteKey(3);
    table.print();

    return 0;
}