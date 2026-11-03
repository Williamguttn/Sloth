#include <cstdio>
#include <cstring>
#include <algorithm>

#include "tune.h"

namespace Sloth {
namespace Tune {

    std::vector<TunableParam>& params() {
        static std::vector<TunableParam> instance;
        return instance;
    }

    Registrar::Registrar(const char* name, int* value, int defaultValue, int min, int max, int step) {
        params().push_back({ name, value, defaultValue, min, max, step });
    }

    void printUCIOptions() {
        for (const auto& p : params()) {
            printf("option name %s type spin default %d min %d max %d\n", p.name, p.defaultValue, p.min, p.max);
        }
    }

    bool setParam(const char* name, int value) {
        for (auto& p : params()) {
            if (strcmp(p.name, name) == 0) {
                *p.value = std::clamp(value, p.min, p.max);
                return true;
            }
        }
        return false;
    }

    // OpenBench SPSA input box format: 
    // "name, int, default, min, max, C_end, R_end"
    void printSPSAInput() {
        for (const auto& p : params()) {
            if (p.step == 0) continue;
            printf("%s, int, %d, %d, %d, %.2f, 0.002\n", p.name, p.defaultValue, p.min, p.max, (double)p.step);
        }
    }

} // namespace Tune

// Reverse futility / static-eval pruning
TUNE_PARAM(RfpQMargin,                 280,      100,   500,   10);
TUNE_PARAM(RfpMargin2PerDepth,         85,       20,    150,   4);

// Futility pruning (main move loop)
TUNE_PARAM(FutilityMarginPerDepth,     157,      60,    250,   6);
TUNE_PARAM(FutilityMaxDepth,           8,        4,     12,    1);

// Razoring
TUNE_PARAM(RazorBaseMargin,            278,      100,   500,   12);
TUNE_PARAM(RazorMarginPerDepth,        290,      100,   500,   12);
TUNE_PARAM(RazorMaxDepth,              3,        2,     6,     1);

// ProbCut
TUNE_PARAM(ProbCutMargin,              170,      80,    300,   10);
TUNE_PARAM(ProbCutMinDepth,            4,        2,     10,    1);
TUNE_PARAM(ProbCutReduction,           4,        2,     6,     1);
TUNE_PARAM(ProbCutTTDepthMargin,       6,        1,     10,    1);

// Null move pruning
// reduction = NmpBaseReduction + depth / NmpDepthDivisor + min((eval - beta) / NmpEvalDivisor, NmpEvalMaxReduction)
TUNE_PARAM(NmpMinDepth,                3,        1,     6,     1);
TUNE_PARAM(NmpBaseReduction,           4,        2,     6,     1);
TUNE_PARAM(NmpDepthDivisor,            4,        2,     8,     1);
TUNE_PARAM(NmpEvalDivisor,             200,      100,   400,   20);
TUNE_PARAM(NmpEvalMaxReduction,        3,        0,     5,     1);

// Late move pruning: count(depth) = (LmpBase100 + LmpMult100 * depth * depth) / 100, halved when not improving
TUNE_PARAM(LmpMaxDepth,                8,        4,     12,    1);
TUNE_PARAM(LmpBase100,                 300,      100,   800,   40);
TUNE_PARAM(LmpMult100,                 100,      50,    200,   10);

// History pruning (fixed: pruning is effectively off at 8000 while it is being tested)
TUNE_PARAM(HistoryPruningMargin,       8000,     1000,  16000, 0);
TUNE_PARAM(HistoryPruningMaxDepth,     4,        2,     8,     0);

// Late move reduction
TUNE_PARAM(LmrMinDepth,                3,        2,     6,     1);
TUNE_PARAM(LmrBase100,                 94,       0,     150,   8);
TUNE_PARAM(LmrDivisor100,              143,      100,   400,   10);
TUNE_PARAM(LmrPvReduction100,          36,       0,     200,   25);
TUNE_PARAM(LmrHistoryDivisor,          7909,     2048,  16384, 1000);

// Aspiration window
TUNE_PARAM(AspirationWindow,           56,       10,    100,   4);

// History heuristic
TUNE_PARAM(HistMalusPct,               112,      25,    200,   15);
TUNE_PARAM(HistBonusMul,               305,      100,   600,   30);
TUNE_PARAM(HistBonusSub,               226,      0,     600,   40);
TUNE_PARAM(HistBonusMax,               2384,     1000,  4000,  200);
TUNE_PARAM(CaptureAttackerDivisor,     9,        2,     16,    1);
TUNE_PARAM(CaptureSeeDivisor,          2,        1,     8,     1);

// Time management (fixed: tuning these needs time-based games, not fixed nodes)
TUNE_PARAM(MoveOverhead,               10,       0,     1000,  0);
TUNE_PARAM(TmSoftDivisor,              25,       10,    60,    0);
TUNE_PARAM(TmIncPct,                   75,       0,     100,   0);
TUNE_PARAM(TmHardPct,                  300,      100,   800,   0);
TUNE_PARAM(TmMaxClockPct,              75,       20,    95,    0);

} // namespace Sloth
