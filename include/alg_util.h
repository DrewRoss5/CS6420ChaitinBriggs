#ifndef ALG_UTIL_H
#define ALG_UTIL_H

#include <string>

#include "alg_allocator.h"

Allocator import_graph(const std::string& file_path);
void read_moves(const std::string& file_path, Allocator& alloc);

#endif