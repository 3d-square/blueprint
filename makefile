INC=-I$(RAYLIB_INCLUDE) -I./include/
LIBS= -lraylib -lGL -lm -pthread -ldl -lcutils
LPATH=-L$(HOME)/cutils/bin/ -L.
RPATH=-Wl,-rpath,$(HOME)/cutils/bin/
CFLAGS=-Wall -Wextra -Wfatal-errors
DEFS=
SRCS=src/main.c src/utilities.c src/ui.c
INCS=include/application.h include/utilities.h

all: designer

designer: $(SRCS) $(INCS)
	gcc $(CFLAGS) $(INC) $(LPATH) $(DEFS) $(RPATH) $(SRCS) -o designer $(LIBS)

clean:
	rm designer
