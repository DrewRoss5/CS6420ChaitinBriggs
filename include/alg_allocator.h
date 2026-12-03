#ifndef ALG_ALLOCATOR_H
#define ALG_ALLOCATOR_H


#define COLOR_SPILL -1

#include <sstream>
#include <vector>
#include <cstddef>
#include <stack>
#include <unordered_set>

// represents a live range (NOTE: A color of -1 indicates a spill)
struct Node {
    std::unordered_set<int> neighbors;
    std::unordered_set<int> move_related;
    bool checked;
    bool removed;
    bool spilled {false};
    int spill_cost {-1};
    int color {-1};
    int merged {-1};
    int degree() {return neighbors.size();}
};

class Allocator {
    public:
        Allocator() {}
        Allocator(size_t reg_count, size_t num_nodes);
        // calls all allocataion phases
        void allocate();
        // returns true if the allocation is valid
        bool is_valid();
        // writes dummy assembly code to the stream, loading initial values into registers/memory offsets
        void compile(std::stringstream& stream);
        // setters
        void connect(int v, int u);
        void move(int v, int u);
        void set_spill_cost(int v, int cost);
        void set_color(int v, int color);
        // getters
        size_t num_nodes() {return _graph.size();}
        size_t k() {return _reg_count;}
        int total_spill();
        Node& at(size_t index);
        Node& operator[](size_t index);
    private:
        // member variables
        size_t _reg_count;
        std::vector<Node> _graph;
        // pass temporaries
        int _real_size;
        std::stack<int> _stack;

        // methods
        bool _is_valid(int v);
        bool _safe_coallesece(Node& candidate);
        // allocation phases 
        void _coallesce();
        void _simplify();
        bool _select();
        void _insert(int v);
};

#endif