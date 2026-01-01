#pragma once
#include <vector>
#include <map>
#include <utility>

typedef unsigned int uint;

// an edge is a destination and a weight
typedef std::pair<uint, int> Edge;

class Graph {
  std::map<uint, std::vector<Edge>> children;
  std::map<uint, int> data;
  bool isEmpty = true;
  uint nextID = 1;

  void random_tree_recursive(uint head, uint height, uint maxBranchingFactor);
public:
  bool empty();

  void set_edge(uint from, uint to, int weight = 0);

  void set_data(uint id, int value);

  std::vector<Edge>& get_children(uint id);

  void random_tree(uint height, uint maxBranchingFactor = 2);

  void visualize();
};

