#import "@preview/diagraph:0.3.6"

#{
  let test_string = "titel 1, vertex1 -> vertex2 [label=\"edge\"] vertex3 -> vertex4 [label=\"edge\"]; title 1, vertex1 -> vertex2 [label=\"edge1\"] vertex3 -> vertex4 [label=\"edge2\"]"

  let graphs = sys.inputs.at("files", default: test_string).split(";")
  for graph_string in graphs {
    let graph_parts = graph_string.split(",")
    let graph_name = graph_parts.at(0, default: "")
    let graph_data = graph_parts.at(1, default: "")
    [= #{graph_name}]
    diagraph.render("digraph { " + graph_data + " }")
  }
}
