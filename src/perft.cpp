#include <cstdint>
#include <string>
#include <iomanip>
#include <sstream>
#include <cstdio>
#include <algorithm>
#include <atomic>
#include <thread>
#include <vector>
#include "perft.h"
#include "position.h"
#include "movegen.h"

namespace Sloth {

    uint64_t Perft::nodes = 0;

    // Leaf counter with no shared state, so several threads can run it at once
    static uint64_t perftCount(int depth, Position& pos) {
        if (depth == 0) return 1;

        Movegen::MoveList moveList;
        Movegen::generateMoves(pos, &moveList, /*onlyCaptures=*/false);

        uint64_t count = 0;
        for (int c = 0; c < moveList.count; ++c) {
            copyBoardNoAcc(pos);
            if (pos.makeMove(pos, moveList.moves[c], MoveType::allMoves, /*updateAccumulator=*/false)) {
                count += perftCount(depth - 1, pos);
                takeBackNoAcc(pos);
            }
        }
        return count;
    }

    void Perft::perft(int depth, Position& pos) {
        nodes += perftCount(depth, pos);
    }

    std::string formatNumber(uint64_t n) {
        std::ostringstream oss;
        if (n >= 1'000'000'000ULL) {
            oss << std::fixed << std::setprecision(2) << (n / 1e9) << "B";
        } else if (n >= 1'000'000ULL) {
            oss << std::fixed << std::setprecision(2) << (n / 1e6) << "M";
        } else if (n >= 1'000ULL) {
            oss << std::fixed << std::setprecision(2) << (n / 1e3) << "K";
        } else {
            oss << n;
        }
        return oss.str();
    }

    void Perft::perftTest(int depth, Position& pos, int numThreads) {
        static const char* squareToCoordinates[] = {
            "a8","b8","c8","d8","e8","f8","g8","h8",
            "a7","b7","c7","d7","e7","f7","g7","h7",
            "a6","b6","c6","d6","e6","f6","g6","h6",
            "a5","b5","c5","d5","e5","f5","g5","h5",
            "a4","b4","c4","d4","e4","f4","g4","h4",
            "a3","b3","c3","d3","e3","f3","g3","h3",
            "a2","b2","c2","d2","e2","f2","g2","h2",
            "a1","b1","c1","d1","e1","f1","g1","h1"
        };

        struct PerftTask {
            Position pos;
            int rootIdx;
            int depth;
        };

        if (numThreads < 1) numThreads = 1;

        nodes = 0;
        printf("\nPerft\n");

        Movegen::MoveList moveList;
        Movegen::generateMoves(pos, &moveList, /*onlyCaptures=*/false);

        long startMs = getTimeMs();

        bool splitTwoPlies = numThreads > 1 && depth >= 3;

        std::vector<int> rootMoves;
        std::vector<PerftTask> tasks;

        for (int c = 0; c < moveList.count; ++c) {
            copyBoardNoAcc(pos);
            auto m = moveList.moves[c];
            if (pos.makeMove(pos, m, MoveType::allMoves, /*updateAccumulator=*/false)) {
                int rootIdx = (int)rootMoves.size();
                rootMoves.push_back(m);

                if (splitTwoPlies) {
                    Movegen::MoveList replies;
                    Movegen::generateMoves(pos, &replies, /*onlyCaptures=*/false);
                    for (int r = 0; r < replies.count; ++r) {
                        copyBoardNoAcc(pos);
                        if (pos.makeMove(pos, replies.moves[r], MoveType::allMoves, /*updateAccumulator=*/false)) {
                            tasks.push_back({ pos, rootIdx, depth - 2 });
                            takeBackNoAcc(pos);
                        }
                    }
                } else {
                    tasks.push_back({ pos, rootIdx, depth - 1 });
                }

                takeBackNoAcc(pos);
            }
        }

        // Workers pull tasks off a shared counter
        std::vector<uint64_t> taskNodes(tasks.size(), 0);
        std::atomic<size_t> nextTask{ 0 };

        auto worker = [&]() {
            size_t t;
            while ((t = nextTask.fetch_add(1, std::memory_order_relaxed)) < tasks.size())
                taskNodes[t] = perftCount(tasks[t].depth, tasks[t].pos);
        };

        int helperCount = (int)std::min<size_t>((size_t)numThreads, tasks.size()) - 1;
        std::vector<std::thread> helpers;
        for (int i = 0; i < helperCount; ++i)
            helpers.emplace_back(worker);
        worker();
        for (auto& th : helpers)
            th.join();

        std::vector<uint64_t> rootNodes(rootMoves.size(), 0);
        for (size_t t = 0; t < tasks.size(); ++t)
            rootNodes[tasks[t].rootIdx] += taskNodes[t];

        for (size_t i = 0; i < rootMoves.size(); ++i) {
            int m = rootMoves[i];
            nodes += rootNodes[i];

            int from = getMoveSource(m);
            int to   = getMoveTarget(m);
            char promo = Movegen::promotedPieces[
                static_cast<Piece::Pieces>(getMovePromotion(m))
            ];

            printf("Move: %s%s%c  Nodes: %llu\n",
                squareToCoordinates[from],
                squareToCoordinates[to],
                promo ? promo : ' ',
                (unsigned long long)rootNodes[i]
            );
        }

        long elapsed = getTimeMs() - startMs;
        uint64_t nps = elapsed
            ? (nodes * 1000ULL / static_cast<uint64_t>(elapsed))
            : nodes;

        printf(
            "\nDepth: %d\n"
            "Total nodes: %llu\n"
            "Nodes/sec: %s\n"
            "Threads: %d\n"
            "Time: %ld ms\n",
            depth,
            (unsigned long long)nodes,
            formatNumber(nps).c_str(),
            numThreads,
            elapsed
        );
    }

}
