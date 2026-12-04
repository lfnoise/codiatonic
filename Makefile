CXX      ?= c++
CXXFLAGS ?= -std=c++17 -O2 -Wall
LATEX    ?= tectonic

.PHONY: all run pdf clean

all: codiatonic anticodiatonic codiatonic-note.pdf

codiatonic: codiatonic.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

anticodiatonic: anticodiatonic.cpp
	$(CXX) $(CXXFLAGS) -o $@ $<

# Write the listings of rows to out.txt and anti.txt.
run: out.txt anti.txt

out.txt: codiatonic
	./codiatonic > $@

anti.txt: anticodiatonic
	./anticodiatonic > $@

pdf: codiatonic-note.pdf

# Run twice for pdflatex so references resolve; tectonic reruns by itself.
codiatonic-note.pdf: codiatonic-note.tex
ifeq ($(LATEX),tectonic)
	tectonic $<
else
	$(LATEX) $< && $(LATEX) $<
endif

clean:
	rm -f codiatonic anticodiatonic out.txt anti.txt *.aux *.log *.out *.toc *.fls *.fdb_latexmk *.synctex.gz
