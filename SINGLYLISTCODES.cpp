#include <iostream>
#include <stdexcept> // for exceptions
using namespace std;
/*====================================
  Class: Node
  Represents a single node in the singly linked list
====================================*/
class Node {
private:
    int data; // Data stored in the node
    Node* next; // Pointer to the next node
public:
    // Constructor initializes data and pointer
    Node(int x, Node* n = nullptr) {
        data = x;
        next = n;
    }
    // Accessor: returns node data
    int retrieve() { return data; }
    friend class list; // Grant access to list class
};
/*====================================
  Class: list
  Implements a singly linked list
====================================*/
class list {
private:
    Node* head; // Pointer to the first node
    Node* tail; // Pointer to the last node
public:
    // Constructor initializes empty list
    list() {
        head = tail = nullptr;
    }
    /*====================================
      Function: push_front(int x)
      Type: Mutator
      Purpose: Insert new node at the front
    =====================================*/
    void push_front(int x) {
        Node* new_node = new Node(x); // create new node
        if (head == nullptr) { // if list empty
            head = tail = new_node; // head and tail point to new node
        }
        else {
            new_node->next = head; // link new node to current head
            head = new_node; // update head to new node
        }
    }
    /*====================================
      Function: push_back(int x)
      Type: Mutator
      Purpose: Insert new node at the end
    =====================================*/
    void push_back(int x) {
        Node* new_node = new Node(x); // create new node
        if (head == nullptr) { // if list empty
            head = tail = new_node; // both point to new node
        }
        else {
            tail->next = new_node; // link current tail to new node
            tail = new_node; // update tail
        }
    }
    /*====================================
      Function: push_middle(int x, int pos)
      Type: Mutator
      Purpose: Insert new node at specific position (0-based)
    =====================================*/
    void push_middle(int x, int pos) {
        if (pos <= 0) { // insert at beginning
            push_front(x);
            return;
        }
        Node* temp = head; // start traversal
        int count = 0;
        // move to position-1
        while (temp != nullptr && count < pos - 1) {
            temp = temp->next;
            count++;
        }
        if (temp == nullptr || temp == tail) { // beyond end, insert at tail
            push_back(x);
            return;
        }
        // create and insert new node
        Node* new_node = new Node(x);
        new_node->next = temp->next; // link new node to next node
        temp->next = new_node; // link previous node to new node
    }
    /*====================================
      Function: pop_front()
      Type: Mutator
      Purpose: Delete first node
    =====================================*/
    void pop_front() {
        if (head == nullptr)
            throw runtime_error("Error: Cannot pop from empty list.");
        Node* temp = head; // store old head
        head = head->next; // move head forward
        if (head == nullptr)
            tail = nullptr; // list became empty
        delete temp; // delete old head
    }
    /*====================================
      Function: pop_back()
      Type: Mutator
      Purpose: Delete last node
    =====================================*/
    void pop_back() {
        if (head == nullptr)
            throw runtime_error("Error: Cannot pop from empty list.");
        if (head == tail) { // if only one node
            delete head;
            head = tail = nullptr;
            return;
        }
        Node* temp = head;
        // move until second-last node
        while (temp->next != tail)
            temp = temp->next;
        delete tail; // delete last node
        tail = temp; // update tail
        tail->next = nullptr; // new tail's next is null
    }
    /*====================================
      Function: erase(int pos)
      Type: Mutator
      Purpose: Delete node at specific position (1-based index)
    =====================================*/
    void erase(int pos) {
        if (head == nullptr)
            throw runtime_error("Error: Cannot erase from empty list.");
        if (pos <= 1) { // delete first node
            pop_front();
            return;
        }
        Node* temp = head;
        int count = 1;
        // move to node before target
        while (temp != nullptr && count < pos - 1) {
            temp = temp->next;
            count++;
        }
        if (temp == nullptr || temp->next == nullptr)
            throw runtime_error("Error: Invalid position for erase.");
        Node* delNode = temp->next; // node to delete
        temp->next = delNode->next; // bypass node
        if (delNode == tail)
            tail = temp; // update tail if last node deleted
        delete delNode; // delete node
    }
    /*====================================
      Function: print()
      Type: Accessor
      Purpose: Print all nodes from head to tail
    =====================================*/
    void print() {
        if (head == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        Node* temp = head;
        cout << "List: ";
        while (temp != nullptr) {
            cout << temp->data << " -> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
    /*====================================
      Function: size()
      Type: Accessor
      Purpose: Return total number of nodes
    =====================================*/
    int size() {
        int count = 0;
        Node* temp = head;
        while (temp != nullptr) { // traverse all nodes
            count++;
            temp = temp->next;
        }
        return count;
    }
    /*====================================
      Function: count(int x)
      Type: Accessor
      Purpose: Count occurrences of given value
    =====================================*/
    int count(int x) {
        int c = 0;
        Node* temp = head;
        while (temp != nullptr) {
            if (temp->data == x)
                c++;
            temp = temp->next;
        }
        return c;
    }
    /*====================================
      Function: get_head()
      Type: Accessor
      Purpose: Return value at head node
    =====================================*/
    int get_head() {
        if (head == nullptr)
            throw runtime_error("Error: List is empty, no head element.");
        return head->data;
    }
    /*====================================
      Function: clear()
      Type: Mutator
      Purpose: Delete all nodes safely and empty the list
    =====================================*/
    void clear() {
        Node* temp = head; // start from head
        while (temp != nullptr) {
            Node* nextNode = temp->next;// store next before deleting
            delete temp; // free current node
            temp = nextNode; // move to next
        }
        head = tail = nullptr; // reset list pointers
        cout << "List cleared successfully." << endl;
    }
};
/*====================================
  MAIN FUNCTION
====================================*/
int main() {
    try {
        list l;
        cout << "------------Singly Linked List-----------" << endl;
        cout << "---------Push-Front Insertion----------" << endl;
        l.push_front(1);
        l.push_front(2);
        l.push_front(3);
        l.push_front(4);
        l.push_front(5);
        l.print();
        cout << "---------Push-Back Insertion----------" << endl;
        l.push_back(6);
        l.print();
        cout << "---------Push-Middle Insertion----------" << endl;
        l.push_middle(7, 2);
        l.print();
        cout << "---------Erase (delete position 3)----------" << endl;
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
        l.push_back(5);
        l.push_back(5);
        l.push_front(5);
        l.print();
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