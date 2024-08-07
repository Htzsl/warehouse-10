#pragma once
#include <iostream>
#include <algorithm>
#include <cassert>

namespace bit {
    template<class T>
    class vector {
    public:
        typedef T* iterator;
        typedef const T* const_iterator;

        iterator begin() {
            return _start;
        }
        iterator end() {
            return _finish;
        }
        const_iterator cbegin() const {
            return _start;
        }
        const_iterator cend() const {
            return _finish;
        }

        // Constructors and destructors
        vector()
            :_start(nullptr)
            ,_finish(nullptr)
            ,_endofStorage(nullptr)
        {}

        vector(int n, const T& value = T()) {
            _start = new T[n];
            _finish = _start + n;
            _endOfStorage = _finish;
            std::fill(_start, _finish, value);
        }

        template<class InputIterator>
        vector(InputIterator first, InputIterator last) {
            size_t n = std::distance(first, last);
            _start = new T[n];
            _finish = _start + n;
            _endOfStorage = _finish;
            std::copy(first, last, _start);
        }

        vector(const vector<T>& v) {
            size_t n = v.size();
            _start = new T[n];
            _finish = _start + n;
            _endOfStorage = _finish;
            std::copy(v._start, v._finish, _start);
        }

        vector<T>& operator=(vector<T> v) {
            swap(v);
            return *this;
        }

        ~vector() {
            delete[] _start;
        }

        // Capacity
        size_t size() const {
            return _finish - _start;
        }
        size_t capacity() const {
            return _endOfStorage - _start;
        }

        void reserve(size_t n) {
            if (n > capacity()) {
                size_t sz = size();
                T* newStart = new T[n];
                std::copy(_start, _finish, newStart);
                delete[] _start;
                _start = newStart;
                _finish = _start + sz;
                _endOfStorage = _start + n;
            }
        }

        void resize(size_t n, const T& value = T()) {
            if (n < size()) {
                _finish = _start + n;
            }
            else if (n > size()) {
                reserve(n);
                std::fill(_finish, _start + n, value);
                _finish = _start + n;
            }
        }

        // Element access
        T& operator[](size_t pos) { return _start[pos]; }
        const T& operator[](size_t pos) const { return _start[pos]; }

        // Modifiers
        void push_back(const T& x) {
            if (_finish == _endOfStorage) {
                reserve(capacity() == 0 ? 1 : 2 * capacity());
            }
            *_finish++ = x;
        }

        void pop_back() {
            if (_finish != _start) {
                --_finish;
            }
        }

        void swap(vector<T>& v) {
            std::swap(_start, v._start);
            std::swap(_finish, v._finish);
            std::swap(_endOfStorage, v._endOfStorage);
        }

        iterator insert(iterator pos, const T& x) {
            assert(pos >= _start && pos <= _finish);
            size_t index = pos - _start;
            if (_finish == _endOfStorage) {
                reserve(capacity() == 0 ? 1 : 2 * capacity());
            }
            pos = _start + index;
            std::copy_backward(pos, _finish, _finish + 1);
            *pos = x;
            ++_finish;
            return pos;
        }

        iterator erase(iterator pos) {
            assert(pos >= _start && pos < _finish);
            if (pos + 1 != _finish) {
                std::copy(pos + 1, _finish, pos);
            }
            --_finish;
            return pos;
        }

    private:
        iterator _start;
        iterator _finish;
        iterator _endOfStorage;
    };

}


