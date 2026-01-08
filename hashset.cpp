//hashset.cpp
#include "hashset.h"

HashSet::HashSet() : table(HASH_TABLE_SIZE), currentSize(0) {}

//hashing function
size_t HashSet::getHash(const std::string& key) const {
    unsigned long hash_value = 0;
    const int P = 31; //A prime number base
    const int M = 1e9 + 9; //A large prime number for the modulus

    // Calculate rolling hash
    for (char c : key)
        hash_value = (hash_value * P) + (unsigned char)c;

    return hash_value % HASH_TABLE_SIZE;
}

bool HashSet::insert(const std::string& key) {
    size_t index = getHash(key);
    if (table[index].contains(key))
        return false;

    table[index].push_front(key);
    currentSize++;
    return true;
}

bool HashSet::find(const std::string& key) const {
    size_t index = getHash(key);
    return table[index].contains(key);
}

int HashSet::size() const {
    return currentSize;
}

std::vector<std::string> HashSet::getAllElements() const {
    std::vector<std::string> all;
    for (const auto& chain : table) {
        std::vector<std::string> chainElements = chain.getElements();
        all.insert(all.end(), chainElements.begin(), chainElements.end());
    }
    return all;
}


//******************HASH MAP*************
void LineHashMap::insert(unsigned long long key, const std::string& value) {
    size_t index = getIndex(key);
    MapNode* head = table[index];

    MapNode* current = head;
    while (current != nullptr) {
        if (current->key == key) {
            // Update the value if the key is the same
            current->value = value;
            return;
        }
        current = current->next;
    }

    // If key is new, add a new node
    MapNode* newNode = new MapNode(key, value);
    newNode->next = head;
    table[index] = newNode;
}

std::string LineHashMap::find(unsigned long long key) const {
    size_t index = getIndex(key);
    MapNode* current = table[index];

    while (current != nullptr) {
        if (current->key == key) {
            return current->value;  //return the stored string line
        }
        current = current->next;
    }

    return ""; //hash key is not found
}
