# Codiatonic Twelve-Tone Rows

Nov 30, 2026 · @James McCartney

Up to transposition, inversion, retrograde and rotation, 103,948 twelve-tone rows have every 3 consecutive pitches inside one diatonic scale. The count falls to 3,065 for every 4, 263 for every 5, 15 for every 6, and 1 for every 7: the cycle of fourths. Of the 79 all-interval rows among them, none survives at length 4, though a few do when read as open rather than looped rows. In the opposite direction, only two rows avoid codiatonic stretches of 3 entirely, and 4,243 more avoid them at length 4. All figures come from an exhaustive computer search.

## Definitions

- **Notation.** Pitch classes are written 0–9, T (10) and E (11), so `0123456789TE` is the chromatic scale.
- **Codiatonic.** A set of pitch classes is codiatonic if it lies inside one of the 12 diatonic (major-scale) collections. Every pair of pitches is codiatonic, since the diatonic scale contains every interval.
- **k-codiatonic row.** A row is k-codiatonic if every stretch of k consecutive pitches is codiatonic. Stretches wrap around from the last pitch to the first, so the row is treated as a loop.
- **Equivalence.** Rows related by transposition, inversion, retrograde or rotation, in any combination, are counted as one row. These operations form a group of up to 576 transformations. Each row is printed in its lexicographically smallest form, which always begins with 0.

Wrapping is what makes rotation a sensible equivalence: without it, rotating a row could change whether it qualifies. A k-codiatonic row is also j-codiatonic for every j < k, so each row is assigned to the largest k it reaches.

## Method

A C++ program enumerates every row beginning with 0, which reaches every row since transposition can always bring a row to start on 0. It abandons a partial row as soon as three adjacent pitches fail to be codiatonic. Each complete row is then tested on all of its wrapped stretches to find the largest k it reaches. It is kept only if it is the smallest of the 576 transformed versions of itself. The full search takes under one second.

Codiatonicity is a lookup in a table of all 4,096 pitch-class sets, built once by testing each set against the 12 diatonic collections.

## Results

The number of rows drops more than tenfold with each added note, from 103,948 at length 3 to a single row at length 7.

| k | Rows that are k-codiatonic | Rows whose largest k is this | All-interval among them |
| --- | --- | --- | --- |
| 7 | 1 | 1 | 0 |
| 6 | 15 | 14 | 0 |
| 5 | 263 | 248 | 0 |
| 4 | 3,065 | 2,802 | 0 |
| 3 | 103,948 | 100,883 | 79 |

The only 7-codiatonic row is the cycle of fourths, `05T3816E4927`: any seven consecutive fourths form a diatonic scale. No row reaches 8, since a diatonic scale has only seven notes. A typical 6-codiatonic row is `02496E1385T7`.

The condition is strict because it applies to every stretch. All but 12 rows contain some codiatonic stretch longer than their k: 39,076 of the 103,948 contain a full seven-note diatonic stretch somewhere.

## All-interval rows

No all-interval row is 4-codiatonic as a loop; 79 rows are 3-codiatonic. A row counts as all-interval if some rotation of it has 11 distinct successive intervals. The interval from the last note back to the first is then always a tritone, because 1 + 2 + … + 11 = 66 ≡ 6 (mod 12). So a looped all-interval row contains exactly two tritone steps.

Read as open rows, the 3,856 all-interval rows that begin on 0 (here not reduced by equivalence) do better: 16 are 4-codiatonic and none is 5-codiatonic. For example, `01738T254E96` has intervals 1 6 8 5 2 4 3 11 7 10 9, and only its wrapped stretch `9 6 0 1` fails.

Why closing the loop is fatal, in outline:

1. Multiplying by 7 maps pitch classes onto the circle of fifths. A diatonic collection is then any 7 adjacent positions, so a set is codiatonic exactly when it spans at most 6 fifths.
2. A tritone spans exactly 6 fifths. Any stretch containing one must keep every other note on one side of it; only two diatonic collections contain a given tritone.
3. For 4-note stretches, this forces the intervals into and out of each tritone to come both from {1, 3, 5, 8, 10} or both from {2, 4, 7, 9, 11}. The same holds for the two-interval sums on either side. Applied to both tritones, this leaves 4 of the 3,856 rows.
4. Those 4 fail elsewhere. In `01T29E547386` the fifths-steps run −5 +3 +4 +1 +2 +6 +5 −3 −4 −1 −2 +6, and the run +3 +4 +1 spans 8 fifths, so `T 2 9 E` is not codiatonic.

Steps 1 to 3 explain most of the effect. The final elimination rests on the exhaustive check; a short proof remains open.

## Anticodiatonic rows

The opposite question asks for rows that avoid diatonic scales: rows in which *no* stretch of k consecutive pitches is codiatonic. A second program, `anticodiatonic.cpp`, answers it with the same loop and equivalence conventions. If no stretch of k is codiatonic, no longer stretch can be, since it contains one of length k. So each row is assigned to the *shortest* k at which it has no codiatonic stretch. Lengths run from 3, the first that can fail, to 7: no stretch of 8 different pitches fits in a seven-note scale, so every row qualifies at 8.

| k | Rows where k is the shortest length with no codiatonic stretch |
| --- | --- |
| 3 | 2 |
| 4 | 4,243 |
| 5 | 118,770 |
| 6 | 337,467 |
| 7 | 260,421 |

Only two rows have no codiatonic stretch of 3: the chromatic scale `0123456789TE` and `0123E7T69584`. Only three trichord types fail to fit a diatonic scale: the chromatic cluster (012), a semitone plus a major third (014), and the augmented triad (048). Every three adjacent pitches in these two rows form one of them.

The rows in none of the groups are exactly those with a complete diatonic scale as 7 consecutive pitches. Such a stretch makes every shorter stretch inside it codiatonic, so the row fails at every length from 3 to 7. Conversely, a row whose 7-stretches are all non-diatonic falls into the group for 7 or a shorter length.

The search is pruned on 7-stretches: a partial row is abandoned once seven adjacent pitches form a diatonic scale. It takes about four seconds.

## Related work

A web search found no prior enumeration of this kind; journal literature is poorly indexed, so this needs checking. The nearest work:

- Robert Morris's BIP function lists the set-classes of a row's overlapping segments; k-codiatonicity is a filter on those segments. [Elementary Twelve-Tone Theory](https://ecmc.rochester.edu/rdm/pdflib/el.12ttth.pdf)
- The 576-element group of transposition, inversion, retrograde and rotation appears in [Symmetry in Musical 12-Tone Rows](https://lbj.utexas.edu/sites/default/files/file/faculty/Symmetry%20in%20Musical%2012-Tone%20Rows.pdf).
- All-interval rows were classified by Morris and Starr, "The Structure of All-Interval Series" (*Journal of Music Theory* 18/2, 1974). The 3,856 rows beginning on 0 found here match the published count. [Wikipedia](https://en.wikipedia.org/wiki/All-interval_twelve-tone_row), [The Hitchhiker's Guide to the All-Interval 12-Tone Rows](https://arxiv.org/pdf/2006.05007)
- All-trichord rows apply the same every-stretch idea to a different property. [Open Music Theory: Row Properties](https://viva.pressbooks.pub/openmusictheory/chapter/row-properties/)
- Diatonic segments in rows by Berg, Krenek and Dallapiccola are discussed piece by piece, not enumerated.

These sources were located by search and not read in full.

## Reproducing

Each program is a single file, `codiatonic.cpp` or `anticodiatonic.cpp`. Build one with `clang++ -std=c++17 -O2 -o codiatonic codiatonic.cpp`. `codiatonic` prints every row grouped by k, its longest codiatonic stretches, any all-interval rotations, and a summary. `anticodiatonic` prints every row grouped by the shortest k with no codiatonic stretch, and a summary.
