INC=-I$(RAYLIB_INCLUDE) -I./include/
LIBS= -lraylib -lGL -lm -pthread -ldl -lcutils
LPATH=-L$(HOME)/cutils/bin/ -L.
RPATH=-Wl,-rpath,$(HOME)/cutils/bin/
CFLAGS=-Wall -Wextra -Wfatal-errors
DEFS=
SRCS=src/main.c src/flow.c src/utils.c src/panel.c src/globals.c src/prints.c src/ui.c src/directory_info.c src/filewin.c
LANG_SRCS=src/language/parser.c src/language/lang.c src/language/interpreter.c src/language/lexer.c

all: ctrlf

ctrlf: $(SRCS)
	gcc $(CFLAGS) $(INC) $(LPATH) $(DEFS) $(RPATH) $(SRCS) -o ctrlf $(LIBS)

clean:
	rm ctrlf
