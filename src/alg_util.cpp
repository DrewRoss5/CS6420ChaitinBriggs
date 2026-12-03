#include <iostream>
#include <fstream>

#include "alg_util.h"

// reads the string up to a deliminator and returns it as an integer.
// This throws an exception if there is no valid integer. 
// This also takes advantage of the fact that this program should have no negative integers in input
int read_int(std::stringstream& stream, char delim, const std::string& error_message) {
    if (stream.eof())
        throw std::runtime_error(error_message);
    std::string buf;
    std::getline(stream, buf, delim);
    size_t pos;
    int retval;
    try {
        retval = std::stoi(buf, &pos);
        if (pos != buf.size())
            retval = -1;
    }
    catch (...) {
        retval = -1;
    }
    if (retval < 0) 
        throw std::runtime_error(error_message);
    return retval;
}

// imports a node line from the stream. this can propogate errors from read_int. 
// This is a bit hacky, but works for a utility function on a deadline
void import_node(std::stringstream& stream, Allocator& alloc) {
    if (stream.eof())
        return;
    std::string buf;
    std::getline(stream, buf);
    std::stringstream node_stream(buf);
    // read id and spill cost
    int id = read_int(node_stream, ',', "node id must be a positive integer");
    int cost = read_int(node_stream, ':', "spill cost must be a positive integer");
    if (id >= alloc.num_nodes())
        throw std::runtime_error("node out of range");
    // check to ensure that this node hasn't already been set
    if (alloc[id].spill_cost != -1)
        throw std::runtime_error("redeclaration of node");
    alloc[id].spill_cost = cost;
    // check for edge case (no neighbors)
    if (node_stream.peek() == '\n' || node_stream.peek() == '\r')
        return;
    // read neighbors
    while (!node_stream.eof()) {
        int tmp = read_int(node_stream, ' ', "neighbors must be positive, in-range, integers");
        if (tmp >= alloc.num_nodes())
            throw std::runtime_error("neighbor node out of range");
        alloc.connect(id, tmp);
    }
}

// imports a graph from a file. this can propogate errors from import_node
Allocator import_graph(const std::string& file_path) {
    // open and validate file
    std::ifstream in_file(file_path);
    if (!in_file.is_open())
        throw std::runtime_error("cannot read graph file. Does it exist?");
    std::stringstream stream;
    stream << in_file.rdbuf();
    // read number of nodes and registers
    int num_nodes = read_int(stream, ' ', "node count must be a positive integer");
    int num_regs = read_int(stream, '\n', "register count must be a positive integer");
    Allocator retval(num_regs, num_nodes);
    // read each node line
    int count = 0;
    while (!stream.eof()) {
        import_node(stream, retval);
        count++;
        
    }
    if (count != num_nodes) {
        std::cout << "Expected: " << num_nodes << " Got: " << count << std::endl; 
        throw std::runtime_error("insufficient nodes defined :(");
    }
    // clean up and return
    in_file.close();
    return retval;
}

// reads simulated move instructions, and updates the allocator accordingly
void read_moves(const std::string& file_path, Allocator& alloc) {
     // open and validate file
    std::ifstream in_file(file_path);
    if (!in_file.is_open())
        throw std::runtime_error("cannot read move file. Does it exist?");
    std::stringstream stream;
    stream << in_file.rdbuf();
    while (!stream.eof()) {
        // read in two ints
        int v = read_int(stream, ' ', "variables must be valid, positive integers");
        if (stream.eof())
            throw std::runtime_error("missing target for move instruction");
        int u = read_int(stream, '\n', "variables must be valid, positive integers");
        // check bounds
        if (u > alloc.num_nodes() || v > alloc.num_nodes())
            throw std::runtime_error("variable out of range");
        // move
        alloc.move(v, u);
    }
    // clean up
    in_file.close();
}