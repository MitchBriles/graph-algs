#include <vector>
#include <cstdlib>
#include <cassert>
#include <chrono>
#include <unistd.h>
#include <sys/stat.h>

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

void Graph::visualize() {
  int pid = getpid();
  std::string dir = std::to_string(pid);
  mkdir(dir.c_str(), 0755);

  auto timestamp = std::chrono::system_clock::now().time_since_epoch().count();
  std::string svg_filename = dir + "/" + std::to_string(pid) + "_" + std::to_string(timestamp) + ".svg";

  std::string graph_data = std::to_string(timestamp) + ", ";
  for (auto& [from, edges] : children) {
    for (auto& [to, weight] : edges) {
      graph_data += std::to_string(from);
      graph_data += " -> ";
      graph_data += std::to_string(to);
      graph_data += " [label=\\\"" + std::to_string(weight) + "\\\"] ";
    }
  }

  std::string typst_template = R"(
#import "@preview/diagraph:0.3.6"

#{
  let graphs = sys.inputs.at("files", default: "").split(";")
  for graph_string in graphs {
    let graph_parts = graph_string.split(",")
    let graph_name = graph_parts.at(0, default: "")
    let graph_data = graph_parts.at(1, default: "")
    [= #{graph_name}]
    diagraph.render("digraph { " + graph_data + " }")
  }
}
)";

  std::string cmd = "echo '";
  cmd += typst_template;
  cmd += "' | typst compile --format svg --input files=\"";
  cmd += graph_data + "\" - " + svg_filename;
  system(cmd.c_str());
}

