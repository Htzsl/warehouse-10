#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <deque>
using namespace std;

//Queue队尾进队头出
namespace Htzsl {
	template<class T, class Container = deque<T>>
	class queue {
	public:
		void push(const T& val) {
			_con.push_back(val);
		}

		void pop() {
			_con.pop_front();
		}

		const T& front() const {
			return _con.front();
		}

		const T& back() const {
			return _con.back();
		}

		size_t size() const {
			return _con.size();
		}

		bool empty() const {
			return _con.empty();
		}
	private:
		Container _con;
	};
}

