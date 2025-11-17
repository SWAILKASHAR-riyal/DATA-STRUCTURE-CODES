
#include <iostream>
#include <stdexcept> // for runtime_error exceptions
using namespace std;
/*====================================
  Class: Node
  Represents a single node in the doubly linked list
====================================*/
class Node {
private:
    int data; // The actual data value stored in this node
    Node* next; // Pointer to the next node in the list
    Node* pre; // Pointer to the previous node in the list
public:
    // Constructor initializes node with data and optional links
    Node(int x, Node* n = nullptr, Node* p = nullptr) {
        data = x;
        next = n;
        pre = p;
    }
    // Accessor: returns node data
    int retrieve() { return data; }
    friend class list; // Grant list class access to private members
};
/*====================================
  Class: list
  Implements a doubly linked list with full functionality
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
      Purpose: Insert new node at the front of the list
    =====================================*/
    void push_front(int x) {
        Node* new_node = new Node(x); // create a new node with value x
        if (head == nullptr) { // if list is empty
            head = tail = new_node; // head and tail both point to new node
        }
        else {
            new_node->next = head; // new node’s next points to old head
            head->pre = new_node; // old head’s previous points to new node
            head = new_node; // head now points to new node
        }
    }
    /*====================================
      Function: push_back(int x)
      Type: Mutator
      Purpose: Insert new node at the end of the list
    =====================================*/
    void push_back(int x) {
        Node* new_node = new Node(x); // create a new node
        if (head == nullptr) { // if list is empty
            head = tail = new_node; // both head and tail point to new node
        }
        else {
            tail->next = new_node; // current tail points forward to new node
            new_node->pre = tail; // new node’s previous points to old tail
            tail = new_node; // tail moves to new node
        }
    }
    /*====================================
      Function: push_middle(int x, int pos)
      Type: Mutator
      Purpose: Insert new node at a specific position (0-based index)
    =====================================*/
    void push_middle(int x, int pos) {
        if (pos <= 0) { // if inserting at start
            push_front(x);
            return;
        }
        Node* temp = head; // start traversal from head
        int count = 0; // position counter
        // move temp to (pos-1)th node
        while (temp != nullptr && count < pos - 1) {
            temp = temp->next;
            count++;
        }
        if (temp == nullptr || temp == tail) { // if beyond tail, insert at end
            push_back(x);
            return;
        }
        // create and insert new node between temp and its next
        Node* new_node = new Node(x);
        Node* nextNode = temp->next; // store pointer to next node
        temp->next = new_node; // link current node to new node
        new_node->pre = temp; // link back new node to temp
        new_node->next = nextNode; // link forward to nextNode
        nextNode->pre = new_node; // link nextNode back to new node
    }
    /*====================================
      Function: pop_front()
      Type: Mutator
      Purpose: Delete node from the front
    =====================================*/
    void pop_front() {
        if (head == nullptr) // if list is empty
            throw runtime_error("Error: Cannot pop from empty list.");
        Node* temp = head; // store pointer to current head
        head = head->next; // move head forward
        if (head != nullptr) // if list not empty after removal
            head->pre = nullptr; // remove backward link
        else
            tail = nullptr; // list became empty
        delete temp; // free removed node
    }
    /*====================================
      Function: pop_back()
      Type: Mutator
      Purpose: Delete node from the end
    =====================================*/
    void pop_back() {
        if (head == nullptr)
            throw runtime_error("Error: Cannot pop from empty list.");
        Node* temp = tail; // store pointer to current tail
        tail = tail->pre; // move tail backward
        if (tail != nullptr)
            tail->next = nullptr; // remove next link of new tail
        else
            head = nullptr; // list became empty
        delete temp; // free removed node
    }
    /*====================================
      Function: erase(int pos)
      Type: Mutator
      Purpose: Delete node at specific position (1-based index)
    =====================================*/
    void erase(int pos) {
        if (head == nullptr)
            throw runtime_error("Error: Cannot erase from empty list.");
        if (pos <= 1) { pop_front(); return; } // if first position, use pop_front
        Node* temp = head;
        int count = 1; // start counting from head
        // traverse to the desired position
        while (temp != nullptr && count < pos) {
            temp = temp->next;
            count++;
        }
        if (temp == nullptr) // if position invalid
            throw runtime_error("Error: Invalid position for erase.");
        if (temp == tail) { // if deleting last node
            pop_back();
            return;
        }
        // link previous node and next node, bypassing temp
        Node* prevNode = temp->pre;
        Node* nextNode = temp->next;
        prevNode->next = nextNode;
        nextNode->pre = prevNode;
        delete temp; // delete node safely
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
        Node* temp = head; // start from head
        cout << "List: ";
        while (temp != nullptr) { // traverse forward
            cout << temp->data << " <=> ";
            temp = temp->next;
        }
        cout << "NULL" << endl;
    }
    /*====================================
      Function: display_reverse()
      Type: Accessor
      Purpose: Print list in reverse using tail pointer
    =====================================*/
    void display_reverse() {
        if (tail == nullptr) {
            cout << "List is empty." << endl;
            return;
        }
        Node* temp = tail; // start from tail
        cout << "Reverse List: ";
        while (temp != nullptr) { // traverse backward
            cout << temp->data << " <=> ";
            temp = temp->pre;
        }
        cout << "NULL" << endl;
    }
    /*====================================
      Function: size()
      Type: Accessor
      Purpose: Return total number of nodes in list
    =====================================*/
    int size() {
        int count = 0; // counter for nodes
        Node* temp = head; // start from head
        while (temp != nullptr) { // traverse till end
            count++;
            temp = temp->next;
        }
        return count; // return total count
    }
    /*====================================
      Function: count(int x)
      Type: Accessor
      Purpose: Count occurrences of a given value in list
    =====================================*/
    int count(int x) {
        int c = 0; // counter for occurrences
        Node* temp = head; // start from head
        while (temp != nullptr) { // traverse all nodes
            if (temp->data == x) // if value matches
                c++;
            temp = temp->next;
        }
        return c; // return count
    }
    /*====================================
      Function: get_head()
      Type: Accessor
      Purpose: Return data stored at head node
    =====================================*/
    int get_head() {
        if (head == nullptr)
            throw runtime_error("Error: List is empty, no head element.");
        return head->data; // return head’s data
    }
    /*====================================
      Function: clear()
      Type: Mutator
      Purpose: Delete all nodes safely and empty the list
    =====================================*/
    void clear() {
        Node* temp = head; // start from head
        while (temp != nullptr) { // traverse all nodes
            Node* nextNode = temp->next;// store next before deletion
            delete temp; // delete current node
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
        cout << "------------Doubly Linked List-----------" << endl;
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
        cout << "---------Display Reverse----------" << endl;
        l.display_reverse();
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

