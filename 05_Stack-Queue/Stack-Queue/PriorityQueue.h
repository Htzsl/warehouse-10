#pragma once
#include <iostream>
#include <vector>
#include <list>
#include <deque>
using namespace std;

namespace Htzsl {
	template<class T, class Container = vector<T>, class Compare = less<T>>
	class PriorityQueue {
	public:
		void Adjustup(int child) {
			Compare com;
			int parent = (child - 1) / 2;//_con[child] > _con[parent]
			while (child > 0 && com(_con[parent], _con[child])) {
				swap(_con[child], _con[parent]);
				child = parent;
				parent = (child - 1) / 2;
			}
		}

		void Adjustdown(int parent) {
			Compare com;
			int child = 2 * parent + 1;
			while (child < _con.size()) {
				if (child + 1 < _con.size() && com(_con[child], _con[child + 1])) {
					child++;
				}
				if (com(_con[parent], _con[child])) {
					swap(_con[child], _con[parent]);
					parent = child;
					child = 2 * parent + 1;
				}
				else {
					break;
				}
			}
		}

		void push(const T& val) {
			_con.push_back(val);
			Adjustup(_con.size() - 1);
		}

		void pop() {
			swap(_con[0], _con[_con.size() - 1]);
			_con.pop_back();
			Adjustdown(0);
		}

		const T& top() const {
			return _con[0];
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
