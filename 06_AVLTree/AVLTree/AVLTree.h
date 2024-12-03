#pragma once
#define CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <assert.h>
#include <vector>
using namespace std;


int i = 0; int num = 1; int h = 555;

template<class K, class V>
struct AVLTreeNode {
	pair<K, V> _kv;
	AVLTreeNode<K, V>* _left;
	AVLTreeNode<K, V>* _right;
	AVLTreeNode<K, V>* _parent;

	int _bf; // balance factor

	AVLTreeNode(const pair<K, V>& kv)
		: _kv(kv)
		, _left(nullptr)
		, _right(nullptr)
		, _parent(nullptr)
		, _bf(0)
	{}
};

template<class K, class V>
class AVLTree {
	typedef AVLTreeNode<K, V> Node;
public:
	bool Insert(const pair<K, V>& kv)
	{
		if (_root == nullptr)
		{
			_root = new Node(kv);
			return true;
		}

		Node* parent = nullptr;
		Node* cur = _root;
		while (cur)
		{
			if (cur->_kv.first < kv.first)
			{
				parent = cur;
				cur = cur->_right;
			} 
			else if (cur->_kv.first > kv.first)
		    {
				parent = cur;
				cur = cur->_left;
			} 
			else
			{
				return false;
			}
		}
		cur = new Node(kv);
		if (parent->_kv.first < kv.first)
		{
			parent->_right = cur;
		} 
		else
		{
			parent->_left = cur;
		} 
		cur->_parent = parent;
		// 更新平衡因⼦
		while (parent)
		{
			// 更新平衡因⼦
			if (cur == parent->_left)
				parent->_bf--;
			else
				parent->_bf++;
			if (parent->_bf == 0)
			{
				// 更新结束
				break;
			} 
			else if (parent->_bf == 1 || parent->_bf == -1)
			{
				// 继续往上更新
				cur = parent;
				parent = parent->_parent;
			} 
			else if (parent->_bf == 2 || parent->_bf == -2)
			{
				// 不平衡了，旋转处理
				if(parent->_bf == -2 && cur->_bf == -1)
					RotateR(parent);
				else if(parent->_bf == 2 && cur->_bf == 1)
					RotateL(parent);
				else if(parent->_bf == -2 && cur->_bf == 1)
					RotateLR(parent);
				else if(parent->_bf == 2 && cur->_bf == -1)
					RotateRL(parent);
				else
					assert(false);

				break;
			} 
			else
			{
				assert(false);
			}
		} 
		return true;
	}

	void RotateR(Node* parent) {
		Node* subL = parent->_left;
		Node* subLR = subL->_right;
		parent->_left = subLR;
		if (subLR)
			subLR->_parent = parent;

		Node* Pparent = parent->_parent;

		subL->_right = parent;
		parent->_parent = subL;

		if (parent == _root) {
			_root = subL;
			subL->_parent = nullptr;
		}
		else {
			if (Pparent->_left == parent)
				Pparent->_left = subL;
			else
				Pparent->_right = subL;
			subL->_parent = Pparent;
		}

		parent->_bf = 0;
		subL->_bf = 0;
	}

	void RotateL(Node* parent) {
		Node* subR = parent->_right;
		Node* subRL = subR->_left;
		parent->_right = subRL;
		if (subRL)
			subRL->_parent = parent;

		Node* Pparent = parent->_parent;

		subR->_left = parent;
		parent->_parent = subR;

		if (parent == _root) {
			_root = subR;
			subR->_parent = nullptr;
		}
		else {
			if (Pparent->_left == parent)
				Pparent->_left = subR;
			else
				Pparent->_right = subR;
			subR->_parent = Pparent;
		}

		parent->_bf = 0;
		subR->_bf = 0;
	}

	void RotateLR(Node* parent) {
		Node* subL = parent->_left;
		Node* subLR = subL->_right;
		int bf = subLR->_bf;

		RotateL(parent->_left);
		RotateR(parent);

		if (bf == -1) {
			parent->_bf = 1;
			subL->_bf = 0;
			subLR->_bf = 0;
		}
		else if (bf == 1) {
			parent->_bf = 0;
			subL->_bf = -1;
			subLR->_bf = 0;
		}
		else if (bf == 0) {
			parent->_bf = 0;
			subL->_bf = 0;
			subLR->_bf = 0;
		}
		else {
			assert(false);
		}
	}

	void RotateRL(Node* parent) {
		Node* subR = parent->_right;
		Node* subRL = subR->_left;
		int bf = subRL->_bf;

		RotateR(parent->_right);
		RotateL(parent);

		if (bf == -1) {
			parent->_bf = 0;
			subR->_bf = 1;
			subRL->_bf = 0;
		}
		else if (bf == 1) {
			parent->_bf = -1;
			subR->_bf = 0;
			subRL->_bf = 0;
		}
		else if (bf == 0) {
			parent->_bf = 0;
			subR->_bf = 0;
			subRL->_bf = 0;
		}
		else {
			assert(false);
		}
	}

	void InOrder() {
		_InOrder(_root);
		cout << endl;
	}

	int Height() {
		return _Height(_root);
	}

	bool IsBalanceTree() {
		return _IsBalanceTree(_root);
	}

	int Size() {
		return _Size(_root);
	}

	Node* Find(const K& key) {
		Node* cur = _root;
		while (cur) {
			if (cur->_kv.first == key) {
				return cur;
			}
			else if (cur->_kv.first < key) {
				cur = cur->_right;
			}
			else {
				cur = cur->_left;
			}
		}
		return nullptr;
	}

private:
	void _InOrder(Node* node) {
		if (node == nullptr)
			return;
		_InOrder(node->_left);
		cout << node->_kv.first << " " << node->_kv.second << " " << node->_bf << endl;
		_InOrder(node->_right);
	}

	int _Height(Node* root)
	{
		if (root == nullptr)
			return 0;
		int leftHeight = _Height(root->_left);
		int rightHeight = _Height(root->_right);

		return leftHeight > rightHeight ? leftHeight + 1 : rightHeight + 1;
	}

	bool _IsBalanceTree(Node* root) {
		if (root == nullptr) {
			return true;
		}
		int leftHeight = _Height(root->_left);
		int rightHeight = _Height(root->_right);
		int diff = rightHeight - leftHeight;

		if (abs(diff) >= 2) {
			cout << root->_kv.first << "高度差异常" << endl;
			return false;
		}

		if (root->_bf != diff) {
			cout << root->_kv.first << "平衡因子异常" << endl;
			return false;
		}

		return _IsBalanceTree(root->_left) && _IsBalanceTree(root->_right);
	}

	int _Size(Node* root) {
		if (root == nullptr) {
			return 0;
		}

		return _Size(root->_left) + 1 + _Size(root->_right);
	}

	Node* _root = nullptr;
};