#pragma once
#include <iostream>
using namespace std;

namespace Htzsl {
	template<class T>
	struct List_Node {
		T _data;
		List_Node<T>* _next;
		List_Node<T>* _prev;

		List_Node(const T& data = T())
			: _data(data)
			, _next(nullptr)
			, _prev(nullptr)
		{}
	};

	template<class T, class Ref, class Ptr>
	struct list_iterator {
		typedef List_Node<T> Node;
		typedef list_iterator<T, Ref, Ptr> Self;
		Node* _node;

		list_iterator(Node* node)
			: _node(node) 
		{}

		template<class Ref2, class Ptr2>
		list_iterator(const list_iterator<T, Ref2, Ptr2>& other)
			: _node(other._node)
		{}

		Ref operator*() {
			return _node->_data;
		}

		Ptr operator->() {
			return &_node->_data;
		}

		Self& operator++() {
			_node = _node->_next;
			return *this;
		}

		Self operator++(int) {
			Self tmp(*this);
			_node = _node->_next;
			return tmp;
		}

		Self& operator--() {
			_node = _node->_prev;
			return *this;
		}

		Self operator--(int) {
			Self tmp(*this);
			_node = _node->_prev;
			return tmp;
		}

		bool operator!=(const Self& s) const {
			return _node != s._node;
		}

	};

	/*template<class T>
	struct list_const_iterator {
		typedef const List_Node<T> Node;
		typedef list_const_iterator Self;
		const Node* _node;

		list_const_iterator(const Node* node)
			: _node(node)
		{}

		list_const_iterator(const list_iterator<T>& it)
			: _node(it._node)
		{}

		const T& operator*() {
			return _node->_data;
		}

		const T* operator->() {
			return &_node->_data;
		}

		Self& operator++() {
			_node = _node->_next;
			return *this;
		}

		Self operator++(int) {
			Self tmp(*this);
			_node = _node->_next;
			return tmp;
		}

		Self& operator--() {
			_node = _node->_prev;
			return *this;
		}

		Self operator--(int) {
			Self tmp(*this);
			_node = _node->_prev;
			return tmp;
		}

		bool operator!=(const Self& s) const {
			return _node != s._node;
		}
	};*/

	template<class T>
	class list {
		typedef List_Node<T> Node;
	public:
		typedef list_iterator<T, T&, T*> iterator;
		typedef list_iterator<T, const T&, const T*> const_iterator;

		iterator begin() {
			return iterator(_head->_next);
		}

		iterator end() {
			return _head;
		}

		const_iterator begin() const {
			return const_iterator(_head->_next);
		}

		const_iterator end() const {
			return const_iterator(_head);
		}

		void empty_init() {
			_head = new Node(T());
			_head->_next = _head;
			_head->_prev = _head;
			_size = 0;
		}

		list() {
			empty_init();
		}

		list(initializer_list<T> il) {
			empty_init();
			for (auto& e : il) {
				push_back(e);
			}
		}

		list(const list<T>& other) {
			empty_init();
			for (auto& e : other) {
				push_back(e);
			}
		}

		~list() {
			clear();
			delete _head;
			_head = nullptr;
		}

		void swap(list<T>& other) {
			std::swap(_head, other._head);
			std::swap(_size, other._size);
		}

		list<T>& operator=(const list<T> other) {
			swap(other);
			return *this;
		}

		void clear() {
			auto it = begin();
			while (it != end()) {
				it = erase(it);
			}
		}
		
		//void push_back(const T& x) {
		//	Node* newnode = new Node(x);
		//	newnode->_next = _head;
		//	newnode->_prev = _head->_prev;
		//	_head->_prev->_next = newnode;
		//	_head->_prev = newnode;
		//	_size++;
		//}

		void push_back(const T& x) {
			insert(end(), x);
		}

		void push_front(const T& x) {
			insert(begin(), x);
		}

		void insert(iterator pos, const T& x) {
			Node* cur = pos._node;
			Node* newnode = new Node(x);
			newnode->_next = cur;
			newnode->_prev = cur->_prev;
			cur->_prev->_next = newnode;
			cur->_prev = newnode;
			_size++;
		}

		void pop_back() {
			erase(--end());
		}

		void pop_front() {
			erase(begin());
		}

		iterator erase(iterator pos) {
			Node* cur = pos._node;
			cur->_prev->_next = cur->_next;
			cur->_next->_prev = cur->_prev;
			Node* ret = cur->_next;
			delete cur;
			_size--;

			return iterator(ret);
		}

		size_t size() const {
			return _size;
		}

		bool empty() const {
			return _size == 0;
		}

	private:
		Node* _head;
		size_t _size;
	};

	void test1() {
		list<int> lt;
		lt.push_back(1);
		lt.push_back(2);
		lt.push_back(3);
		lt.push_back(4);
		//list<int> lt2(lt);
		//list<int> lt2 = lt;
		list<int> lt2 = { 1,2,3,4,5,6,7,8,9 };
		lt.push_back(5);
		lt2.pop_back();

		list<int>::iterator it = lt.begin();
		list<int>::const_iterator cit = lt2.begin();

		while (cit != lt2.end()) {
			//*cit *= 10;
			cout << *cit << " ";
			++cit;
		}
		cout << endl;

		while (it != lt.end()) {
			//*it *= 10;
			cout << *it << " ";
			++it;
		}
		cout << endl;

		lt.insert(lt.begin(), 0);
		lt.push_front(5);
		it = lt.begin();
		while (it != lt.end()) {
			cout << *it << " ";
			++it;
		}
		cout << endl;

		lt.erase(lt.begin());
		lt.erase(lt.begin());
		lt.pop_back();
		lt.pop_front();
		it = lt.begin();
		while (it != lt.end()) {
			cout << *it << " ";
			++it;
		}
		cout << endl;
	}
}