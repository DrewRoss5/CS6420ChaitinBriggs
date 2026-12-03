#define CATCH_CONFIG_MAIN // Tells Catch2 to provide a main() function
#include <catch2/catch_all.hpp>

#include "alg_util.h"
#include "alg_allocator.h"

bool test_allocation(const std::string& file_name) {
	// import graph and move instructions
	Allocator alloc = import_graph("../resources/i_graphs/"+file_name+".txt");
	read_moves("../resources/i_graphs/"+file_name+"_mov.txt", alloc);
	// allocate and verify
	alloc.allocate();
	return alloc.is_valid();
}

TEST_CASE("Graph import", "import"){
	Allocator alloc = import_graph("../resources/i_graphs/no_spill.txt");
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
	read_moves("../resources/i_graphs/no_spill_mov.txt", alloc);
	CHECK(alloc[3].move_related.count(4) != 0);
	CHECK(alloc[4].move_related.count(3) != 0);
	CHECK(alloc[1].move_related.count(2) != 0);
	CHECK(alloc[2].move_related.count(1) != 0);
}

TEST_CASE("Coallesce", "combine") {
	Allocator alloc = import_graph("../resources/i_graphs/c_test_1.txt");
	read_moves("../resources/i_graphs/c_test_1_mov.txt", alloc);
	alloc.allocate();
	// check that nodes 2, 3, and 4 were removed (all should be merged)
	CHECK(alloc[2].removed);
	CHECK(alloc[3].removed);
	CHECK(alloc[4].removed);
	// check that each remaining node has only one neighbor
	CHECK(alloc[1].degree() == 1);
	CHECK(alloc[0].degree() == 1);
	// these weights let us check that the proper nodes were merged
	CHECK(alloc[0].spill_cost == 11);
	CHECK(alloc[1].spill_cost == 8);
}

TEST_CASE("Allocation", "alloc") {
	// all of these files have been checked manually, this is just a formality to ensure that no future changes break
	// known good tests
	std::vector<std::string> names = {
		"spill",
		"no_spill",
		"c_test_1",
		"c_test_2",
		"final"
	};
	for (const std::string& name : names) 
		CHECK(test_allocation(name));
}