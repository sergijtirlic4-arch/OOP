#include <iostream>
using namespace std;

template <typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    size_t count;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), count(0) {}

    ~DoublyLinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }

    size_t size() const { return count; }
    bool isEmpty() const { return count == 0; }

    void push_front(const T& value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            head = tail = newNode;
        }
        else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    void push_back(const T& value) {
        Node* newNode = new Node(value);
        if (isEmpty()) {
            head = tail = newNode;
        }
        else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    void pop_front() {
        if (isEmpty()) {
            throw underflow_error("Error: Cannot pop_front from an empty list.");
        }
        Node* temp = head;
        if (head == tail) {
            head = tail = nullptr;
        }
        else {
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        count--;
    }

    void pop_back() {
        if (isEmpty()) {
            throw underflow_error("Error: Cannot pop_back from an empty list.");
        }
        Node* temp = tail;
        if (head == tail) {
            head = tail = nullptr;
        }
        else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
        count--;
    }

    T& front() {
        if (isEmpty()) {
            throw out_of_range("Error: List is empty, no front element.");
        }
        return head->data;
    }

    T& back() {
        if (isEmpty()) {
            throw out_of_range("Error: List is empty, no back element.");
        }
        return tail->data;
    }

    void insert(size_t index, const T& value) {
        if (index > count) {
            throw out_of_range("Error: Invalid position for insertion.");
        }
        if (index == 0) {
            push_front(value);
            return;
        }
        if (index == count) {
            push_back(value);
            return;
        }

        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }

        Node* newNode = new Node(value);
        newNode->prev = current->prev;
        newNode->next = current;
        current->prev->next = newNode;
        current->prev = newNode;
        count++;
    }

    void removeAt(size_t index) {
        if (isEmpty()) {
            throw underflow_error("Error: List is empty.");
        }
        if (index >= count) {
            throw out_of_range("Error: Invalid position for removal.");
        }
        if (index == 0) {
            pop_front();
            return;
        }
        if (index == count - 1) {
            pop_back();
            return;
        }

        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }

        current->prev->next = current->next;
        current->next->prev = current->prev;
        delete current;
        count--;
    }

    T& at(size_t index) {
        if (index >= count) {
            throw out_of_range("Error: Index out of range.");
        }
        Node* current = head;
        for (size_t i = 0; i < index; ++i) {
            current = current->next;
        }
        return current->data;
    }
};

int stringToInt(const string& str) {
    if (str.empty()) {
        throw invalid_argument("Conversion error: Empty string provided.");
    }

    const long long MAX_INT_VAL = 2147483647;
    const long long MIN_INT_VAL = -2147483648;

    size_t i = 0;
    int sign = 1;

    if (str[i] == '-') {
        sign = -1;
        i++;
    }
    else if (str[i] == '+') {
        i++;
    }

    if (i == str.length()) {
        throw invalid_argument("Conversion error: String contains no digits.");
    }

    long long result = 0;

    for (; i < str.length(); ++i) {
        if (!isdigit(static_cast<unsigned char>(str[i]))) {
            throw invalid_argument("Conversion error: String contains invalid characters ('" + str + "').");
        }

        int digit = str[i] - '0';
        result = result * 10 + digit;

        if (sign == 1 && result > MAX_INT_VAL) {
            throw overflow_error("Conversion error: Number is too large for int.");
        }
        if (sign == -1 && (-result) < MIN_INT_VAL) {
            throw overflow_error("Conversion error: Number is too small for int.");
        }
    }

    return static_cast<int>(result * sign);
}

int main() {
    DoublyLinkedList<int> list;

    try {
        list.pop_front();
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    list.push_back(10);
    list.push_back(20);
    list.push_front(5);

    try {
        cout << "Element at index 1: " << list.at(1) << "\n";
        cout << "Attempting to access index 10...\n";
        cout << list.at(10) << "\n";
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    try {
        cout << "Attempting to insert at position 99...\n";
        list.insert(99, 100);
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    string tests[] = { "8312", "-450", "1000000000000", "-999999999999", "abc", "12a34", "" };

    for (const auto& testStr : tests) {
        try {
            int val = stringToInt(testStr);
            cout << "String \"" << testStr << "\" -> Number: " << val << "\n";
        }
        catch (const exception& e) {
            cout << "String \"" << testStr << "\" -> Exception: " << e.what() << "\n";
        }
    }
}
