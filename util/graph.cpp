#include <vector>
#include <cstdlib>
#include <cassert>
#include <chrono>

#include "graph.h"

bool Graph::empty() {
  return isEmpty;
}

void Graph::set_edge(uint from, uint to, int weight) {
  isEmpty = false;
  children[from].push_back({to, weight});
}

void Graph::set_data(uint id, int value) {
  isEmpty = false;
  data[id] = value;
}

std::vector<Edge>& Graph::get_children(uint id) {
  return children[id];
}

void Graph::random_tree_recursive(uint head, uint height, uint maxBranchingFactor) {
  if (height == 0)
    return;

  int branches = rand() % (maxBranchingFactor + 1);
  for (int i = 0; i < branches; ++i) {
    uint ID = nextID++;
    set_edge(head, ID);
    random_tree_recursive(ID, height - 1, maxBranchingFactor);
  }
}

void Graph::random_tree(uint height, uint maxBranchingFactor) {
  assert(isEmpty);
  
  srand(std::chrono::system_clock::now().time_since_epoch().count());

  if (rand() % (height * maxBranchingFactor + 4) == 0)
    return; 

  isEmpty = false;
  random_tree_recursive(0, height, maxBranchingFactor);
}

