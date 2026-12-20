#include "board_path_scratch.h"
#include <stddef.h>

BoardPathScratch D_8015EE80;
/* Independent geometry component adjacent to the search scratch. */
s16 D_8015EEC8;

typedef char path_origin_size[(sizeof(S02B4) == 6) ? 1 : -1];
typedef char path_node_size[(sizeof(NodeAFDEC) == 8) ? 1 : -1];
typedef char path_node_x[(offsetof(NodeAFDEC, x) == 0) ? 1 : -1];
typedef char path_node_y[(offsetof(NodeAFDEC, y) == 2) ? 1 : -1];
typedef char path_node_z[(offsetof(NodeAFDEC, z) == 4) ? 1 : -1];
typedef char path_node_direction[(offsetof(NodeAFDEC, w) == 6) ? 1 : -1];
typedef char path_storage_size[(sizeof(BoardPathScratch) == 72) ? 1 : -1];
