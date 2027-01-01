## file boehm-rps/GNUmakefile
## SPDX-License-Identifier: LGPL-3.0-or-later
## see https://github.com/bstarynk/boehm-rps
## Author(s):
##      Basile STARYNKEVITCH, 92340 Bourg-la-Reine, France,
##                    <basile@starynkevitch.net>
##      © Copyright (C) 2026 - 2027 Basile Starynkevitch
CC = gcc #the Gnu C compiler
WC ?= wc # POSIX word counter
CARBURETTA = carburetta #parser generator from carburetta.com
INDENT ?= indent
### une fois que le logiciel fonctionne et a été débogué faire make clean
### puis make OPTIM=-O1
### once the software is debugged run make clean then make OPTIM=-O1
OPTIM ?= -Og
CFLAGS += -Wall -Wextra -Wmissing-prototypes -std=gnu17 $(OPTIM) -g
PACKAGEDLIBS= bdw-gc readline
CFLAGS += $(shell pkg-config --cflags $(PACKAGEDLIBS))
LDFLAGS += $(shell pkg-config --libs $(PACKAGEDLIBS)) 
HUMAN_HEADER= boehmrps.h
HUMAN_C_FILES = $(wildcard [a-z]*.c)
HUMAN_OBJ_FILES = $(patsubst %.c, obj/%.o, $(HUMAN_C_FILES))
ifdef NL
HUMAN_OBJ_NOLINE_FILES = $(patsubst %.c, obj/%.nl.o, $(HUMAN_C_FILES))
endif
### convention generated/_*_.c are temporary
GENERATED_C_FILES = $(wildcard generated/*.c)
.SUFFIXES: .i 
.PHONY: all clean indent wordcount
all:
	$(MAKE) _carbparse_.h
	$(MAKE) rpsboehm
ifdef NL
	$(MAKE)  _carbparse_nl_.h
	$(MAKE) nlrpsboehm
endif

clean:
	/bin/rm -vf *~ obj/*.o rpsboehm nlrpsboehm  _*_.c *.i *~ *% core* _carbpar*

wordcount: carbparse.cbrt $(HUMAN_HEADER)  $(HUMAN_C_FILES) | GNUmakefile
	@printf "#char line  width    file\n"
	@$(WC) --chars --lines --max-line-length $^ < /dev/null

indent:
	$(INDENT) -v $(HUMAN_HEADER)
	for f in $(HUMAN_C_FILES) ; do  $(INDENT) -v $$f; done

# compile a source file to an object / compile un fichier source
obj/%.o: %.c $(HUMAN_HEADER)  _carbparse_.h | GNUmakefile get-short-git.sh
	$(CC) -UBPRS_MAKOBJ $(CFLAGS) -DBPRS_SHORTGIT=\"$(shell ./get-short-git.sh $^)\" -c $< -o $@

ifdef NL
# compile a source file to an object / compile un fichier source
obj/%.nl.o: _carbparse_nl_.c $(HUMAN_HEADER)  _carbparse_nl_.h  | GNUmakefile get-short-git.sh
	$(CC) -DBPRS_NOLINE=1 -UBPRS_MAKOBJ $(CFLAGS) -DBPRS_SHORTGIT=\"$(shell ./get-short-git.sh $^)\" -c $< -o $@
endif

# compile a generated source file to an object / compile un fichier source généré
obj/_%.o: _%.c $(HUMAN_HEADER) | GNUmakefile get-short-git.sh
	$(CC) -UBPRS_MAKOBJ $(CFLAGS) -DBPRS_SHORTGIT=\"$(shell ./get-short-git.sh .)\" -c $< -o $@

# produce a preprocessed file / produit le fichier prétraité
%.i: %.c $(HUMAN_HEADER)  | GNUmakefile get-short-git.sh
	$(CC) -UBPRS_PREPRO $(CFLAGS) -DBPRS_SHORTGIT=\"$(shell ./get-short-git.sh $^)\" -C -E $< | sed 's:^#://#:g' | $(INDENT) > $@

rpsboehm: $(HUMAN_OBJ_FILES) obj/_list_.o obj/_carbparse_.o | _carbparse_.h  $(HUMAN_HEADER) GNUmakefile
	$(CC) -Wall -ULINK_RPSBOEHM -g $(OPTIM)  $^ \
               $(LDFLAGS) -rdynamic -lunistring -lm -lbacktrace -ldl -o $@
	-[ -f _list_c.c ] && /bin/mv -vf _list_.c _list_.c~

ifdef NL
nlrpsboehm:  $(HUMAN_OBJ_NOLINE_FILES) obj/_list_.nl.o obj/_carbparse_nl_.o | $(HUMAN_HEADER) _carbparse_nl_.h GNUmakefile
	$(CC) -Wall -ULINK_NLRPSBOEHM -g $(OPTIM)  $^ \
               $(LDFLAGS) -rdynamic -lunistring -lm -ldl -o $@
	-[ -f _list_c.c ] && /bin/mv -vf _list_.c _list_.c~
endif

_list_.c: GNUmakefile
	printf "const char bprs_shortgit[] = \"%s\";\n" \
            $(shell ./get-short-git.sh .) > $@
	printf "const char bprs_sourcedir[] = \"%s\";\n" $(shell realpath $$PWD) >> $@
	printf "const char* bprs_human_files[]= {\n" >> $@
	for f in $(HUMAN_C_FILES); do printf "  \"%s\",\n" $$f; done >> $@
	echo "  (const char*)0 };\n" >> $@
	printf "const char* bprs_human_md5[]= {\n" >> $@
	for f in $(HUMAN_C_FILES); do printf "  \"%s\", // %s\n" $$(md5sum $$f </dev/null); done >> $@
	echo "  (const char*)0 };\n" >> $@
	printf "const char* bprs_generated_files[]= {\n" >> $@
	for f in $(GENERATED_C_FILES); do printf "  \"%s\",\n" $$f; done >> $@
	echo "  (const char*)0 };\n" >> $@
	printf "const char* bprs_generated_md5[]= {\n" >> $@
	for f in $(GENERATED_C_FILES); do printf "  \"%s\",\n" $$(md5sum $$f</dev/null); done >> $@
	echo "  (const char*)0 };\n" >> $@

# génère l'analyseur syntaxique / emit the parsing file [carburetta.com]
_carbparse_.c _carbparse_.h: carbparse.cbrt | GNUmakefile
	$(CARBURETTA) $^  --sym-names -c _carbparse_.c -h
	cp _carbparse_.c _carbparse_.c%
	$(INDENT) _carbparse_.c
	cp _carbparse_.h _carbparse_.h%
	$(INDENT) _carbparse_.h

obj/_carbparse_.o: _carbparse_.c _carbparse_.h $(HUMAN_HEADER) | GNUmakefile get-short-git.sh
	$(CC) -UBPRS_MAKCARBOBJ $(CFLAGS) -DBPRS_SHORTGIT=\"$(shell ./get-short-git.sh .)\" -c $< -o $@

ifdef NL
# génère l'analyseur syntaxique sans #line / emit the parsing file no #line [carburetta.com]
_carbparse_nl_.c _carbparse_nl_.h : carbparse.cbrt | GNUmakefile
	$(CARBURETTA) $^ --sym-names -c  _carbparse_nl_.c -h _carbparse_nl_.h --nolinedir 
	cp _carbparse_nl_.c _carbparse_nl_.c%
	$(INDENT) _carbparse_nl_.c
	cp _carbparse_nl_.h _carbparse_nl_.h%
	$(INDENT) _carbparse_nl_.h

obj/_carbparse_nl_.o: _carbparse_nl_.c _carbparse_nl_.h $(HUMAN_HEADER) | GNUmakefile get-short-git.sh
	$(CC) -UBPRS_MAKCARBNLOBJ -DRPS_NOLINE=1 $(CFLAGS) -DBPRS_SHORTGIT=\"$(shell ./get-short-git.sh .)\" -c $< -o $@

endif


### end of file / fin du fichier boehm-rps/GNUmakefile
