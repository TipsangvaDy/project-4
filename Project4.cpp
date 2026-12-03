// CS 2414 - Project 4 - HelpDesk
// Starter file. Finish the HashTable and PriorityQueue classes, you can use the examples given in the class/lab
// and write the command interpreter in main.

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <sstream>
#include <utility> 

using namespace std;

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
        int index = hash(t.id);

        for (const Ticket& current : buckets[index]) {
            if(current.id == t.id)
                return;
        }

        buckets[index].push_front(t);
    }

    // Return true and set out if the id is present.
    bool find(int id, Ticket& out) const {
        // TODO
        int index = hash(id);

        for (const Ticket& current : buckets[index]) {
            if (current.id == id) {
                out = current;
                return true;
            }
        }
        return false;
    }

    // Remove the ticket with the given id. Return true if it was present.
    bool remove(int id) {
        // TODO
        int index = hash(id);

        for (auto it = buckets[index].begin();
            it != buckets[index].end(); ++it) {
                if (it -> id == id) {
                    buckets[index].erase(it);
                    return true;
                }
            }
            
        return false;
    }

    void updatePriority(int id, int newPriority) {
    int index = hash(id);

    for (Ticket& current : buckets[index]) {
        if (current.id == id) {
            current.priority = newPriority;
            return;
        }
    }
}
    // Print the table in the exact format required by the handout.
    void print() const {
        // TODO
        for (int i=0; i < M; i++) {
            cout << "[" << i << "] ";

            if (buckets[i].empty()) { 
                cout << "-";
            }
            else {
                bool first = true;

                for (const Ticket& t : buckets[i]) {
                    if (!first)
                        cout << " -> ";

                    cout << t.id << " " 
                        << t.title << " "
                        << t.priority;

                    first = false;
                }
            }

            cout << '\n';
        }
    }

    int size() const {
        // TODO (optional helper)
        int count = 0;

        for (const auto& bucket : buckets) {
            count += static_cast<int>(bucket.size());
        }
        return count;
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
         while (i > 0) {
            int parent = (i - 1) / 2;

            if (h[i] > h[parent]) {
                swap(h[i], h[parent]);
                i = parent;
            }
            else {
                break;
            }
        }
    }

    void heapifyDown(int i) {
        // TODO
        int n = static_cast<int>(h.size());

        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int largest = i;

            if (left < n && h[left] > h[largest])
                largest = left;

            if (right < n && h[right] > h[largest])
                largest = right;

            if (largest == i)
                break;

            swap(h[i], h[largest]);
            i = largest;
        }
    }

    // Find the index of the ticket with the given id, or -1.
    int indexOf(int id) const {
        // TODO
        for (int i = 0; i < static_cast<int>(h.size()); i++) {
            if (h[i].id == id)
                return i;
        }
        
        return -1;
    }

public:
    void insert(const Ticket& t) {
        // TODO
        h.push_back(t);
        heapifyUp(static_cast<int>(h.size()) - 1);
    }

    // Extract and return the maximum ticket. Caller must check empty().
    Ticket extractMax() {
        // TODO
        if (h.empty())
            return Ticket();

        Ticket maximum = h[0];

        swap(h[0], h.back());
        h.pop_back();

        if (!h.empty())
            heapifyDown(0);
        
        return maximum;
    }

    // Change the priority of an existing ticket and restore the heap property.
    // Do nothing if the id is not present.
    void updatePriority(int id, int newPriority) {
        // TODO
        int index = indexOf(id);

        if (index == -1)
            return;

        h[index].priority = newPriority;

        // Check whether the ticket needs to move upward.
        if (index > 0 && h[index] > h[(index - 1) / 2]) {
            heapifyUp(index);
        }
        else {
            heapifyDown(index);
        }
    }

    // Remove the ticket with the given id (used by CLOSE). Restore heap property.
    bool remove(int id) {
        // TODO
        int index = indexOf(id);

        if (index == -1)
            return false;

        swap(h[index], h.back());
        h.pop_back();

        if (index < static_cast<int>(h.size())) {
            if (index > 0 && h[index] > h[(index - 1) / 2]) {
                heapifyUp(index);
            }
            else {
                heapifyDown(index);
            }
        }

        return true;
    }

    bool empty() const { return h.empty(); }
    int size() const { return static_cast<int>(h.size()); }

    // Print the heap array in the exact format required by the handout.
    void print() const {
        // TODO
        if (h.empty()) {
            cout << "(empty)\n";
            return;
        }

        for (int i = 0; i < static_cast<int>(h.size()); i++) {
            if (i > 0)
                cout << " ";

            cout << h[i].id << ":" << h[i].priority;
        }

        cout << '\n';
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
             int id, priority;
            string title;

            if (!(iss >> id >> title >> priority))
                continue;

            Ticket existing;

            if (table.find(id, existing))
                continue;

            Ticket t(id, title, priority);

            table.insert(t);
            pq.insert(t);
        } else if (cmd == "SERVE") {
            // TODO
            if (pq.empty()) {
                cout << "(none)\n";
            }
            else {
                Ticket served = pq.extractMax();

                table.remove(served.id);

                cout << served.id << " "
                     << served.title << " "
                     << served.priority << '\n';
            }
        } else if (cmd == "FIND") {
            // TODO
            int id;

            if (!(iss >> id))
                continue;

            Ticket found;

            if (table.find(id, found)) {
                cout << found.id << " "
                     << found.title << " "
                     << found.priority << '\n';
            }
            else {
                cout << "not found\n";
            }
        } else if (cmd == "UPDATE") {
            // TODO
            int id, newPriority;

            if (!(iss >> id >> newPriority))
                continue;

            Ticket found;

            if (table.find(id, found)) {
                table.updatePriority(id, newPriority);
                pq.updatePriority(id, newPriority);
            }
        } else if (cmd == "CLOSE") {
            // TODO
            int id;

            if (!(iss >> id))
                continue;

            table.remove(id);
            pq.remove(id);
            
        } else if (cmd == "PRINT") {
            // TODO
             PriorityQueue temp = pq;

            if (temp.empty()) {
                cout << "(none)\n";
            }
            else {
                while (!temp.empty()) {
                    Ticket t = temp.extractMax();

                    cout << t.id << " "
                         << t.title << " "
                         << t.priority << '\n';
                }
            }
        } else if (cmd == "TABLE") {
            // TODO
            table.print();
        } else if (cmd == "HEAP") {
            // TODO
            pq.print();
        } else if (cmd == "SIZE") {
            // TODO
            cout << table.size() << '\n';
        }
        // unrecognized commands are ignored
    }

    return 0;
}
