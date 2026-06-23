#pragma once

#include <iostream>
#include <stdexcept>

namespace mtm {
    template<typename T>
    class SortedList {
        struct Node {
            T data; // current element data
            Node *next; // next element in the list

            // solo node constructor
            Node(const T &data, Node *next = nullptr) : data(data), next(next) {
            }
        };

        Node *head;
        int counter;

    public:
        /**
         *
         * the class should support the following public interface:
         * if needed, use =defualt / =delete

         * iterator:
         * 5. class ConstIterator;
         * 6. begin method
         * 7. end method
         *
         * functions:
         * 8. insert - inserts a new element to the list
         * 9. remove - removes an element from the list
         * 10. length - returns the number of elements in the list
         * 11. filter - returns a new list with elements that satisfy a given condition
         * 12. apply - returns a new list with elements that were modified by an operation
         */
        // creates an empty list
        SortedList();

        // copy constructor
        SortedList(const SortedList &other);

        // assignment operator=
        SortedList &operator=(const SortedList &other);

        //destructor
        ~SortedList();
    };

    template<class T>
    class SortedList<T>::ConstIterator {
        /**
         * the class should support the following public interface:
         * if needed, use =defualt / =delete
         *
         * constructors and destructor:
         * 1. a ctor(or ctors) your implementation needs
         * 2. copy constructor
         * 3. operator= - assignment operator
         * 4. ~ConstIterator() - destructor
         *
         * operators:
         * 5. operator* - returns the element the iterator points to
         * 6. operator++ - advances the iterator to the next element
         * 7. operator!= - returns true if the iterator points to a different element
         *
         */
    };

    template<typename T>
    SortedList<T>::SortedList() : head(nullptr), counter(0) {
    }

    template<typename T>
    SortedList<T>::SortedList(const SortedList &other) : head(nullptr), counter(0) {
        if (other.head == nullptr) {
            return;
        }
        head = new Node(other.head->data);
        counter++;
        Node *tempHead = head;
        Node *tempOther = other.head->next;
        while (tempOther != nullptr) {
            tempHead->next = new Node(tempOther->data);
            tempOther = tempOther->next;
            tempHead = tempHead->next;
            counter++;
        }
    }

    template<typename T>
    SortedList<T> &SortedList<T>::operator=(const SortedList &other) {
        if (this == &other) {
            return *this;
        }
        SortedList<T> temp(other);
        Node* tempHead = head;
        head = temp.head;
        temp.head = tempHead;

        int tempCounter = counter;
        counter = temp.counter;
        temp.counter = tempCounter;

        return *this;
    }

    template<typename T>
    SortedList<T>::~SortedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
    }
}
