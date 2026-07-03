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

            // node constructor
            Node(const T &data, Node *next = nullptr) : data(data), next(next) {
            }
        };

        Node *head;
        int counter;

    public:
        // creates an empty list
        SortedList();

        // copy constructor
        SortedList(const SortedList &other);

        // assignment operator=
        SortedList &operator=(const SortedList &other);

        //destructor
        ~SortedList();

        class ConstIterator;

        // returns a const iterator pointing to the head of the list
        ConstIterator begin() const;

        // returns a const iterator pointing to the end of the list
        ConstIterator end() const;

        // inserts a new element to the list
        SortedList &insert(const T &data);

        // removes an element from the list
        SortedList &remove(ConstIterator it);

        // returns a new list with elements that satisfy a given condition
        template<class Prediction>
        SortedList filter(Prediction predict) const;

        // returns a new list with elements that were modified by an operation
        template<class Operation>
        SortedList apply(Operation op) const;

        // returns the number of elements in the list
        int length() const { return counter; };
    };

    // in SortedList :

    template<class T>
    class SortedList<T>::ConstIterator {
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
    SortedList<T>::SortedList(const SortedList &other) : head(nullptr), counter(other.counter) {
        if (other.head == nullptr) {
            return;
        }
        try {
            head = new Node(other.head->data);
            Node *tempHead = head;
            Node *tempOther = other.head->next;
            while (tempOther != nullptr) {
                tempHead->next = new Node(tempOther->data);
                tempOther = tempOther->next;
                tempHead = tempHead->next;
            }
        } catch (...) {
            // free the memory created until the error.
            while (head != nullptr) {
                Node *temp = head;
                head = head->next;
                delete temp;
            }
            throw;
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
        if (head == nullptr || data > head->data) {
            head = new Node(data, head);
            counter++;
            return *this;
        }
        Node *curr = head;
        while (curr->next != nullptr && !(data > curr->next->data)) {
            curr = curr->next;
        }
        Node *newNode = new Node(data);
        newNode->next = curr->next;
        curr->next = newNode;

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

    template<typename T>
    template<class Prediction>
    SortedList<T> SortedList<T>::filter(Prediction predict) const {
        SortedList filteredList;
        for (const T &element: *this) {
            if (predict(element)) {
                filteredList.insert(element);
            }
        }
        return filteredList;
    }

    template<typename T>
    template<class Operation>
    SortedList<T> SortedList<T>::apply(Operation op) const {
        SortedList result;
        for (const T &element: *this) {
            result.insert(op(element));
        }
        return result;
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
        if (current == nullptr) {
            throw std::out_of_range("Iterator is out of range");
        }
        return current->data;
    }

    template<typename T>
    typename SortedList<T>::ConstIterator &SortedList<T>::ConstIterator::operator++() {
        if (current == nullptr) {
            throw std::out_of_range("Iterator already pointing to the last element");
        }
        current = current->next;
        return *this;
    }

    template<typename T>
    bool SortedList<T>::ConstIterator::operator!=(const ConstIterator &other) const {
        return current != other.current;
    }
}
