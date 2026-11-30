// Search for 12-tone rows whose every stretch of k consecutive pitches
// (k = 6, 5, 4, 3) is codiatonic, i.e. fits inside some diatonic scale.
//
// Rows are treated cyclically: stretches wrap around from the end of the row
// to its beginning (this is what makes the property rotation-invariant, so
// that rotational equivalence is meaningful).
//
// Rows are reported once per equivalence class under transposition,
// inversion, retrograde and rotation (in any combination). The representative printed
// is the lexicographically smallest member of the class.
//
// Each row is listed under the largest k for which it qualifies.
// A row that qualifies for k also qualifies for every smaller k.

#include <array>
#include <cstdio>
#include <vector>

using Row = std::array<int, 12>;

static bool codiatonic[1 << 12];

static void buildCodiatonicTable() {
    const int major[7] = {0, 2, 4, 5, 7, 9, 11};
    int scales[12];
    for (int t = 0; t < 12; ++t) {
        int m = 0;
        for (int d : major) m |= 1 << ((d + t) % 12);
        scales[t] = m;
    }
    for (int set = 0; set < (1 << 12); ++set) {
        codiatonic[set] = false;
        for (int s : scales)
            if ((set & ~s) == 0) { codiatonic[set] = true; break; }
    }
}

// Mask of the k pitches starting at position i, wrapping cyclically.
static int windowMask(const Row& r, int i, int k) {
    int m = 0;
    for (int j = 0; j < k; ++j) m |= 1 << r[(i + j) % 12];
    return m;
}

// Largest k (up to 12) such that every cyclic window of length k is codiatonic.
static int maxCodiatonicSpan(const Row& r) {
    int best = 2;
    for (int k = 3; k <= 12; ++k) {
        for (int i = 0; i < 12; ++i)
            if (!codiatonic[windowMask(r, i, k)]) return best;
        best = k;
    }
    return best;
}

// True if r is the lexicographically smallest row in its class under
// rotation x retrograde x transposition x inversion (576 transformations).
static bool isCanonical(const Row& r) {
    for (int rot = 0; rot < 12; ++rot) {
        for (int dir : {1, -1}) {          // -1 = retrograde
            for (int sign : {1, -1}) {     // -1 = inversion
                Row t;
                for (int j = 0; j < 12; ++j) {
                    int src = ((rot + dir * j) % 12 + 12) % 12;
                    t[j] = ((sign * (r[src] - r[rot])) % 12 + 12) % 12;
                }
                if (t < r) return false;
            }
        }
    }
    return true;
}

static const int MIN_K = 3;
static const int MAX_K = 12;  // spans above 6 are reported only if found

static Row row;
static int usedMask = 0;
static std::vector<Row> found[MAX_K + 1];

static void search(int pos) {
    if (pos == 12) {
        int k = maxCodiatonicSpan(row);  // also checks wrap-around windows
        if (k < MIN_K) return;
        if (!isCanonical(row)) return;
        found[k].push_back(row);
        return;
    }
    for (int p = 0; p < 12; ++p) {
        if (usedMask & (1 << p)) continue;
        row[pos] = p;
        // Prune: the non-wrapping window of MIN_K ending here must be codiatonic.
        if (pos >= MIN_K - 1) {
            int m = 0;
            for (int j = pos - MIN_K + 1; j <= pos; ++j) m |= 1 << row[j];
            if (!codiatonic[m]) continue;
        }
        usedMask |= 1 << p;
        search(pos + 1);
        usedMask &= ~(1 << p);
    }
}

static char pc(int p) { return "0123456789TE"[p]; }

static void printRow(const Row& r) {
    for (int p : r) std::putchar(pc(p));
}

// Since rows are considered cyclically, a class "contains" an all-interval
// row if some rotation of it has 11 distinct successive intervals (1..11).
// The closing interval of an all-interval row is always a tritone (66 mod 12
// = 6), so this holds iff the 12 cyclic intervals are {1..11} plus one extra
// 6, and the all-interval rotation begins right after one of the two tritones.
// Returns the number of all-interval rotations (0, 1 or 2) and stores them.
static int allIntervalRotations(const Row& r, Row out[2]) {
    int n = 0;
    for (int rot = 0; rot < 12; ++rot) {
        int seen = 0;
        bool ok = true;
        for (int j = 0; j < 11 && ok; ++j) {
            int iv = ((r[(rot + j + 1) % 12] - r[(rot + j) % 12]) % 12 + 12) % 12;
            if (seen & (1 << iv)) ok = false;
            seen |= 1 << iv;
        }
        if (!ok) continue;
        for (int j = 0; j < 12; ++j)
            out[n][j] = ((r[(rot + j) % 12] - r[rot]) % 12 + 12) % 12;
        ++n;
    }
    return n;
}

// Print the longest codiatonic stretches of r (wrapping around allowed), as
// "  longest N: s1 s2 ..." listing every stretch that reaches that length.
// A stretch can't exceed 7 notes, since a diatonic scale has only 7 pitches.
// Nothing is printed when the longest stretch equals the row's group length.
static void printLongestStretches(const Row& r, int groupK) {
    int best = 0;
    for (int k = 7; k >= 1 && best == 0; --k)
        for (int i = 0; i < 12; ++i)
            if (codiatonic[windowMask(r, i, k)]) { best = k; break; }
    if (best == groupK) return;  // nothing beyond what the group heading says
    std::printf("  longest %d:", best);
    for (int i = 0; i < 12; ++i) {
        if (!codiatonic[windowMask(r, i, best)]) continue;
        std::putchar(' ');
        for (int j = 0; j < best; ++j) std::putchar(pc(r[(i + j) % 12]));
    }
}

int main() {
    buildCodiatonicTable();
    // Transposition lets us fix the first pitch at 0; every class has such a member.
    row[0] = 0;
    usedMask = 1;
    search(1);

    size_t aiCount[MAX_K + 1] = {};
    for (int k = MAX_K; k >= MIN_K; --k) {
        if (k > 6 && found[k].empty()) continue;
        std::printf("=== Rows codiatonic for every %d consecutive pitches", k);
        if (k < MAX_K) std::printf(" (but not %d)", k + 1);
        std::printf(" ===\n");
        for (const Row& r : found[k]) {
            printRow(r);
            printLongestStretches(r, k);
            Row ai[2];
            int n = allIntervalRotations(r, ai);
            if (n > 0) {
                ++aiCount[k];
                std::printf("  all-interval rotation:");
                for (int i = 0; i < n; ++i) { std::putchar(' '); printRow(ai[i]); }
            }
            std::putchar('\n');
        }
        std::printf("\n");
    }

    std::printf("=== Summary: rows where this is the largest stretch that qualifies ===\n");
    for (int k = MAX_K; k >= MIN_K; --k) {
        if (k > 6 && found[k].empty()) continue;
        std::printf("%d consecutive pitches: %zu row%s (%zu all-interval)\n",
                    k, found[k].size(), found[k].size() == 1 ? "" : "s", aiCount[k]);
    }
    return 0;
}
