# Usage Guide:
## CLI Program
Call prog1 with two arguments, the first argument should be a graph file path, the second should be a move-instruction file path, the program will then display the allocation details for each node. For all 5 provided test cases, the graph files have no specific suffix, and the move-instructions all end with "_mov". All test files are in `resources/i_graphs`. 

For example, one particularly interesting allocation is:
`./prog1 ../resources/i_graphs/final.txt ../resources/i_graphs/final_mov.txt`

As this graph starts uncolorable, however with the coalesce and select steps, the final allocation only has one direct spill and uses only two registers.

## File Layout:
### Graph Files:
The first line of the file specifies, in order, the number of vertices for the graph, and the number of registers/colors availble. For example a file with the first line:
`10 8`
Expects 10 nodes, and has 8 colors available. 
The remaining lines are node entries, in the format 
`<id>, <spill_cost>:[neighbor_1] [neighbor_2]...`
This spacing has to be exact, as the focus of this assignment is to make an algorithm, not just utility functions. As the interference graph is undirected, edges are inherently biderectional, as such both of these:
```
1, 3:0 2
2, 3:1
```
and 
```
1, 3:0 2
2, 3:
```
Will result in node 1 interfering with node 2 and vice-versa.
Of note, **nodes are zero-indexed.**.

### Move Instructions:
Unfortunaltely, these files are not literal assembly move-instructions, but rather, each line expects two node numbers. For example the line:
```
5 3
```
Ensures that nodes 5 and 3 are move-related, and can be merged if they don't interfere. Order does not matter, as the move-related graph implementation is also undirected. 
