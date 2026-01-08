#ifndef HASH_SET_H
#define HASH_SET_H
#include <vector>
#include <string>
#include <cstddef>    // Needed for size_t

struct Node {
    std::string data;
    Node* next;

    Node(const std::string& val) : data(val), next(nullptr) {}
};

class LinkedList {
private:
    Node* head;

public:
    LinkedList() : head(nullptr) {}
    ~LinkedList() {
        Node* current = head, *next;
        while (current != nullptr) {
            next = current->next;
            delete current;
            current = next;
        }
    }
    //copy constructor and assignment operator
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    void push_front(const std::string& key) {
        Node* newNode = new Node(key);
        newNode->next = head;
        head = newNode;
    }

    bool contains(const std::string& key) const {
        Node* current = head;
        while (current != nullptr) {
            if (current->data == key) {
                return true;
            }
            current = current->next;
        }
        return false;
    }

    std::vector<std::string> getElements() const {
        std::vector<std::string> elements;
        Node* current = head;
        while (current != nullptr) {
            elements.push_back(current->data);
            current = current->next;
        }
        return elements;
    }
};

const int HASH_TABLE_SIZE = 101;

class HashSet {
private:
    std::vector<LinkedList> table; //vector array of linked list
    int currentSize;

    // size_t is unsigned integer
    size_t getHash(const std::string& key) const;

public:
    HashSet();
    bool insert(const std::string& key);
    bool find(const std::string& key) const;
    int size() const;
    std::vector<std::string> getAllElements() const;
};


//**************HASH MAP***************

struct MapNode {
    unsigned long long key; // The hash of the line
    std::string value;      // The line content
    MapNode* next;

    MapNode(unsigned long long k, const std::string& v) : key(k), value(v), next(nullptr) {}
};

class LineHashMap {
private:
    std::vector<MapNode*> table;

    size_t getIndex(unsigned long long key) const {
        return (size_t)(key % HASH_TABLE_SIZE);
    }

public:
    LineHashMap() : table(HASH_TABLE_SIZE, nullptr) {}
    ~LineHashMap() {
        for (MapNode* head : table) {
            MapNode* current = head, *next;
            while (current != nullptr) {
                next = current->next;
                delete current;
                current = next;
            }
        }
    }

    void insert(unsigned long long key, const std::string& value);
    std::string find(unsigned long long key) const;
};

#endif
