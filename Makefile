CXX      ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall
LATEX    ?= tectonic

.PHONY: all run pdf clean

all: codiatonic codiatonic-note.pdf

codiatonic: codiatonic.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Write the full listing of rows to out.txt.
run: out.txt

out.txt: codiatonic
	./codiatonic > $@

pdf: codiatonic-note.pdf

# Run twice for pdflatex so references resolve; tectonic reruns by itself.
codiatonic-note.pdf: codiatonic-note.tex
ifeq ($(LATEX),tectonic)
	tectonic $<
else
	$(LATEX) $< && $(LATEX) $<
endif

clean:
	rm -f codiatonic out.txt *.aux *.log *.out *.toc *.fls *.fdb_latexmk *.synctex.gz
