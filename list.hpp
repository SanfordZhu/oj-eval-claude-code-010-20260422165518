#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {

template<typename T>
class list {
protected:
    class node {
    public:
        T *data;
        node *prev;
        node *next;

        node() : data(nullptr), prev(nullptr), next(nullptr) {}
        node(const T &val) : data(nullptr), prev(nullptr), next(nullptr) {
            data = new T(val);
        }
        ~node() {
            delete data;
        }
    };

    node *head;  // sentinel head
    node *tail;  // sentinel tail
    size_t len;

    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        ++len;
        return cur;
    }

    node *erase(node *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        --len;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        node *ptr;
        const list *container;
    public:
        iterator() : ptr(nullptr), container(nullptr) {}
        iterator(node *p, const list *c) : ptr(p), container(c) {}

        iterator operator++(int) {
            if (ptr == nullptr || ptr == container->tail)
                throw invalid_iterator();
            iterator tmp(*this);
            ptr = ptr->next;
            return tmp;
        }
        iterator & operator++() {
            if (ptr == nullptr || ptr == container->tail)
                throw invalid_iterator();
            ptr = ptr->next;
            return *this;
        }
        iterator operator--(int) {
            if (ptr == nullptr || ptr->prev == container->head)
                throw invalid_iterator();
            iterator tmp(*this);
            ptr = ptr->prev;
            return tmp;
        }
        iterator & operator--() {
            if (ptr == nullptr || ptr->prev == container->head)
                throw invalid_iterator();
            ptr = ptr->prev;
            return *this;
        }
        T & operator *() const {
            if (ptr == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return *(ptr->data);
        }
        T * operator ->() const {
            if (ptr == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return ptr->data;
        }
        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }
        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        friend class list;
        friend class const_iterator;
    };

    class const_iterator {
    private:
        const node *ptr;
        const list *container;
    public:
        const_iterator() : ptr(nullptr), container(nullptr) {}
        const_iterator(const node *p, const list *c) : ptr(p), container(c) {}
        const_iterator(const iterator &it) : ptr(it.ptr), container(it.container) {}

        const_iterator operator++(int) {
            if (ptr == nullptr || ptr == container->tail)
                throw invalid_iterator();
            const_iterator tmp(*this);
            ptr = ptr->next;
            return tmp;
        }
        const_iterator & operator++() {
            if (ptr == nullptr || ptr == container->tail)
                throw invalid_iterator();
            ptr = ptr->next;
            return *this;
        }
        const_iterator operator--(int) {
            if (ptr == nullptr || ptr->prev == container->head)
                throw invalid_iterator();
            const_iterator tmp(*this);
            ptr = ptr->prev;
            return tmp;
        }
        const_iterator & operator--() {
            if (ptr == nullptr || ptr->prev == container->head)
                throw invalid_iterator();
            ptr = ptr->prev;
            return *this;
        }
        const T & operator *() const {
            if (ptr == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return *(ptr->data);
        }
        const T * operator ->() const {
            if (ptr == nullptr || ptr == container->head || ptr == container->tail)
                throw invalid_iterator();
            return ptr->data;
        }
        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }
        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }
        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        friend class list;
    };

    list() : len(0) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
    }

    list(const list &other) : len(0) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        for (node *cur = other.head->next; cur != other.tail; cur = cur->next) {
            push_back(*(cur->data));
        }
    }

    virtual ~list() {
        clear();
        delete head;
        delete tail;
    }

    list &operator=(const list &other) {
        if (this == &other) return *this;
        clear();
        for (node *cur = other.head->next; cur != other.tail; cur = cur->next) {
            push_back(*(cur->data));
        }
        return *this;
    }

    const T & front() const {
        if (empty()) throw container_is_empty();
        return *(head->next->data);
    }

    const T & back() const {
        if (empty()) throw container_is_empty();
        return *(tail->prev->data);
    }

    iterator begin() {
        return iterator(head->next, this);
    }

    const_iterator cbegin() const {
        return const_iterator(head->next, this);
    }

    iterator end() {
        return iterator(tail, this);
    }

    const_iterator cend() const {
        return const_iterator(tail, this);
    }

    virtual bool empty() const {
        return len == 0;
    }

    virtual size_t size() const {
        return len;
    }

    virtual void clear() {
        node *cur = head->next;
        while (cur != tail) {
            node *tmp = cur;
            cur = cur->next;
            delete tmp;
        }
        head->next = tail;
        tail->prev = head;
        len = 0;
    }

    virtual iterator insert(iterator pos, const T &value) {
        if (pos.container != this) throw invalid_iterator();
        node *cur = new node(value);
        insert(pos.ptr, cur);
        return iterator(cur, this);
    }

    virtual iterator erase(iterator pos) {
        if (pos.container != this) throw invalid_iterator();
        if (pos.ptr == head || pos.ptr == tail) throw invalid_iterator();
        if (empty()) throw container_is_empty();
        node *to_erase = pos.ptr;
        node *next_node = to_erase->next;
        erase(to_erase);
        delete to_erase;
        return iterator(next_node, this);
    }

    void push_back(const T &value) {
        node *cur = new node(value);
        cur->prev = tail->prev;
        cur->next = tail;
        tail->prev->next = cur;
        tail->prev = cur;
        ++len;
    }

    void pop_back() {
        if (empty()) throw container_is_empty();
        node *to_remove = tail->prev;
        to_remove->prev->next = tail;
        tail->prev = to_remove->prev;
        --len;
        delete to_remove;
    }

    void push_front(const T &value) {
        node *cur = new node(value);
        cur->next = head->next;
        cur->prev = head;
        head->next->prev = cur;
        head->next = cur;
        ++len;
    }

    void pop_front() {
        if (empty()) throw container_is_empty();
        node *to_remove = head->next;
        head->next = to_remove->next;
        to_remove->next->prev = head;
        --len;
        delete to_remove;
    }

    void sort() {
        if (len <= 1) return;

        // Collect data pointers into an array, sort using sjtu::sort, then relink
        size_t n = len;
        T **arr = new T*[n];
        node *cur = head->next;
        for (size_t i = 0; i < n; ++i) {
            arr[i] = cur->data;
            cur = cur->next;
        }

        sjtu::sort<T*>(arr, arr + n, [](const T* const &a, const T* const &b) -> bool {
            return *a < *b;
        });

        // Relink nodes in sorted order
        cur = head->next;
        for (size_t i = 0; i < n; ++i) {
            cur->data = arr[i];
            cur = cur->next;
        }

        delete[] arr;
    }

    void merge(list &other) {
        if (this == &other) return;

        node *a = head->next;
        node *b = other.head->next;

        while (a != tail && b != other.tail) {
            if (*(b->data) < *(a->data)) {
                // Take b and insert before a
                node *next_b = b->next;
                // Remove b from other
                b->prev->next = b->next;
                b->next->prev = b->prev;
                // Insert b before a
                b->prev = a->prev;
                b->next = a;
                a->prev->next = b;
                a->prev = b;
                ++len;
                --other.len;
                b = next_b;
            } else {
                a = a->next;
            }
        }

        // Append remaining elements from other
        if (b != other.tail) {
            node *last = tail->prev;
            last->next = b;
            b->prev = last;
            other.tail->prev->next = tail;
            tail->prev = other.tail->prev;
            len += other.len;
            other.len = 0;
        }

        // Reset other to empty
        other.head->next = other.tail;
        other.tail->prev = other.head;
    }

    void reverse() {
        if (len <= 1) return;

        node *cur = head->next;
        node *end = tail;

        while (cur != end) {
            node *next_node = cur->next;
            node *prev_node = cur->prev;

            cur->next = prev_node;
            cur->prev = next_node;

            cur = next_node;
        }

        // Swap head and tail connections
        node *old_first = head->next;
        node *old_last = tail->prev;

        head->next = old_last;
        old_last->prev = head;
        tail->prev = old_first;
        old_first->next = tail;
    }

    void unique() {
        if (len <= 1) return;
        node *cur = head->next;
        while (cur != tail && cur->next != tail) {
            if (*(cur->data) == *(cur->next->data)) {
                node *to_remove = cur->next;
                cur->next = to_remove->next;
                to_remove->next->prev = cur;
                --len;
                delete to_remove;
            } else {
                cur = cur->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP
