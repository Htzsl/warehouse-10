#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
using namespace std;
#include <assert.h>

namespace bit
{
	class string
	{
	public:
		typedef char* iterator;
	public:
		string(const char* str = "")
		{
			_str = new char[strlen(str) + 1];
			_size = strlen(str);
			_capacity = _size;
			strcpy(_str, str);
		}

		string(const string& s)
			: _str(nullptr)
			, _size(0)
			, _capacity(0)
		{
			string tmp(s._str);
			this->swap(tmp);
		}

		string& operator=(string s)
		{
			this->swap(s);
			return *this;
		}

		~string()
		{
			if (_str) {
				delete[] _str;
				_str = nullptr;
			}
		}

		/////////////////////////////////////////////////////////////////
		// iterator
		iterator begin()const
		{
			return _str;
		}

		const iterator end()const
		{
			return _str + _size;
		}

		/////////////////////////////////////////////////////////////////
		// modify
		void push_back(char c)
		{
			if (_size == _capacity) {
				size_t tmp = _capacity == 0 ? 4 : _capacity * 2;
				reserve(tmp);
			}
			_str[_size++] = c;
			_str[_size] = '\0';
		}

		string& operator+=(char c)
		{
			push_back(c);
			return *this;
		}

		// 作业实现
		void append(const char* str) {
			size_t len = strlen(str);
			if (_size + len > _capacity) {
				size_t tmp = _size + len > _capacity * 2 ? _size + len : _capacity * 2;	
				reserve(tmp);
			}
			strcpy(_str + _size, str);
			_size += len;
			_str[_size] = '\0';
		}
		string& operator+=(const char* str) {
			append(str);
			return *this;
		}

		void clear()
		{
			_size = 0;
			_str[_size] = '\0';
		}

		void swap(string& s)
		{
			std::swap(_str, s._str);
			std::swap(_size, s._size);
			std::swap(_capacity, s._capacity);
		}

		const char* c_str()const
		{
			return _str;
		}

		/////////////////////////////////////////////////////////////////
		// capacity
		size_t size()const
		{
			return _size;
		}
		size_t capacity()const
		{
			return _capacity;
		}

		bool empty()const
		{
			return 0 == _size;
		}

		void resize(size_t newSize, char c = '\0')
		{
			if (newSize > _size)
			{
				// 如果newSize大于底层空间大小，则需要重新开辟空间
				if (newSize > _capacity)
				{
					reserve(newSize);
				}

				memset(_str + _size, c, newSize - _size);
			}

			_size = newSize;
			_str[newSize] = '\0';
		}

		void reserve(size_t newCapacity)
		{
			// 如果新容量大于旧容量，则开辟空间
			if (newCapacity > _capacity)
			{
				char* str = new char[newCapacity + 1];
				strcpy(str, _str);

				// 释放原来旧空间,然后使用新空间
				delete[] _str;
				_str = str;
				_capacity = newCapacity;
			}
		}

		////////////////////////////////////////////////////////////////////
		// access
		char& operator[](size_t index)
		{
			assert(index < _size);
			return _str[index];
		}

		const char& operator[](size_t index)const
		{
			assert(index < _size);
			return _str[index];
		}

		////////////////////////////////////////////////////////////////////
		// 作业
		bool operator<(const string& s) {
			return strcmp(_str, s._str) < 0;
		}
		bool operator<=(const string& s) {
			return strcmp(_str, s._str) <= 0;
		}
		bool operator>(const string& s) {
			return !operator<=(s);
		}
		bool operator>=(const string& s) {
			return !operator<(s);
		}
		bool operator==(const string& s) {
			return strcmp(_str, s._str) == 0;
		}
		bool operator!=(const string& s) {
			return !operator==(s);
		}

		// 返回c在string中第一次出现的位置
		size_t find(char c, size_t pos = 0) const {
			for (size_t i = pos; i < _size; ++i)
			{
				if (_str[i] == c)
				{
					return i;
				}
			}
			return std::string::npos;
		}
		// 返回子串s在string中第一次出现的位置
		size_t find(const char* s, size_t pos = 0) const {
			size_t len = strlen(s);
			if (len > _size) {
				return std::string::npos;
			}
			for (size_t i = pos; i < _size - len + 1; ++i)
			{
				if (0 == memcmp(_str + i, s, len))
				{
					return i;
				}
			}
			return std::string::npos;
		}

		// 在pos位置上插入字符c/字符串str，并返回该字符的位置
		string& insert(size_t pos, char c) {
			if (_size + 1 > _capacity)
			{
				size_t tmp = _size + 1 > _capacity * 2 ? _size + 1 : _capacity * 2;
				reserve(tmp);
			}
			for (size_t i = _size; i > pos; --i)
			{
				_str[i] = _str[i - 1];
			}
			_str[pos] = c;
			_size++;
			_str[_size] = '\0';
			return *this;
		}
		string& insert(size_t pos, const char* str) {
			size_t len = strlen(str);
			if (_size + len > _capacity)
			{
				size_t tmp = _size + len > _capacity * 2 ? _size + len : _capacity * 2;
				reserve(tmp);
			}
			for (size_t i = _size; i > pos; --i)
			{
				_str[i + len] = _str[i - 1];
			}
			memcpy(_str + pos, str, len);
			_size += len;
			_str[_size] = '\0';
			return *this;
		}

		// 删除pos位置上的元素，并返回该元素的下一个位置
		string& erase(size_t pos, size_t len) {
			if (pos + len > _size)
			{
				len = _size - pos;
			}
			for (size_t i = pos; i < _size - len; ++i)
			{
				_str[i] = _str[i + len];
			}
			_size -= len;
			_str[_size] = '\0';
			return *this;
		}

	private:
		friend ostream& operator<<(ostream& _cout, const bit::string& s);
		friend istream& operator>>(istream& _cin, bit::string& s);
	private:
		char* _str;
		size_t _capacity;
		size_t _size;
	};

	ostream& operator<<(ostream& _cout, const bit::string& s)
	{
		string::iterator it = s.begin();
		while (it != s.end())
		{
			_cout << *it;
			++it;
		}
		return _cout;
	}

	istream& operator>>(istream& _cin, bit::string& s)
	{
		string str;
		char c;
		while (_cin.get(c))
		{
			str.push_back(c);
		}
		s = str;
		return _cin;
	}
}

///////对自定义的string类进行测试
void TestBitstring()
{
	bit::string s1("hello");
	s1.push_back(' ');
	s1.push_back('b');
	s1.push_back('i');
	s1 += 't';
	cout << s1 << endl;
	cout << s1.size() << endl;
	cout << s1.capacity() << endl;

	// 利用迭代器打印string中的元素
	bit::string::iterator it = s1.begin();
	while (it != s1.end())
	{
		cout << *it;
		++it;
	}
	cout << endl;

	// 这里可以看到一个类只要支持的基本的iterator，就支持范围for
	for (auto ch : s1)
		cout << ch;
	cout << endl;
	s1.append("world");
	cout << s1 << endl;
	s1.insert(0, "hello ");
	cout << s1 << endl;
	s1.erase(0, 6);
	cout << s1 << endl;
	s1.resize(5);
	cout << s1 << endl;
	s1.reserve(10);
	cout << s1.capacity() << endl;
	s1.resize(10);
	cout << s1.capacity() << endl;
	s1.clear();
	cout << s1 << endl;
	cout << s1.empty() << endl;
	cout << s1.find('l') << endl;
	cout << s1.find("llo") << endl;
	cout << s1.find("world") << endl;
	cout << s1.find("worl") << endl;
}