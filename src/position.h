#ifndef POSITION_H_INCLUDED
#define POSITION_H_INCLUDED

#include <iostream>
#include <string>
#include <string.h>

#include "nnue.h"

#include "bitboards.h"
#include "time.h"

#include "types.h"

namespace Sloth {
	#define copyBoardNoAcc(pos)                                 \
		U64  bbsCopy[12], occCopies[3];                         \
		int  side, enPassant, castle, fifty;                    \
		U64  hashKeyCopy = pos.hashKey;                         \
		memcpy(bbsCopy,        pos.bitboards, 96);       \
		memcpy(occCopies,      pos.occupancies, 24);     \
		side       = pos.sideToMove;                            \
		enPassant  = pos.enPassant;                             \
		castle     = pos.castle;                                \
		fifty      = pos.fifty;

	#define takeBackNoAcc(pos)                                   \
		memcpy(pos.bitboards, bbsCopy,   96);             \
		memcpy(pos.occupancies, occCopies, 24);           \
		pos.sideToMove = side;                                   \
		pos.enPassant  = enPassant;                              \
		pos.castle     = castle;                                 \
		pos.fifty      = fifty;                                  \
		pos.hashKey    = hashKeyCopy;

	#define copyBoard(pos)                                      \
		copyBoardNoAcc(pos)                                     \
		NN_Accumulator nnue_acc_copy;                           \
		memcpy(nnue_acc_copy, pos.nnue_acc, sizeof(nnue_acc_copy));

	#define takeBack(pos)                                        \
		memcpy(pos.nnue_acc, nnue_acc_copy, sizeof(nnue_acc_copy)); \
		takeBackNoAcc(pos)

	class Position {
	public:
		int sideToMove = -1;
		int enPassant = no_sq; // en passant square
		int castle;
		bool debug = false;
		int fifty = 0;
		U64 hashKey = 0ULL;
		NN_Accumulator nnue_acc;

		U64 bitboards[12];
		U64 occupancies[3];

		U64 repetitionTable[1000];
		int repetitionIndex = 0;

		int makeMove(Position& pos, int move, int moveFlag, bool updateAccumulator = true);

		// Brings nnue_acc up to date with `move`, which makeMove(..., false) has just made
		void updateAccumulator(int move);
		int lastCaptured = -1; // piece captured by the last makeMove, -1 if none

		Position parseFen(const char *fen);

		void printBoard();

		int isSquareAttacked(int square, int side);
		U64 attackersTo(int square, U64 occ);
		U64 pawnAttacks(int color);
		U64 attackedBy(int color);
		U64 attackedTwice(int color);

		void printAttackedSquares(int side);

		Time time; // time holder for the position
	};

	extern Position game; // this game is going to be the class for every chess game that the engine plays

	namespace Zobrist {
		extern U64 pieceKeys[12][64];
		extern U64 enPassantKeys[64];
		extern U64 castlingKeys[16];
		extern U64 sideKey;

		void initRandomKeys();
		U64 generateHashKey(Position& pos);
	}
}

#endif