#include "pch.h"
#include "Vertex.h"
template class Vertex<int, int>;
template ostream& operator<<(ostream&, Vertex<int, int> const&);
template class Vertex<long, long>;
template ostream& operator<<(ostream&, Vertex<long, long> const&);
template class Vertex<size_t, long>;
template ostream& operator<<(ostream&, Vertex<size_t, long> const&);
template class Vertex<uint32_t, uint32_t>;
template ostream& operator<<(ostream&, Vertex<uint32_t, uint32_t> const&);
template class Vertex<uint64_t, uint64_t>;
template ostream& operator<<(ostream&, Vertex<uint64_t, uint64_t> const&);
template class Vertex<uint32_t, int32_t>;
template ostream& operator<<(ostream&, Vertex<uint32_t, int32_t> const&);
template class Vertex<uint32_t, long>;
template ostream& operator<<(ostream&, Vertex<uint32_t, long> const&);
#ifdef __SIZEOF_INT128__
template class Vertex<uint128_t, uint128_t>;
template ostream& operator<<(ostream&, Vertex<uint128_t, uint128_t> const&);
template class Vertex<uint128_t, int128_t>;
template ostream& operator<<(ostream&, Vertex<uint128_t, int128_t> const&);
template class Vertex<size_t, int128_t>;
template ostream& operator<<(ostream&, Vertex<size_t, int128_t> const&);
template class Vertex<size_t, uint128_t>;
template ostream& operator<<(ostream&, Vertex<size_t, uint128_t> const&);
template class Vertex<uint32_t, uint128_t>;
template ostream& operator<<(ostream&, Vertex<uint32_t, uint128_t> const&);
template class Vertex<uint32_t, int128_t>;
template ostream& operator<<(ostream&, Vertex<uint32_t, int128_t> const&);
#endif
#ifdef _MSC_VER
// The following are duplicates of int64_t on GNUC / GNUG
template class Vertex<size_t, size_t>;
#endif
template <typename TTag, typename TItem>
ostream& operator<<(ostream& os, Vertex<TTag, TItem> const& v)
{
	return os << "(" << v._tag << ", " << v._item << ")";
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::Vertex()
	: _tag(TTag()), _item(TItem()), _sum(TItem()), _cost(numeric_limits<long>::max())
{
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::Vertex(TTag tag)
	: enable_shared_from_this<Vertex<TTag, TItem>>(), _tag(move(tag)), _item(TItem()), _sum(TItem()), _cost(numeric_limits<long>::max())
{
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::Vertex(TTag tag, TItem item)
	: enable_shared_from_this<Vertex<TTag, TItem>>(), _tag(move(tag)), _item(move(item)), _sum(TItem()), _cost(numeric_limits<long>::max())
{
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::Vertex(TTag tag, TItem item, map<shared_ptr<Vertex<TTag, TItem>>, long> neighbours)
	: enable_shared_from_this<Vertex<TTag, TItem>>(), _tag(move(tag)), _item(move(item)), _sum(TItem()), _cost(numeric_limits<long>::max()), _neighbours(move(neighbours))
{
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::Vertex(const Vertex<TTag, TItem>& vertex)
	: enable_shared_from_this<Vertex<TTag, TItem>>(), _tag(vertex._tag), _item(vertex._item), _sum(vertex._sum), _cost(vertex._cost), _neighbours(vertex._neighbours)
{
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::Vertex(Vertex<TTag, TItem>&& vertex) noexcept // Move constructor
	: enable_shared_from_this<Vertex<TTag, TItem>>(), _tag(vertex._tag), _item(vertex._item), _sum(vertex._sum), _cost(vertex._cost), _neighbours(vertex._neighbours)
{
	vertex.Swap(*this);
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::Vertex(const shared_ptr<Vertex<TTag, TItem>> vertex)
	: enable_shared_from_this<Vertex<TTag, TItem>>(), _tag(vertex->_tag), _item(vertex->_item), _sum(vertex->_sum), _cost(vertex->_cost), _neighbours(vertex->_neighbours)
{
}
template <typename TTag, typename TItem>
Vertex<TTag, TItem>::~Vertex()
{
	_neighbours.clear();
}
template <typename TTag, typename TItem>
void Vertex<TTag, TItem>::Swap(Vertex<TTag, TItem>& other)
{
	swap(_item, other._item);
	swap(_tag, other._tag);
	swap(_sum, other._sum);
	swap(_cost, other._cost);
	swap(_neighbours, other._neighbours);
}

template <typename TTag, typename TItem>
TTag Vertex<TTag, TItem>::GetTag() const
{
	return _tag;
}
template <typename TTag, typename TItem>
TItem Vertex<TTag, TItem>::GetItem() const
{
	return _item;
}
template <typename TTag, typename TItem>
void Vertex<TTag, TItem>::AddNeighbour(shared_ptr<Vertex<TTag, TItem>> to, long cost)
{
	if (!_neighbours.count(to))
		_neighbours.emplace(to, cost);
	else if (_neighbours[to] > cost)
		_neighbours[to] = cost;
}
template <typename TTag, typename TItem>
void Vertex<TTag, TItem>::ClearNeighbours()
{
	_neighbours.clear();
}
template <typename TTag, typename TItem>
void Vertex<TTag, TItem>::RemoveNeighbour(shared_ptr<Vertex<TTag, TItem>> to)
{
	if (to && _neighbours.count(to))
	{
		// to->RemoveNeighbour(this->shared_from_this()); This will result in circular call tree
		_neighbours.erase(to);
	}
}
template <typename TTag, typename TItem>
vector<shared_ptr<Vertex<TTag, TItem>>> Vertex<TTag, TItem>::GetNeighbours() const
{
	auto keys = views::keys(_neighbours);
	return vector<shared_ptr<Vertex<TTag, TItem>>>(keys.begin(), keys.end());
}
template <typename TTag, typename TItem>
map<shared_ptr<Vertex<TTag, TItem>>, long> Vertex<TTag, TItem>::GetNeighboursWithCost() const
{
	return _neighbours;
}
template <typename TTag, typename TItem>
bool Vertex<TTag, TItem>::HasNeighbours() const
{
	return !_neighbours.empty();
}
template <typename TTag, typename TItem>
bool Vertex<TTag, TItem>::HasNeighbour(TTag tag) const
{
	for (typename map<shared_ptr<Vertex<TTag, TItem>>, long>::const_iterator it = _neighbours.begin(); it != _neighbours.end(); it++)
		if (it->first->GetTag() == tag)
			return true;
	return false;
}
template <typename TTag, typename TItem>
bool Vertex<TTag, TItem>::HasNeighbour(TTag tag, TItem item) const
{
	for (typename map<shared_ptr<Vertex<TTag, TItem>>, long>::const_iterator it = _neighbours.begin(); it != _neighbours.end(); it++)
		if (it->first->GetTag() == tag && it->first->GetItem() == item)
			return true;
	return false;
}
template <typename TTag, typename TItem>
bool Vertex<TTag, TItem>::HasNeighbour(shared_ptr<Vertex<TTag, TItem>> v) const
{
	return _neighbours.count(v);
}
template <typename TTag, typename TItem>
size_t Vertex<TTag, TItem>::NeighbourCount() const
{
	return _neighbours.size();
}
template <typename TTag, typename TItem>
size_t Vertex<TTag, TItem>::EvenForestDescendentsCount(TTag parent, set<string>& cuts) const
{
	ostringstream oss;
	size_t count = 1; // Include itself
	for (typename map<shared_ptr<Vertex<TTag, TItem>>, long>::const_iterator it = _neighbours.begin(); it != _neighbours.end(); it++)
		if (it->first->GetTag() != parent)
		{
			size_t descendents = it->first->EvenForestDescendentsCount(GetTag(), cuts);
			if (!(descendents % 2))
			{
				oss.str("");
				oss << GetTag() << "-" << it->first->GetTag();
				cuts.emplace(oss.str());
			}
			else
				count += descendents;
		}
	return count;
}
template <typename TTag, typename TItem>
long Vertex<TTag, TItem>::GetCost(shared_ptr<Vertex<TTag, TItem>> v)
{
	if (v->GetTag() == GetTag() && v->GetItem() == GetItem())
		return 0;
	/*
	map::operator[] has no const overload. If the key isn’t present, it inserts a default-constructed value, so it always potentially modifies the map.
	*/
	return _neighbours.count(v) ? _neighbours[v] : -1;
}
template <typename TTag, typename TItem>
long Vertex<TTag, TItem>::GetMinPruneCost() const
{
	/*
	Value inside bracket denotes cost.

			0
	  1(1)
  2(2)      3(3)
	   4(4,5)		<- Node(4) is connected to both Node(2) and Node(3)
	*/
	long cost = _neighbours.empty() ? numeric_limits<long>::max() : 0;
	for (typename map<shared_ptr<Vertex<TTag, TItem>>, long>::const_iterator it = _neighbours.begin(); it != _neighbours.end(); it++)
		cost += min(it->first->GetMinPruneCost(), it->second);
	return cost;
}
template <typename TTag, typename TItem>
TItem Vertex<TTag, TItem>::GetSubGraphSum(TTag parent)
{
	if (_sum == TItem())
	{
		_sum = _item;
		if (_neighbours.empty())
			return _sum;
		for (typename map<shared_ptr<Vertex<TTag, TItem>>, long>::const_iterator it = _neighbours.begin(); it != _neighbours.end(); it++)
			if (it->first->GetTag() != parent) // Undirected graph
				_sum += it->first->GetSubGraphSum(GetTag());
	}
	return _sum;
}
/* https://www.hackerrank.com/challenges/cut-the-tree/problem
			10
		11		5
	Diff: 15 - 11 = 4

			10
		 5		6
	  20
	Diff: 21 - 20 = 1

			10
		 5
	  20
	Diff: 20 - 15 = 5

		100(0)
			200(1)
		100(2)    100(4)
				500(3) 600(5)
* 100%
*/
template <typename TTag, typename TItem>
TItem Vertex<TTag, TItem>::MinSubGraphsDifference(TTag parent, TItem sum) const
{
	TItem minDiff = numeric_limits<TItem>::max();
	if (_neighbours.empty())
		return sum; // Sum of subgraph of parent vertex.
	for (typename map<shared_ptr<Vertex<TTag, TItem>>, long>::const_iterator it = _neighbours.begin(); it != _neighbours.end(); it++)
		if (it->first->GetTag() != parent) // Undirected graph
		{
			TItem sum1 = it->first->GetSubGraphSum(GetTag()); // Sum excluding this vertex
			TItem sum2 = sum - sum1;						  // Sum of the complement subgraph
			TItem diff1 = it->first->MinSubGraphsDifference(GetTag(), sum);
			TItem diff2 = abs((long)sum1 - (long)sum2);
			minDiff = min(minDiff, min(diff1, diff2));
		}
	return minDiff;
}
template <typename TTag, typename TItem>
long Vertex<TTag, TItem>::GetTotalCost() const
{
	return _cost;
}

template <typename TTag, typename TItem>
void Vertex<TTag, TItem>::SetTotalCost(long cost)
{
	_cost = cost;
}

template <typename TTag, typename TItem>
void Vertex<TTag, TItem>::ResetTotalCost()
{
	_cost = numeric_limits<long>::max();
}
#if 0
template <typename T>
Vertex<TTag, TItem>& Vertex<TTag, TItem>::operator=(const Vertex<TTag, TItem>& rhs) // Copy assignment operator
{
	_item = rhs.item;
	_tag = rhs._tag;
	return *this;
}
template <typename T>
Vertex<TTag, TItem>& Vertex<TTag, TItem>::operator=(Vertex<TTag, TItem>&& rhs) noexcept// Move assignment operator
{
	// 1. Self-assignment check
	if (this != &rhs) {
		Vertex<TTag, TItem> tmp(move(rhs));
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
template <typename TTag, typename TItem>
Vertex<TTag, TItem>& Vertex<TTag, TItem>::operator=(Vertex<TTag, TItem> rhs)
{
	rhs.Swap(*this);
	return *this;
}
template <typename TTag, typename TItem>
bool Vertex<TTag, TItem>::operator==(const Vertex<TTag, TItem>& rhs) const // const member, const param. it works for const and non-const objects alike
{
	return _item == rhs._item && _tag == rhs._tag;
}
template <typename TTag, typename TItem>
common_comparison_category_t<compare_three_way_result_t<TItem>, weak_ordering> Vertex<TTag, TItem>::operator<=>(const Vertex<TTag, TItem>& rhs) const
{
	return _item <=> rhs._item;
}