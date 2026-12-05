#pragma once
#include "Vertex.h"
using namespace std;
template <typename TTag, typename TItem> // TTag is used as a unique ID. Graph vertices can have duplicate values of TItem
class Graph;
template <typename TTag, typename TItem> // TTag is used as a unique ID. Graph vertices can have duplicate values of TItem
ostream& operator<<(ostream&, Graph<TTag, TItem> const&);
template <typename TTag, typename TItem>
class FurthestNode
{
public:
	FurthestNode();
	FurthestNode(shared_ptr<Vertex<TTag, TItem>> v, long d);
	shared_ptr<Vertex<TTag, TItem>> vertex;
	long distance;
};
template <typename TTag, typename TItem> // TTag is used as a unique ID. Graph vertices can have duplicate values of TItem
class Graph
{
private:
	long _totalCost;
	vector<vector<shared_ptr<Vertex<TTag, TItem>>>> _FloydWarshallPaths;
	map<TTag, shared_ptr<Vertex<TTag, TItem>>> _vertices;
	TItem GetSubGraphSum(TTag);
	void AddVertex(shared_ptr<Vertex<TTag, TItem>>);
	shared_ptr<Vertex<TTag, TItem>> AddVertex(TTag, TItem);
	long GetPathsCosts(shared_ptr<Vertex<TTag, TItem>>, shared_ptr<Vertex<TTag, TItem>>);

public:
	Graph();
	Graph(vector<TItem>&);
	virtual ~Graph();
	size_t Count() const;
	long TotalCost() const;
	void Reset();
	void AddVertices(vector<TItem>&);
	shared_ptr<Vertex<TTag, TItem>> AddVertex(TTag);
	void AddDirectedEdge(shared_ptr<Vertex<TTag, TItem>>, shared_ptr<Vertex<TTag, TItem>>, long);
	void AddDirectedEdge(TTag from, TTag to, long cost);
	void AddUndirectedEdge(shared_ptr<Vertex<TTag, TItem>>, shared_ptr<Vertex<TTag, TItem>>, long);
	void AddUndirectedEdge(TTag from, TTag to, long cost);
	bool HasVertex(TTag) const;
	shared_ptr<Vertex<TTag, TItem>> GetVertex(TTag);
	bool Remove(TTag);
	size_t PrimMinimumSpanningTree(shared_ptr<Vertex<TTag, TItem>>);
	void Dijkstra(TTag, map<shared_ptr<Vertex<TTag, TItem>>, long>&);
	long Dijkstra(TTag, TTag);
	void Dijkstra(TTag, vector<long>&);
	bool FloydWarshallDistances(vector<vector<long>>&); // false: the graph has a negative cycle
	void FloydWarshallPath(TTag, TTag, vector<TTag>&);
	vector<long>
		UnbeatenPaths(size_t, vector<vector<size_t>>&, size_t);
	void UnbeatenPathsDijkstra(TTag, vector<long>&);
	FurthestNode<TTag, TItem> Diameter(TTag);
	long Diameter();
	vector<long> BFSShortestPaths(size_t, vector<vector<TTag>>&, TTag);
	void GetBFSNodes(map<size_t, vector<shared_ptr<Vertex<TTag, TItem>>>>&, shared_ptr<Vertex<TTag, TItem>>&);
	long GetLowestPathCost(size_t, vector<TTag>&, vector<TTag>&, vector<long>&);
	TItem MinSubGraphsDifference(TTag);
	long EvenForest(TTag);
	long Prune(set<TTag> const&, set<TTag>&);
	long PruneMinCost(size_t, vector<TTag>&, vector<TTag>&, vector<long>&);
	// 2. Befriend the matching specialization of that template
	// <>: the specialization of operator<< template declared above, whose T is this Graph's T
	friend ostream& operator<< <>(ostream&, Graph<TTag, TItem> const&);
};