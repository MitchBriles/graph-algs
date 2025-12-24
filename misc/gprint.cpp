#include <vector>
#include <iostream>

#include "util/graph.h"

Graph g;

void gprint(uint id, std::string tabs) {
  std::cout << tabs << id << '\n';

  for (auto e : g.get_children(id)) {
    gprint(e.first, "\t" + tabs); 
  }
}

int main() {
  std::cout << g.empty() << '\n';
  
  g.random_tree(4, 3);

  gprint(0, "");
}
