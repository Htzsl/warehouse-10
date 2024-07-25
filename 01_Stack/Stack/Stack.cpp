#include <iostream>
using namespace std;

template <class T>
class Stack {
public:
	Stack(size_t size = 4)
		:_array(new T[size])
		,_size(0)
		,_capacity(size)
	{}

	~Stack() {
		delete[] _array;
		_array = nullptr;
		_size = _capacity = 0;
	}

	void Push(const T& value) {

		if (_size == _capacity) {
			T* tmp = new T[_capacity * 2];
			memcpy(tmp, _array, _capacity * sizeof(T));
			delete[] _array;
			_array = tmp;
			_capacity *= 2;
		}
		_array[_size++] = value;
	}

	void Pop() {
		if (_size == 0) {
			cout << "Stack is empty!" << endl;
			return;
		}
		--_size;
	}

	T& Top() {
		if (_size == 0) {
			cout << "Stack is empty!" << endl;
			return _array[0];
		}
		return _array[_size - 1];
	}

	bool Empty() const {
		return _size == 0;
	}

	size_t Size() const {
		return _size;
	}

	size_t Capacity() const {
		return _capacity;
	}

	void Print() const {
		for (size_t i = 0; i < _size; ++i) {
			cout << _array[i] << " ";
		}
		cout << endl;
	}

private:
	T* _array;
	size_t _size;
	size_t _capacity;
};

int main() {
	Stack<int> s1;
	s1.Push(1);
	s1.Push(2);
	s1.Push(3);
	s1.Push(4);
	cout << s1.Capacity() << endl;
	cout << s1.Size() << endl;
	s1.Print();
	s1.Pop();
	s1.Pop();
	s1.Print();
	cout << s1.Top() << endl;
	cout << s1.Empty() << endl;
	cout << s1.Capacity() << endl;
	cout << s1.Size() << endl;

	cout << endl;

	Stack<double> s2;
	s2.Push(1.213);
	s2.Push(2.56);
	s2.Push(3.14);
	s2.Push(4.99);
	cout << s2.Capacity() << endl;
	cout << s2.Size() << endl;
	s2.Print();
	s2.Pop();
	s2.Pop();
	s2.Print();
	cout << s2.Top() << endl;
	cout << s2.Empty() << endl;
	cout << s2.Capacity() << endl;
	cout << s2.Size() << endl;

	return 0;
}