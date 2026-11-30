#include "pch.h"
#include "Node.h"
#include <iostream>
#include <set>
template <typename T>
ostream& operator<<(ostream& os, Node<T> const& n)
{
	return os << n._item;
}
template class Node<char>;
template ostream& operator<<(ostream&, Node<char> const&);
template class Node<int>;
template ostream& operator<<(ostream&, Node<int> const&);
template class Node<long>;
template ostream& operator<<(ostream&, Node<long> const&);
template class Node<string>;
template ostream& operator<<(ostream&, Node<string> const&);
template class Node<size_t>;
template ostream& operator<<(ostream&, Node<size_t> const&);
template class Node<float>;
template ostream& operator<<(ostream&, Node<float> const&);
template class Node<double>;
template ostream& operator<<(ostream&, Node<double> const&);
#ifdef __SIZEOF_INT128__
template class Node<int128_t>;
template ostream& operator<<(ostream&, Node<int128_t> const&);
template class Node<uint128_t>;
template ostream& operator<<(ostream&, Node<uint128_t> const&);
#endif
template <typename T>
Node<T>::Node()
	: _item(T()), _left(nullptr), _right(nullptr), _next(nullptr), _previous({}), _parent({})
{
}
template <typename T>
Node<T>::Node(T item)
	: _item(move(item)), _left(nullptr), _right(nullptr), _next(nullptr), _previous({}), _parent({})
{
}
template <typename T>
Node<T>::Node(const Node& node) // Shallow Copy !!! It will have runtime error with create/delete of objects
	: enable_shared_from_this<Node<T>>(), _item(node._item), _left(node._left), _right(node._right), _next(node._next), _previous(node._previous), _parent(node._parent)
{
}
template <typename T>
Node<T>::Node(Node&& node) noexcept // Move constructor
{
	node.Swap(*this);
}

template <typename T>
Node<T>::Node(const shared_ptr<Node> node) // Shallow Copy !!! It will have runtime error with create/delete of objects
	: _item(node->_item), _left(node->_left), _right(node->_right), _next(node->_next), _previous(node->_previous), _parent(node->_parent)
{
}

template <typename T>
Node<T>::~Node()
{
	// _item = default(T);
	_item = T();
	_parent.reset();
	_previous.reset();
	ClearLinks();
}
template <typename T>
void Node<T>::Swap(Node<T>& other)
{
	swap(_item, other._item);
	swap(_parent, other._parent);
	swap(_previous, other._previous);
	swap(_next, other._next);
	swap(_left, other._left);
	swap(_right, other._right);
}
template <typename T>
T Node<T>::Item() const
{
	return _item;
}
template <typename T>
shared_ptr<Node<T>> Node<T>::Parent() const
{
	return _parent.lock();
}
template <typename T>
shared_ptr<Node<T>> Node<T>::Previous() const
{
	return _previous.lock();
}
template <typename T>
shared_ptr<Node<T>> Node<T>::Next() const
{
	return _next;
}
template <typename T>
shared_ptr<Node<T>> Node<T>::Left() const
{
	return _left;
}
template <typename T>
shared_ptr<Node<T>> Node<T>::Right() const
{
	return _right;
}
template <typename T>
Node<T>::IteratorType Node<T>::AdjacentsStart() const
{
	return _adjacents.cbegin();
}
template <typename T>
Node<T>::IteratorType Node<T>::AdjacentsEnd() const
{
	return _adjacents.cend();
}

template <typename T>
T Node<T>::MinSubTreesDifference(shared_ptr<Node<T>> n, T sum, T subtreeSum)
	requires arithmetic_type<T>
{
	ostringstream oss;
	T adjustedSum = subtreeSum - n->Item();
	if (sum + n->Item() == adjustedSum)
		return 0;
	else if (sum + n->Item() > adjustedSum)
		return abs((double)sum - (double)subtreeSum);
	else
		return n->MinSubTreesDifference(sum);
}
template <typename T>
T Node<T>::MinSubTreesDifference(T sum)
	requires arithmetic_type<T>
{
	/*
			10
		11		5
	Diff: 15 - 11 = 4
			10
		 5		6
	  20
	Diff: 21 - 20 = 1
	*/
	ostringstream oss;
	if (!_left && !_right)
		return abs((double)sum - (double)_item);
	else if (!_left)
		return _right->MinSubTreesDifference(sum + _item);
	else if (!_right)
		return _left->MinSubTreesDifference(sum + _item);
	T leftSum = _left ? _left->Sum() : 0;
	T rightSum = _right ? _right->Sum() : 0;
	sum += _item;
	if (leftSum == rightSum)
		return 0;
	else if (leftSum < rightSum)
		return MinSubTreesDifference(_right, sum + leftSum, rightSum);
	else
		return MinSubTreesDifference(_left, sum + rightSum, leftSum);
}
template <typename T>
T Node<T>::Sum() const
{
	T sum = _item;
	if (_left)
		sum += _left->Sum();
	if (_right)
		sum += _right->Sum();
	return sum;
}
template <typename T>
void Node<T>::SetParent(shared_ptr<Node<T>> node)
{
	_parent = node;
}
template <typename T>
void Node<T>::SetPrevious(shared_ptr<Node<T>> node)
{
	_previous = node;
}
/*
 * Drops every owning (shared_ptr) link held by this node.
 * ~Node() calls this too, but a destructor only runs once the reference count reaches zero, which never happens
 * for a node that is part of a shared_ptr cycle (A->B->A, or A->A). Whoever owns a possibly-cyclic set of nodes must
 * call this on each of them to break the cycles; after that the normal destructors free everything.
 */
template <typename T>
void Node<T>::ClearLinks()
{
	_next.reset();
	_left.reset();
	_right.reset();
	_adjacents.clear();
}
template <typename T>
void Node<T>::SetNext(shared_ptr<Node<T>> node)
{
	_next = move(node);
	// if (node)
	//	node->SetPrevious(this->shared_from_this()); Let application code decide on this.
	/*
	 * Do not also record node in _adjacents here. SetNext() is called over and over while a list is relinked (Sort(),
	 * RotateRight(), Reverse(), ...), and the old successors would pile up in _adjacents as stale owning references back
	 * to earlier nodes, forming shared_ptr cycles that leak the whole list. Graph edges use AddAdjacent() instead.
	 */
}
template <typename T>
void Node<T>::AddAdjacent(shared_ptr<Node<T>> node)
{
	if (node)
		_adjacents.insert(node);
}

template <typename T>
void Node<T>::SetLeft(shared_ptr<Node<T>> node)
{
	_left = move(node);
}

template <typename T>
void Node<T>::SetRight(shared_ptr<Node<T>> node)
{
	_right = move(node);
}

template <typename T>
void Node<T>::SetItem(T item)
{
	_item = move(item);
}
template <typename T>
Node<T>& Node<T>::operator=(T item)
{
	_item = move(item);
	return *this;
}
#if 0
template <typename T>
Node<T>& Node<T>::operator=(const Node<T>& rhs) // Copy assignment operator
{
	_previous = rhs.Previous();
	_item = rhs.Item();
	_next = rhs.Next();
	_left = rhs.Left();
	_right = rhs.Right();
	return *this;
}
template <typename T>
Node<T>& Node<T>::operator=(Node<T>&& rhs) noexcept// Move assignment operator
{

	// 1. Self-assignment check
	if (this != &rhs) {
		Node<T> tmp(move(rhs));
		tmp.Swap(*this);
	}
	return *this;
}
#endif
/*
https://stackoverflow.com/questions/64378721/what-is-the-difference-between-the-copy-constructor-and-move-constructor-in-c
The above 2 operators can be implemented as 1 operator, like below.
This allows the caller to decide whether to construct the rhs parameter
using its copy constructor or move constructor...
*/
template <typename T>
Node<T>& Node<T>::operator=(Node<T> rhs)
{
	rhs.Swap(*this);
	return *this;
}
template <typename T>
bool Node<T>::operator==(const Node<T>& rhs) const // const member, const param. it works for const and non-const objects alike
{
	return _item == rhs.Item();
}
template <typename T>
compare_three_way_result_t<T> Node<T>::operator<=>(const Node<T>& rhs) const
{
	return _item <=> rhs.Item();
}
template <typename T>
bool Node<T>::isLeaf() const
{
	return !Next() && !Left() && !Right();
}