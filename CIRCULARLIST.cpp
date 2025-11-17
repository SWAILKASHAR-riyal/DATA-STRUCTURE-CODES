
#include <iostream>
#include <stdexcept>
using namespace std;
/*====================================
  Class: Node
  Represents a node in a circular singly linked list
====================================*/
class Node {
private:
    int data; // data stored in node
    Node* next; // pointer to next node
public:
    // Constructor initializes node data and pointer
    Node(int x, Node* n = nullptr) {
        data = x;
        next = n;
    }
    int retrieve() { return data; } // Accessor to get node value
    friend class list; // Allow list class to access private members
};
/*====================================
  Class: list
  Implements a circular singly linked list
====================================*/
class list {
private:
    Node* head; // pointer to first node
    Node* tail; // pointer to last node
public:
    // Constructor initializes empty list
    list() {
        head = tail = nullptr;
    }
    /*====================================
      Function: push_front(int x)
      Type: Mutator
      Purpose: Insert a new node at the beginning
    =====================================*/
    void push_front(int x) {
        Node* new_node = new Node(x); // create new node
        if (head == nullptr) { // if list is empty
            head = tail = new_node; // head and tail point to new node
            tail->next = head; // make circular connection
        }
        else {
            new_node->next = head; // new node points to current head
            head = new_node; // head moves to new node
            tail->next = head; // maintain circular link
        }
    }
    /*====================================
      Function: push_back(int x)
      Type: Mutator
      Purpose: Insert a new node at the end
    =====================================*/
    void push_back(int x) {
        Node* new_node = new Node(x); // create new node
        if (head == nullptr) { // if list empty
            head = tail = new_node; // single node becomes head & tail
            tail->next = head; // make circular
        }
        else {
            tail->next = new_node; // old tail points to new node
            tail = new_node; // update tail
            tail->next = head; // maintain circular connection
        }
    }
    /*====================================
      Function: push_middle(int x, int pos)
      Type: Mutator
      Purpose: Insert a new node at given position (0-based)
    =====================================*/
    void push_middle(int x, int pos) {
        if (head == nullptr || pos <= 0) {
            push_front(x); // insert at beginning
            return;
        }
        Node* temp = head;
        int count = 0;
        // move to position-1
        while (temp->next != head && count < pos - 1) {
            temp = temp->next;
            count++;
        }
        // if reached end, insert at back
        if (temp == tail) {
            push_back(x);
            return;
        }
        // create new node and adjust links
        Node* new_node = new Node(x);
        new_node->next = temp->next;
        temp->next = new_node;
    }
    /*====================================
      Function: pop_front()
      Type: Mutator
      Purpose: Remove first node from list
    =====================================*/
    void pop_front() {
        if (head == nullptr)
            throw runtime_error("Error: Cannot pop from empty list.");
        if (head == tail) { // only one node
            delete head;
            head = tail = nullptr;
        }
        else {
            Node* temp = head; // store current head
            head = head->next; // move head forward
            tail->next = head; // keep circular connection
            delete temp; // free old head
        }
    }
    /*====================================
      Function: pop_back()
      Type: Mutator
      Purpose: Remove last node from list
    =====================================*/
    void pop_back() {
        if (head == nullptr)
            throw runtime_error("Error: Cannot pop from empty list.");
        if (head == tail) { // only one node
            delete head;
            head = tail = nullptr;
        }
        else {
            Node* temp = head;
            // move to second-last node
            while (temp->next != tail)
                temp = temp->next;
            delete tail; // delete last node
            tail = temp; // update tail
            tail->next = head; // maintain circular link
        }
    }
    /*====================================
      Function: erase(int pos)
      Type: Mutator
      Purpose: Delete node at given position (1-based index)
    =====================================*/
    void erase(int pos) {
        if (head == nullptr)
            throw runtime_error("Error: Cannot erase from empty list.");
        if (pos <= 1) {
            pop_front(); // delete first node
            return;
        }
        Node* temp = head;
        int count = 1;
        // move to node before target
        while (temp->next != head && count < pos - 1) {
            temp = temp->next;
            count++;
        }
        if (temp->next == head)
            throw runtime_error("Error: Invalid position for erase.");
        Node* delNode = temp->next; // node to delete
        temp->next = delNode->next; // bypass deleted node
        if (delNode == tail) // if deleting last node
            tail = temp; // update tail
        delete delNode; // delete target node
        tail->next = head; // maintain circular link
    }
    /*====================================
      Function: print()
      Type: Accessor
      Purpose: Print all nodes once (circular list)
    =====================================*/
    void print() {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        Node* temp = head;
        cout << "List: ";
        do {
            cout << temp->data << " -> ";
            temp = temp->next;
        } while (temp != head);
        cout << "(back to head)" << endl;
    }
    /*====================================
      Function: size()
      Type: Accessor
      Purpose: Count number of nodes in circular list
    =====================================*/
    int size() {
        if (head == nullptr)
            return 0;
        int count = 0;
        Node* temp = head;
        do {
            count++;
            temp = temp->next;
        } while (temp != head);
        return count;
    }
    /*====================================
      Function: count(int x)
      Type: Accessor
      Purpose: Count occurrences of specific value
    =====================================*/
    int count(int x) {
        if (head == nullptr)
            return 0;
        int c = 0;
        Node* temp = head;
        do {
            if (temp->data == x)
                c++;
            temp = temp->next;
        } while (temp != head);
        return c;
    }
    /*====================================
      Function: get_head()
      Type: Accessor
      Purpose: Return value of head node
    =====================================*/
    int get_head() {
        if (head == nullptr)
            throw runtime_error("Error: List is empty, no head element.");
        return head->data;
    }
    /*====================================
      Function: clear()
      Type: Mutator
      Purpose: Delete all nodes safely and reset list
    =====================================*/
    void clear() {
        if (head == nullptr) {
            cout << "List already empty." << endl;
            return;
        }
        Node* temp = head;
        do {
            Node* nextNode = temp->next; // store next node
            delete temp; // delete current
            temp = nextNode; // move forward
        } while (temp != head);
        head = tail = nullptr; // reset pointers
        cout << "List cleared successfully." << endl;
    }
};
/*====================================
  MAIN FUNCTION
====================================*/
int main() {
    try {
        list l;
        cout << "------------Circular Singly Linked List-----------" << endl;
        cout << "---------Push-Front Insertion----------" << endl;
        l.push_front(1);
        l.push_front(2);
        l.push_front(3);
        l.push_front(4);
        l.print();
        cout << "---------Push-Back Insertion----------" << endl;
        l.push_back(5);
        l.push_back(6);
        l.print();
        cout << "---------Push-Middle Insertion----------" << endl;
        l.push_middle(7, 2);
        l.print();
        cout << "---------Erase Node at Position 3----------" << endl;
        l.erase(3);
        l.print();
        cout << "---------Pop-Front Deletion----------" << endl;
        l.pop_front();
        l.print();
        cout << "---------Pop-Back Deletion----------" << endl;
        l.pop_back();
        l.print();
        cout << "---------List Size----------" << endl;
        cout << "Size = " << l.size() << endl;
        cout << "---------Count Occurrence of 5----------" << endl;
        cout << "Value 5 appears " << l.count(5) << " times." << endl;
        cout << "---------Head Value----------" << endl;
        cout << "Head = " << l.get_head() << endl;
        cout << "---------Clear Entire List----------" << endl;
        l.clear();
        l.print();
    }
    catch (const runtime_error& e) {
        cerr << e.what() << endl;
    }
    return 0;
}
