#pragma once

#include <iostream>
#include <iterator>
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
         * functions:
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

        class ConstIterator;

        ConstIterator begin() const;

        ConstIterator end() const;

        SortedList &insert(const T &data); //inserts a new element to the list

        SortedList &remove(ConstIterator it); //  removes an element from the list

        int length() const { return counter; }; // returns the number of elements in the list
    };

    // in SortedList :

    template<class T>
    class SortedList<T>::ConstIterator {
        /**
         * operators:
         * 5. operator* - returns the element the iterator points to
         * 6. operator++ - advances the iterator to the next element
         * 7. operator!= - returns true if the iterator points to a different element
         *
         */
        const Node *current;

        // private so no other user than SortedList will create iterators by passing nodes
        ConstIterator(const Node *node) : current(node) {
        }

        friend class SortedList;

    public:
        ConstIterator() : current(nullptr) {
        }

        // copy c'tor is the default, becuase don't change the iterator so doesn't matter that point to same location.
        // the iterator isn't the owner of the memory in node
        ConstIterator(const ConstIterator &other) = default;

        // same reasons
        ConstIterator &operator=(const ConstIterator &other) = default;

        ~ConstIterator() = default;

        // returns the element the iterator points to
        const T &operator*() const;

        // advances the iterator to the next element
        ConstIterator &operator++();

        // returns true if the iterator points to a different element
        bool operator!=(const ConstIterator &other) const;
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
        SortedList temp(other);
        Node *tempHead = head;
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
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }

    template<typename T>
    SortedList<T> &SortedList<T>::insert(const T &data) {
        if (head == nullptr || head->data < data) {
            head = new Node(data, head);
            counter++;
            return *this;
        }
        Node *newNode = new Node(data);
        Node *curr = head;
        while (curr->next != nullptr) {
            if (curr->next->data < data) {
                newNode->next = curr->next;
                curr->next = newNode;
                break;
            }
            curr = curr->next;
        }
        if (curr->next == nullptr) {
            curr->next = newNode;
        }
        counter++;
        return *this;
    }

    template<typename T>
    SortedList<T> &SortedList<T>::remove(ConstIterator it) {
        if (it.current == nullptr) {
            return *this;
        }
        if (head == it.current) {
            Node *temp = head;
            head = head->next;
            temp->next = nullptr;
            delete temp;
            counter--;
            return *this;
        }
        Node *curr = head;
        Node *prev = nullptr;
        while (curr != nullptr && curr != it.current) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr) {
            return *this;
        }
        prev->next = curr->next;
        curr->next = nullptr;
        delete curr;
        counter--;
        return *this;
    }

    // in ConstIterator :

    template<typename T>
    typename SortedList<T>::ConstIterator SortedList<T>::begin() const {
        return ConstIterator(head);
    }

    template<typename T>
    typename SortedList<T>::ConstIterator SortedList<T>::end() const {
        return ConstIterator(nullptr);
    }

    template<typename T>
    const T &SortedList<T>::ConstIterator::operator*() const {
    }

    template<typename T>
    typename SortedList<T>::ConstIterator &SortedList<T>::ConstIterator::operator++() {
    }

    template<typename T>
    bool SortedList<T>::ConstIterator::operator!=(const ConstIterator &other) const {
    }
}
