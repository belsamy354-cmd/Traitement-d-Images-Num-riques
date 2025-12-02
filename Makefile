# Compilateur
CXX = clang++

# Options de compilation
CXXFLAGS = -W -Wall -std=c++11 -O2 -g -Wno-sign-compare -Wno-narrowing

# Options d’édition de lien
LDFLAGS = -lm

IMAGES=$(wildcard images/*.jpg)
IMAGES_PGM=$(IMAGES:%.jpg=%.pgm)
IMAGES_PPM=$(IMAGES:%.jpg=%.ppm)

PROGS = pbm-affiche pbm-tout-en-un pgm-tout-en-un sobel-tout-en-un \
        seuillage-tout-en-un renormalise TIN

TESTS = pbm-affiche pbm-tout-en-un pgm-tout-en-un ppm-test pgm-test \
        sobel-test seuillage-test gris-couleurs-test superpixel-test

TEST_DIR = gris-couleurs pbm pgm seuillage seuillage_double sobel superpixel ppm

all: $(TESTS) $(PROGS)

images: $(IMAGES_PGM) $(IMAGES_PPM)

# --- Tests ---
ppm-test: ppm-test.o ppm.o
	$(CXX) $^ -o $@ $(LDFLAGS)

pgm-test: pgm-test.o pgm.o
	$(CXX) $^ -o $@ $(LDFLAGS)

sobel-test: sobel-test.o sobel.o pgm.o
	$(CXX) $^ -o $@ $(LDFLAGS)

seuillage-test: seuillage-test.o seuillage.o sobel.o pgm.o
	$(CXX) $^ -o $@ $(LDFLAGS)

gris-couleurs-test: gris-couleurs-test.o ppm.o pgm.o gris-couleurs.o
	$(CXX) $^ -o $@ $(LDFLAGS)

superpixel-test: superpixel-test.o superpixel.o ppm.o pgm.o gris-couleurs.o
	$(CXX) $^ -o $@ $(LDFLAGS)

# --- Programmes ---
renormalise: renormalise.o pgm.o sobel.o seuillage.o
	$(CXX) $^ -o $@ $(LDFLAGS)

TIN: TIN.o pgm.o ppm.o sobel.o seuillage.o gris-couleurs.o superpixel.o
	$(CXX) $^ -o $@ $(LDFLAGS)

# --- Compilation des .cpp ---
%.o : %.cpp
	$(CXX) -c $< $(CXXFLAGS)

# --- Conversion d’images ---
%.ppm: %.jpg
	magick -compress None $< $@

%.pgm: %.jpg
	magick -compress None $< $@

# --- Nettoyage ---
clean:
	rm -rf *.o $(TESTS) $(PROGS) $(TEST_DIR:%=%/*.*) *.log *.aux

distclean: clean
	rm -rf $(IMAGES_PGM) $(IMAGES_PPM)

# --- Exécution des tests ---
tests: $(TESTS) images
	./pbm-affiche
	./pbm-tout-en-un
	./pgm-tout-en-un
	./pgm-test
	./sobel-test
	./seuillage-test
	./ppm-test
	./gris-couleurs-test
	./superpixel-test

# --- Dépendances ---
ppm.o: ppm.hpp
pgm.o: pgm.hpp
gris-couleurs.o: gris-couleurs.hpp
sobel.o: sobel.hpp
seuillage.o: seuillage.hpp
superpixel.o: superpixel.hpp

