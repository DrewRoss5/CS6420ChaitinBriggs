#ifndef ALG_UTIL_H
#define ALG_UTIL_H

#include <string>

#include "alg_allocator.h"

int read_int(std::stringstream& stream, char delim, const std::string& error_message);
Allocator import_graph(std::string& file_path);

#endif