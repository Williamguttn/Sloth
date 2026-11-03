#ifndef NNUE_H_INCLUDED
#define NNUE_H_INCLUDED

#include <inttypes.h>

// (768 x NN_INPUT_BUCKETS -> NN_HIDDEN)x2 -> NN_OUTPUT_BUCKETS

#ifndef NN_HIDDEN
#define NN_HIDDEN 512
#endif
#ifndef NN_INPUT_BUCKETS
#define NN_INPUT_BUCKETS 1
#endif
#ifndef NN_OUTPUT_BUCKETS
#define NN_OUTPUT_BUCKETS 1 // defaults to 8 in build files
#endif
#define NN_QA 255
#define NN_QB 64
#define NN_SCALE 400

// acc[0] is White's perspective, acc[1] Black's
typedef int16_t NN_Accumulator[2][NN_HIDDEN];

int nn_load(const char* filename);


// acc[side] = bias. Follow with nn_add_piece for every piece on the board
void nn_init_side(NN_Accumulator acc, int side);

void nn_add_piece(NN_Accumulator acc, int side, int ksq, int piece_type, int piece_color, int sq);
void nn_mov_piece(NN_Accumulator acc, int side, int ksq, int piece_type, int piece_color, int from, int to);
void nn_capture_piece(NN_Accumulator acc, int side, int ksq, int piece_type, int piece_color, int from, int to, int captured_type);

// Always false with NN_INPUT_BUCKETS == 1
bool nn_king_move_needs_refresh(int side, int from, int to);

int nn_evaluate(NN_Accumulator acc, int sideToMove, int pieceCount);

#endif // NNUE_H_INCLUDED
