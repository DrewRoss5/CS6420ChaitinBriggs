#include <stdexcept>

#include "alg_allocator.h"

Allocator::Allocator(size_t reg_count, size_t num_nodes) {
    _reg_count = reg_count;
    _graph.resize(num_nodes);
}

// ALLOCATION METHODS FOLLOW
void Allocator::allocate() {
    // for checking valdity post-allocation
    for (int i = 0; i < _graph.size(); i++) {
        _graph[i].checked = false;
        _graph[i].removed = false;
    }
}

void Allocator::_coallesce() {

}

void Allocator::_simplify() {
    // placeholder
}

void Allocator::_select() {
    // placeholder
}

// SETTERS FOLLOW
// connects u and v
void Allocator::connect(int v, int u) {
    this->at(v).neighbors.insert(u);
    this->at(u).neighbors.insert(v);
}

// adds u and v to eachother's move-related list
void Allocator::move(int v, int u) {
    this->at(v).move_related.insert(u);
    this->at(u).move_related.insert(v);

}

void Allocator::set_spill_cost(int v, int cost) {
    this->at(v).spill_cost = cost;
}

void Allocator::set_color(int v, int color) {
    this->at(v).color = color;
}


// GETTERS FOLLOW
// returns a pointer to node with the given id this DOES check bounds
Node& Allocator::at(size_t index) {
    if (index >= _graph.size())
        throw std::runtime_error("node ID out of bounds");
    return _graph[index];
} 

// returns a pointer to node with the given id, this does NOT check bounds
Node& Allocator::operator[](size_t index) {
    return _graph[index];
}

// returns if the allocation is valid
bool Allocator::is_valid() {
    for (int i = 0; i < _graph.size(); i++) {
        if (!_is_valid(i))
            return false;
    }
    return true;
}

// checks if any of this node's children share the same color, and recursively calls the check on children
bool Allocator::_is_valid(int v) {
    // base case: this node has already been checked
    if (_graph[v].checked)
        return true;
    _graph[v].checked = true;
    // nothing to check if this is spilled
    if (_graph[v].color == COLOR_SPILL)
        return true;
    // check neighbors
    for (int neighbor : _graph[v].neighbors) {
        if (_graph[neighbor].color == _graph[v].color)
            return false;
        if (!_is_valid(neighbor))
            return false;
    }
    return true;
}
