// CS 2414 - Project 4 - HelpDesk
// Starter file. Finish the HashTable and PriorityQueue classes, you can use the examples given in the class/lab
// and write the command interpreter in main.

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <sstream>

// ---------------------------------------------------------------------------
// Ticket
// ---------------------------------------------------------------------------
class Ticket {
public:
    int id;
    std::string title;
    int priority;

    Ticket() : id(0), title(""), priority(0) {}
    Ticket(int i, const std::string& t, int p) : id(i), title(t), priority(p) {}

    // Higher priority is better. Equal priority -> smaller id is better.
    bool operator<(const Ticket& other) const {
        if (priority != other.priority) return priority < other.priority;
        return id > other.id;   // smaller id is "greater" for the max-heap
    }
    bool operator>(const Ticket& other) const { return other < *this; }
};

// ---------------------------------------------------------------------------
// Hash table with separate chaining (M = 11)
// ---------------------------------------------------------------------------
class HashTable {
private:
    static const int M = 11;
    std::vector<std::list<Ticket>> buckets;

    int hash(int id) const { return id % M; }

public:
    HashTable() : buckets(M) {}

    // Insert at the front of the chain. Ignore if id already present.
    void insert(const Ticket& t) {
        // TODO
    }

    // Return true and set out if the id is present.
    bool find(int id, Ticket& out) const {
        // TODO
        return false;
    }

    // Remove the ticket with the given id. Return true if it was present.
    bool remove(int id) {
        // TODO
        return false;
    }

    // Print the table in the exact format required by the handout.
    void print() const {
        // TODO
    }

    int size() const {
        // TODO (optional helper)
        return 0;
    }
};

// ---------------------------------------------------------------------------
// Binary max-heap priority queue of Ticket
// Comparison: higher priority first; ties broken by smaller id.
// ---------------------------------------------------------------------------
class PriorityQueue {
private:
    std::vector<Ticket> h;   // 0-based

    void heapifyUp(int i) {
        // TODO
    }

    void heapifyDown(int i) {
        // TODO
    }

    // Find the index of the ticket with the given id, or -1.
    int indexOf(int id) const {
        // TODO
        return -1;
    }

public:
    void insert(const Ticket& t) {
        // TODO
    }

    // Extract and return the maximum ticket. Caller must check empty().
    Ticket extractMax() {
        // TODO
        return Ticket();
    }

    // Change the priority of an existing ticket and restore the heap property.
    // Do nothing if the id is not present.
    void updatePriority(int id, int newPriority) {
        // TODO
    }

    // Remove the ticket with the given id (used by CLOSE). Restore heap property.
    bool remove(int id) {
        // TODO
        return false;
    }

    bool empty() const { return h.empty(); }
    int size() const { return static_cast<int>(h.size()); }

    // Print the heap array in the exact format required by the handout.
    void print() const {
        // TODO
    }
};

// ---------------------------------------------------------------------------
// Command interpreter
// ---------------------------------------------------------------------------
int main() {
    HashTable table;
    PriorityQueue pq;

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "ADD") {
            // TODO
        } else if (cmd == "SERVE") {
            // TODO
        } else if (cmd == "FIND") {
            // TODO
        } else if (cmd == "UPDATE") {
            // TODO
        } else if (cmd == "CLOSE") {
            // TODO
        } else if (cmd == "PRINT") {
            // TODO
        } else if (cmd == "TABLE") {
            // TODO
        } else if (cmd == "HEAP") {
            // TODO
        } else if (cmd == "SIZE") {
            // TODO
        }
        // unrecognized commands are ignored
    }

    return 0;
}
