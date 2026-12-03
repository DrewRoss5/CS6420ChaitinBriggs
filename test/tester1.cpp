#define CATCH_CONFIG_MAIN // Tells Catch2 to provide a main() function
#include <catch2/catch_all.hpp>

#include "alg_util.h"
#include "alg_allocator.h"


TEST_CASE("Graph import", "import"){
	Allocator alloc = import_graph("../resources/interference_graphs/no_spill.txt");
	CHECK(alloc.num_nodes() == 5);
	CHECK(alloc.k() == 3);
	// check connections from file
	CHECK(alloc[0].neighbors.count(1) != 0);
	CHECK(alloc[0].neighbors.count(2) != 0);
	CHECK(!alloc[0].neighbors.count(4));
	CHECK(alloc[1].neighbors.count(0) != 0);
	// check additional connections
	alloc.connect(3, 4);
	CHECK(alloc[3].neighbors.count(4) != 0);
	CHECK(alloc[4].neighbors.count(3) != 0);
	// test move-related nodes
	read_moves("../resources/interference_graphs/no_spill_mov.txt", alloc);
	CHECK(alloc[3].move_related.count(4) != 0);
	CHECK(alloc[4].move_related.count(3) != 0);
	CHECK(alloc[1].move_related.count(2) != 0);
	CHECK(alloc[2].move_related.count(1) != 0);
}