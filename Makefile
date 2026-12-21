# Uses the native toolchain under $(PALM) if present, else tools on PATH
# (e.g. inside the Docker image from ./build.sh).
PALM    ?= $(HOME)/opt/palm
BIN     := $(if $(wildcard $(PALM)/bin/m68k-palmos-gcc),$(PALM)/bin/,)

CC      = $(BIN)m68k-palmos-gcc
PILRC   = $(BIN)pilrc
BUILDPRC = $(BIN)build-prc
CFLAGS  = -palmos4 -O2 -Wall -Isdk/sony -Isdk/sony/System -Isdk/sony/Libraries
APP     = WorkLog
CREATOR = WkJn
HEADERS = resources.h constants.h globals.h helpers.h day.h month.h database.h editor.h calendar.h beam.h prefs.h clie.h sonytraps.h
OBJS    = worklog.o globals.o helpers.o day.o month.o database.o editor.o calendar.o beam.o prefs.o clie.o

all: $(APP).prc

worklog: $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(OBJS): $(HEADERS)

res/stamp: worklog.rcp resources.h
	mkdir -p res
	$(PILRC) -q worklog.rcp res
	touch $@

$(APP).prc: worklog res/stamp
	$(BUILDPRC) -o $@ -n $(APP) -c $(CREATOR) worklog res/*.bin

SONY_TRAP_HEADERS = sdk/sony/Libraries/SonyHRLib.h sdk/sony/Libraries/SonySilkLib.h

sonytraps.h: $(SONY_TRAP_HEADERS) tools/gen_sony_traps.pl
	perl tools/gen_sony_traps.pl $(SONY_TRAP_HEADERS) > $@

clean:
	rm -rf *.o worklog res $(APP).prc

.PHONY: all clean
