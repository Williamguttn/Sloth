#ifndef TUNE_H_INCLUDED
#define TUNE_H_INCLUDED

#include <vector>

namespace Sloth {
namespace Tune {

    struct TunableParam {
        const char* name;
        int*        value;
        int         defaultValue;
        int         min;
        int         max;
        int         step;   // SPSA C_end (initial step size); 0 = fixed, left out of the SPSA input
    };

    std::vector<TunableParam>& params();

    struct Registrar {
        Registrar(const char* name, int* value, int defaultValue, int min, int max, int step);
    };

    void printUCIOptions();

    bool setParam(const char* name, int value);

    void printSPSAInput();

} // namespace Tune
} // namespace Sloth

#define TUNE_PARAM(name, defaultValue, minValue, maxValue, step) \
    int name = defaultValue; \
    static Sloth::Tune::Registrar name##_registrar(#name, &name, defaultValue, minValue, maxValue, step)

namespace Sloth {

    // ---- Reverse futility / static-eval pruning ----
    extern int RfpQMargin;
    extern int RfpMargin2PerDepth;

    // ---- Futility pruning (main move loop) ----
    extern int FutilityMarginPerDepth;
    extern int FutilityMaxDepth;

    // ---- Razoring ----
    extern int RazorBaseMargin;
    extern int RazorMarginPerDepth;
    extern int RazorMaxDepth;

    // ---- ProbCut ----
    extern int ProbCutMargin;
    extern int ProbCutMinDepth;
    extern int ProbCutReduction;
    extern int ProbCutTTDepthMargin;

    // ---- Null move pruning ----
    // reduction = NmpBaseReduction + depth / NmpDepthDivisor + min((eval - beta) / NmpEvalDivisor, NmpEvalMaxReduction)
    extern int NmpMinDepth;
    extern int NmpBaseReduction;
    extern int NmpDepthDivisor;
    extern int NmpEvalDivisor;
    extern int NmpEvalMaxReduction;

    // ---- Late move pruning ----
    // count(depth) = (LmpBase100 + LmpMult100 * depth * depth) / 100, halved when not improving
    extern int LmpMaxDepth;
    extern int LmpBase100;
    extern int LmpMult100;

    // ---- History pruning ----
    extern int HistoryPruningMargin;
    extern int HistoryPruningMaxDepth;

    // ---- Late move reduction ----
    extern int LmrMinDepth;
    extern int LmrBase100;     // formula base, scaled by 100
    extern int LmrDivisor100;  // formula divisor, scaled by 100
    extern int LmrPvReduction100; // subtracted from the fractional reduction, scaled by 100
    extern int LmrHistoryDivisor; // reduction changes by (main + continuation history) / this

    // ---- Aspiration window ----
    extern int AspirationWindow;

    // ---- History heuristic ----
    extern int HistMalusPct;   // malus = bonus * HistMalusPct / 100
    extern int HistBonusMul;   // history bonus = min(HistBonusMul * depth - HistBonusSub, HistBonusMax)
    extern int HistBonusSub;
    extern int HistBonusMax;
    extern int CaptureAttackerDivisor;
    extern int CaptureSeeDivisor;

    // ---- Time management ----
    // soft = (time - MoveOverhead) / TmSoftDivisor + inc * TmIncPct / 100
    // hard = min(soft * TmHardPct / 100, clock * TmMaxClockPct / 100)
    extern int MoveOverhead;
    extern int TmSoftDivisor;
    extern int TmIncPct;
    extern int TmHardPct;
    extern int TmMaxClockPct;

} // namespace Sloth

#endif
