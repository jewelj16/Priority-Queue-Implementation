#include <iostream>
#include <ctime>
#include <cstdlib>
#include <stdexcept>

using namespace std;

template <typename T>
class deque {
private:
    T* dequeElements;
    int frontPtr, backPtr; 
    int currElementsCount; 
    int currSizeAllocated; 

    int getNextPtrVal(int ptr) { 
        return (ptr+1)%currSizeAllocated;
    }

    int getPrevPtrVal(int ptr) { 
        if (ptr == 0) {
            return currSizeAllocated - 1;
        }

        return ptr-1;
    }

    void growQueueSize() { 
        if (currElementsCount < currSizeAllocated) {
            return;
        }

        int newSize = 1;
        if (currSizeAllocated > 0) {
            newSize = 2*currSizeAllocated;
        }

        T* newDequeStorageArea = new T[newSize];
        for (int i=0; i<currElementsCount; i++) {
            int ind = (frontPtr+i)%currSizeAllocated;
            newDequeStorageArea[i] = dequeElements[ind];
        }

        frontPtr=0, backPtr=currSizeAllocated-1;
        currSizeAllocated = newSize;

        delete[] dequeElements;
        dequeElements = newDequeStorageArea;
    }

    void clearDeque() { 
        delete[] dequeElements;
        dequeElements = nullptr;
        currElementsCount = 0;
        currSizeAllocated = 0;
        frontPtr = 0;
        backPtr = -1;
    }

    void resizeDeque(int newSize, T defValue) {
        if (newSize < 0 || (newSize == currElementsCount)) return;

        if (newSize==0) {
            clearDeque();
            return;
        }

        if (newSize < currElementsCount) {
            T* newDequeStorageArea = new T[newSize];
            for (int i=0; i<newSize; i++) {
                int ind = (frontPtr+i)%currSizeAllocated;
                newDequeStorageArea[i] = dequeElements[ind];
            }
            
            frontPtr=0, backPtr=newSize-1;
            currSizeAllocated=newSize;
            currElementsCount=newSize;

            delete[] dequeElements;
            dequeElements = newDequeStorageArea;
            return;
        }

        T* newDequeStorageArea = new T[newSize];
        for (int i=0; i<currElementsCount; i++) {
            int ind = (frontPtr+i)%currSizeAllocated;
            newDequeStorageArea[i] = dequeElements[ind];
        }

        for (int i=currElementsCount; i<newSize; i++) {
            newDequeStorageArea[i] = defValue;
        }
        
        frontPtr=0, backPtr=newSize-1;
        currSizeAllocated=newSize;
        currElementsCount=newSize;
        delete[] dequeElements;
        dequeElements = newDequeStorageArea;
        return;

    }

    void setElementsOfDequeue(T val) { 
        for (int i=frontPtr; i<=backPtr; i++) {
            dequeElements[i] = val;
        }
    }

    void createAndInitializeDequeue(int n, T defaultVal) { 
        dequeElements = new T[n];
        frontPtr = 0;
        backPtr = n-1;
        currSizeAllocated = n;
        currElementsCount = n;
        setElementsOfDequeue(defaultVal);
    }

public:
    deque() {
        dequeElements = nullptr;
        frontPtr = 0;
        backPtr = -1;
        currElementsCount = 0;
        currSizeAllocated = 0;
    }

    deque(int n) {
        T defaultValue = T();
        createAndInitializeDequeue(n, defaultValue);
    }

    deque(int n, T x) {
        createAndInitializeDequeue(n, x);
    }

    ~deque() {
        delete[] dequeElements;
    }

    void push_back(T element) { 
        growQueueSize();
        backPtr=getNextPtrVal(backPtr);
        dequeElements[backPtr]=element;
        currElementsCount++;
    }

    void pop_back() { 
        if (currElementsCount > 0) {
            currElementsCount--;
            backPtr=getPrevPtrVal(backPtr);
        }
    }

    void push_front(T element) { 
        growQueueSize();
        currElementsCount++;
        frontPtr=getPrevPtrVal(frontPtr);
        dequeElements[frontPtr] = element;
    }

    void pop_front() { 
        if (currElementsCount > 0) {
            currElementsCount--;
            frontPtr=getNextPtrVal(frontPtr);
        }
    }

    T front() { 
        if (currElementsCount > 0) {
            return dequeElements[frontPtr];
        }

        return T();
    }

    T back() { 
        if (currElementsCount > 0) {
            return dequeElements[backPtr];
        }

        return T();
    }

    T& operator[](int index) {
        int lastIndexFromBack = -1*currElementsCount;
        if (index >= currElementsCount || index < lastIndexFromBack) {
            throw out_of_range("Index out of range");
        }

        int ind;

        if (index >= 0) {
            ind=(frontPtr+index)%currSizeAllocated;
        } else {
            int expectedIndex=backPtr+index+1;
            if (expectedIndex >= 0) {
                ind=expectedIndex%currSizeAllocated;
            } else {
                ind=(expectedIndex+currSizeAllocated)%currSizeAllocated;
            }
        }
        
        return dequeElements[ind];
    }

    deque& operator=(const deque& rhsDeque) {
        if (this != &rhsDeque) {
            delete[] dequeElements;
            currSizeAllocated = rhsDeque.currSizeAllocated;
            currElementsCount = rhsDeque.currElementsCount;
            frontPtr=0;
            backPtr=currElementsCount-1;
            
            if (currElementsCount > 0) {
                dequeElements = new T[currSizeAllocated];
                for (int i=0; i<currElementsCount; i++) {
                    int ind = (rhsDeque.frontPtr + i) % rhsDeque.currSizeAllocated;
                    dequeElements[i] = rhsDeque.dequeElements[ind];
                }
            } else {
                dequeElements=nullptr;
                currSizeAllocated=0;
            }
        }
        
        return *this;
    }

    bool empty() { 
        if (currElementsCount==0) {
            return true;
        }

        return false;
    }

    int size() { 
        return currElementsCount;
    }

    int capacity() { 
        return currSizeAllocated;
    }

    void resize(int n) { 
        resizeDeque(n, T());
    }

    void resize(int n, T d) { 
        resizeDeque(n, d);
    }

    void reserve(int newSize) {
        if (newSize <= currSizeAllocated) return;
        T* newDequeStorageArea = new T[newSize];
        for (int i=0; i<currElementsCount; i++) {
            int ind = (frontPtr+i)%currSizeAllocated;
            newDequeStorageArea[i] = dequeElements[ind];
        }
        
        frontPtr=0, backPtr=currElementsCount-1;
        currSizeAllocated=newSize;

        delete[] dequeElements;
        dequeElements=newDequeStorageArea;
        return;
    }

    void shrink_to_fit() {
        if (currSizeAllocated == currElementsCount) return;
        if (currElementsCount == 0) {
            clearDeque();
            return;
        }

        T* newDequeStorageArea = new T[currElementsCount];
        for (int i=0; i<currElementsCount; i++) {
            int ind = (frontPtr+i)%currSizeAllocated;
            newDequeStorageArea[i] = dequeElements[ind];
        }

        delete[] dequeElements;
        dequeElements=newDequeStorageArea;
        currSizeAllocated=currElementsCount;
        frontPtr=0, backPtr=currSizeAllocated-1;
    }

    void clear() {
        clearDeque();
    }
};

int main() {
    deque<int> dq;

    while (true) {
        int choice, arg1, arg2;
        cin >> choice;

        switch (choice) {
            case 1: { // dq of 0 size
                dq = deque<int>();
                break;
            }
            case 2: { // dq of N size & default values
                cin >> arg1;
                dq = deque<int>(arg1);
                break;
            }
            case 3: { // dq of N size, X default value
                cin >> arg1;
                cin >> arg2;
                dq = deque<int>(arg1, arg2);
                break;
            }
            case 4: { // push back X
                cin >> arg1;
                dq.push_back(arg1);
                break;
            }
            case 5: { // pop_back
                dq.pop_back();
                break;
            }
            case 6: { // push front
                cin >> arg1;
                dq.push_front(arg1);
                break;
            }
            case 7: { // pop front
                dq.pop_front();
                break;
            }
            case 8: { // front
                cout << dq.front() << endl;
                break;
            }
            case 9: { // back
                cout << dq.back() << endl;
                break;
            }
            case 10: { // at index i
                cin >> arg1;
                cout << dq[arg1] << endl;
                break;
            }
            case 11: { // empty
                cout << dq.empty() << endl;
                break;
            }
            case 12: { // size
                cout << dq.size() << endl;
                break;
            }
            case 13: { // resize n
                cin >> arg1;
                dq.resize(arg1);
                break;
            }
            case 14: { // resize n, d
                cin >> arg1;
                cin >> arg2;
                dq.resize(arg1, arg2);
                break;
            }
            case 15: { // reserve
                cin >> arg1;
                dq.reserve(arg1);
                break;
            }
            case 16: { // shrink
                dq.shrink_to_fit();
                break;
            }
            case 17: { // clear
                dq.clear();
                break;
            }
            case 18: { // capacity
                cout << dq.capacity() << endl;
                break;
            }
            default: {
                return 0;
            }
        }
    }

}