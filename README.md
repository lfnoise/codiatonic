# codiatonic

Finds every twelve-tone row whose consecutive pitches stay inside a diatonic scale.

A set of pitches is **codiatonic** if all of them fit in one diatonic (major-scale) collection. A row is **k-codiatonic** if every stretch of k consecutive pitches is codiatonic. The program finds all k-codiatonic rows for k = 3 and up, with each row counted once:

- **Wrap-around.** Rows are treated as loops, so stretches also run from the end of the row back to the start.
- **Equivalence.** Rows related by transposition, inversion, retrograde or rotation, in any combination, count as one row. Each is printed in its smallest form, starting on 0.

Pitch classes are written `0`–`9`, `T` (10) and `E` (11), so `0123456789TE` is the chromatic scale.

## Results

| k | Rows that are k-codiatonic | Rows whose largest k is this | All-interval among them |
| --- | --- | --- | --- |
| 7 | 1 | 1 | 0 |
| 6 | 15 | 14 | 0 |
| 5 | 263 | 248 | 0 |
| 4 | 3,065 | 2,802 | 0 |
| 3 | 103,948 | 100,883 | 79 |

The only 7-codiatonic row is the cycle of fourths, `05T3816E4927`. No all-interval row is 4-codiatonic when the row is treated as a loop.

The note [`codiatonic-note.pdf`](codiatonic-note.pdf) covers the definitions, method and results, and explains the all-interval result. Its LaTeX source is [`codiatonic-note.tex`](codiatonic-note.tex), and [`Codiatonic Twelve-Tone Rows.md`](Codiatonic%20Twelve-Tone%20Rows.md) is a Markdown copy.

## Build and run

```sh
make          # build the program and the PDF note
make run      # run the search, writing out.txt
make clean    # remove the program, out.txt and LaTeX build files
```

Any C++17 compiler works. The full search takes under a second and writes about 4 MB.

## Output

Rows are grouped by the largest k they reach, with a summary of the counts at the end:

```
=== Rows codiatonic for every 6 consecutive pitches (but not 7) ===
02496E1385T7  longest 7: 496E138 6E1385T 1385T70 385T702 5T70249 702496E
01365E84T297  longest 6: 1365E8 4T2970  all-interval rotation: 095E3T812476 04E9235871T6
```

- **`longest N:`** gives the length of the row's longest codiatonic stretch and lists every stretch of that length, including ones that wrap around. It's left out when N equals the group's k.
- **`all-interval rotation:`** lists the starting points that make the row an all-interval row, with 11 distinct successive intervals, transposed to begin on 0.

## Rebuilding the note

```sh
make pdf                    # uses tectonic
make pdf LATEX=pdflatex     # or pdflatex, run twice so references resolve
```

`make clean` leaves the PDF in place, since it's part of the repository.

## License

MIT. See [`LICENSE`](LICENSE).
