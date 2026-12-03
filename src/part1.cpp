#include <iostream>

#include "alg_allocator.h"
#include "alg_util.h"

using namespace std;

int main(int argc, char** argv) {
  if (argc != 3) {
    std::cerr << "Error: This program takes exactly two argument" << std::endl;
    return 1;
  }
  // import graph file
  Allocator alloc;
  try {
    alloc = import_graph(argv[1]);
  }
  catch (const std::runtime_error& e) {
    std::cerr << "Error importing graph file: " << e.what() << std::endl;
    return 1;
  }
  // read move insturctions
  try {
    read_moves(argv[2], alloc);
  }
  catch (const std::runtime_error& e) {
    std::cerr << "Error reading move instructions: " << e.what() << std::endl;
    return 1;
  }
  // run the allocation and display results
  alloc.allocate();
  std::cout << "Allocations: " << std::endl;
  for (int i = 0; i < alloc.num_nodes(); i++) {
    std::cout << i << ": ";
    if (alloc[i].removed) {
      // check if this spilled or merged
      if (alloc[i].spilled)
        std::cout << "Spilled" << std::endl;
      else
        std::cout << "Merged with " << alloc[i].merged << std::endl;
    }
    else {
      std::cout << "r" << alloc[i].color << std::endl;
    }
  }
  std::cout << "\nTotal Spill Cost: " << alloc.total_spill() << std::endl; 
  // check validity
  bool valid = alloc.is_valid();
  std::cout << "Valid Allocation: ";
  if (valid)
    std::cout << "Yes" << std::endl;
  else
    std::cout << "No (We have a bug)" << std::endl;
  return 0;
}
