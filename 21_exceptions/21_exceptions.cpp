#include <iostream>
using namespace std;

template <typename T>
class Stack {
private:
    T* data;
    size_t capacity;
    size_t topIndex;

public:
    Stack(size_t maxCapacity) : capacity(maxCapacity), topIndex(0) {
        if (capacity == 0) {
            throw invalid_argument("Error: Stack capacity must be greater than zero.");
        }
        try {
            data = new T[capacity];
        }
        catch (const bad_alloc&) {
            throw runtime_error("Error: Failed to allocate memory for the stack.");
        }
    }

    ~Stack() {
        delete[] data;
    }

    bool isEmpty() const {
        return topIndex == 0;
    }

    bool isFull() const {
        return topIndex == capacity;
    }

    size_t size() const {
        return topIndex;
    }

    void push(const T& value) {
        if (isFull()) {
            throw overflow_error("Error: Stack overflow. Cannot push to a full stack.");
        }
        data[topIndex++] = value;
    }

    T pop() {
        if (isEmpty()) {
            throw underflow_error("Error: Stack underflow. Cannot pop from an empty stack.");
        }
        return data[--topIndex];
    }

    T& peek() {
        if (isEmpty()) {
            throw out_of_range("Error: Stack is empty. No top element to peek.");
        }
        return data[topIndex - 1];
    }
};

int main() {
    try {
        Stack<int> invalidStack(0);
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    try {
        Stack<int> hugeStack(1000000000000);
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    Stack<int> st(2);

    try {
        st.pop();
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    try {
        st.peek();
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }

    try {
        st.push(10);
        st.push(20);
        cout << "Top element: " << st.peek() << "\n";
        st.push(30);
    }
    catch (const exception& e) {
        cout << "Exception caught: " << e.what() << "\n";
    }
}
