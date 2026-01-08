CXX = clang++
CXX_FLAGS = -Wall -g -I.

GRAPH_DEPS = util/graph.cpp util/graph.h
GRAPH = util/graph.cpp

gprint: misc/gprint.cpp $(GRAPH_DEPS)
	$(CXX) -o misc/gprint misc/gprint.cpp $(GRAPH) $(CXX_FLAGS)

