#include <stdexcept>
#include <limits>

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
    // reduce the graph to an r-colorable real one
    _real_size = _graph.size();
    bool colorable = false;
    while (!colorable) {
        _coallesce();
        _simplify();
        colorable = _select();
    }
    // assign each remaining node a color
    while (!_stack.empty()) {
        _insert(_stack.top());
        _stack.pop();
    }

}

void Allocator::_coallesce() {
    // check if we can coallesce any nodes
    for (int i = 0; i < _graph.size(); i++) {
        // skip already merged nodes
        if (_graph[i].removed)
            continue;
        // initialize resulting combined node
        Node combined = _graph[i];
        for (int candidate : _graph[i].move_related) {
            // check if we can coallesece
            if (!combined.neighbors.count(candidate)) {
                // create temporary combined node and see if it passes the test
                Node tmp = combined;
                tmp.spill_cost += _graph[candidate].spill_cost;
                for (int neighbor : _graph[candidate].neighbors) 
                    tmp.neighbors.insert(neighbor);
                if (_safe_coallesece(tmp)) {
                    combined = tmp;
                    combined.neighbors.erase(candidate);
                    combined.neighbors.erase(i);
                    _graph[candidate].removed = true;
                    _graph[candidate].merged = i;
                    _real_size--;
                }
            }
        }
        _graph[i] = combined;
    }
    // clean up step
    for (Node& node : _graph) {
        std::unordered_set<int> new_neighbors;
        for (int neighbor : node.neighbors) {
            if (!_graph[neighbor].removed)
                new_neighbors.insert(neighbor);
        }
        node.neighbors = new_neighbors;
    }
}

void Allocator::_simplify() {
    // push all nodes with fewer than k neighbors onto the stack, removing them from the graph
    for (int i = 0; i < _graph.size(); i++) {
        if (_graph[i].removed) 
            break;
        if (_graph[i].degree() < _reg_count) {
            _graph[i].removed = true;
            for (int n : _graph[i].neighbors) 
                _graph[n].neighbors.erase(i);
            _stack.push(i);
            _real_size--;
        }
    }
}


// performs the select step, returns true if the graph is r-colorable
bool Allocator::_select() {
    // no nodes remain in the graph. We're done!
    if (_real_size == 0)
        return true;
    // find a node to spill, and remove it from the graph
    // using (spill_cost/ degree) as our heuristic
    int selected;
    double min_spill_cost = std::numeric_limits<double>::max();
    for (int i = 0; i < _graph.size(); i++) {
        // skip removed nodes
        if (_graph[i].removed)
            continue;
        double cost = static_cast<double>(_graph[i].spill_cost) / _graph[i].degree();
        if (cost < min_spill_cost) {
            selected = i;
            min_spill_cost = cost;
        }
    }
    // remove the selected node from the graph
    _graph[selected].removed = true;
    _graph[selected].spilled = true;
    for (int n : _graph[selected].neighbors)
        _graph[n].neighbors.erase(selected);
    return false;
}

// inserts a removed node back into the graph
void Allocator::_insert(int v) {
    // reconnect neighbors removed when popped
    for (int n : _graph[v].neighbors) 
        connect(n, v);
    // find first valid color
    int color = -1;
    for (int candidate = 0; candidate < _reg_count; candidate++) {
        bool valid = true;
        for (int n : _graph[v].neighbors) {
            if (_graph[n].color == candidate) {
                valid = false;
                break;
            }
        }
        // check if no neighbors share the color
        if (valid) {
            color = candidate;
            break;
        }
    }
    _graph[v].removed = false;
    _graph[v].color = color;
    _real_size++;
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

// returns the total sum cost of all spilled nodes
int Allocator::total_spill() {
    int sum = 0;
    for (Node& node : _graph) {
        if (node.spilled)
            sum += node.spill_cost;
    }
    return sum;
}

// checks if a potential merge node is "safe" (less than k neighbors with degree >= k)
bool Allocator::_safe_coallesece(Node& candidate) {
    int count = 0;
    for (int neighbor : candidate.neighbors) {
        if (_graph[neighbor].degree() >= _reg_count) {
            count++;
            if (count == _reg_count)
                return false;
        }
    }
    return true;
}