#include "Stack.h"
#include "Queue.h"
#include "PriorityQueue.h"
#include <algorithm>
//using namespace Htzsl;

int main() {
	Htzsl::stack<int> st;

	st.push(1);
	st.push(2);
	st.push(3);
	st.push(4);
	st.push(5);

	while (!st.empty()) {
		std::cout << st.top() << " ";
		st.pop();
	}
	std::cout << std::endl;

	Htzsl::queue<int> q;

	q.push(1);
	q.push(2);
	q.push(3);
	q.push(4);
	q.push(5);

	while (!q.empty()) {
		std::cout << q.front() << " ";
		q.pop();
	}
	std::cout << std::endl;

	Htzsl::PriorityQueue<int> pq;

	pq.push(9);
	pq.push(1);
	pq.push(4);
	pq.push(5);
	pq.push(7);

	while (!pq.empty()) {
		std::cout << pq.top() << " ";
		pq.pop();
	}
	std::cout << std::endl;

	return 0;
}

template<class T>
class Less {
public:
	bool operator()(const T& a, const T& b) {
		return a < b;
	}
};

template<class T>
class Greater {
public:
	bool operator()(const T& a, const T& b) {
		return a > b;
	}
};

template<class Compare>
void BubbleSort(int* a, int n, Compare com) {
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - i - 1; j++) {
			if (com(a[j + 1], a[j])) {
				swap(a[j], a[j + 1]);
			}
		}
	}
}

//int main() {
//	Less<int> Lessfunc;
//	cout << Lessfunc(3, 5) << endl;
//	Greater<int> Greaterfunc;
//	cout << Greaterfunc(3, 5) << endl;
//
//	int a[] = { 5, 3, 8, 6, 2, 7, 1, 4 };
//	int n = sizeof(a) / sizeof(a[0]);
//	BubbleSort(a, n, Greater<int>());
//	for (int i = 0; i < n; i++) {
//		cout << a[i] << " ";
//	}
//	cout << endl;
//
//	return 0;
//}