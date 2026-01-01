test_visualizer:
	cd util && \
	clang++ test_visualizer.cpp graph.cpp -o tester && \
	( ./tester & pid=$$!; wait $$pid; cd "$$pid" && rm ../tester && open . )

