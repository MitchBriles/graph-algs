/**
 * This program demonstrates usage of Graph::random_tree,
 * and prints the tree nicely.
 */

#include <cstddef>
#include <iostream>

#include "util/graph.h"

#define USE_BOX_DRAWING 1

Graph g;

void gprint(uint id, const std::string& prefix, bool isLast, bool isRoot) {
  if (!isRoot) {
#if USE_BOX_DRAWING
    std::cout << prefix << (isLast ? "└── " : "├── ");
#else
    std::cout << prefix << (isLast ? "`-- " : "|-- ");
#endif
  }
  std::cout << id << '\n';

  auto& children = g.get_children(id);
  for (std::size_t i = 0; i < children.size(); ++i) {
    bool childIsLast = (i + 1 == children.size());
    std::string childPrefix = isRoot ? "" : prefix +
#if USE_BOX_DRAWING
      (isLast ? "    " : "│   ");
#else
      (isLast ? "    " : "|   ");
#endif
    gprint(children[i].first, childPrefix, childIsLast, false);
  }
}

int main() {
  // std::cout << g.empty() << '\n';
  
  g.random_tree(/*Height*/ 8, /*Max Branching Factor*/ 2);

  gprint(0, "", true, true);
}
