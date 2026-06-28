# --- Target & Toolchain Configurations ---
CHIP         := 18F4580
CC           := xc8
PROG         := /usr/share/tinybldlin/tinybldlin.py
PORT         := /dev/ttyUSB0
AR           := libr
TARGET       := pic${CHIP}
FLASH_REGION := 0-3000

# --- Directory Structures ---
SRC_DIRS     := src/bsp src/services src/core
INC_DIRS     := include/bsp include/services include/core

# --- Include Flags ---
# Includes local structure paths alongside the system's global toolchain path
SYS_INCLUDE  := /opt/microchip/xc8/v1.36/include/
INCLUDE_FLAGS:= -I${SYS_INCLUDE} $(addprefix -I,${INC_DIRS})

# --- Source and Object Code Mapping ---
SRCS         := $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
INCS         := $(foreach dir,$(INC_DIRS),$(wildcard $(dir)/*.h))
# XC8 intermediate compilation object modules
OBJS         := $(SRCS:.c=.p1)

# --- Compiler Optimisation and Flag Arrays ---
MIN_CFLAGS   := --chip=${CHIP} ${INCLUDE_FLAGS} --ROM=${FLASH_REGION}
MSG_CFLAGS   := -Q
OPT_CFLAGS   := --opt=all
OUT_CFLAGS   := --asmlist --summary=psect,mem -M${TARGET}.map
EXTRA_CFLAGS += ${MSG_CFLAGS} ${OPT_CFLAGS} ${OUT_CFLAGS}
CFLAGS       := ${MIN_CFLAGS} ${EXTRA_CFLAGS}

# --- Core Targets ---
.PHONY: all clean xclean burn package

all: ${TARGET}.hex

# Links all mapped intermediate object p1 modules into Intel Hex format
${TARGET}.hex: ${OBJS}
	${CC} ${CFLAGS} -intel $^ -o$@
	${MAKE} xclean

# Compilation rule mapping recursive C targets to individual XC8 object parts
src/%.p1: src/%.c ${INCS}
	${CC} ${CFLAGS} --pass1 $< -O$@

# --- Deployment and Flash Routines ---
burn: ${TARGET}.hex
	${PROG} --port ${PORT} --file $^

# --- Purely Structural Housekeeping ---
xclean:
	rm -f *.rlf src/bsp/*.rlf src/services/*.rlf src/core/*.rlf

clean: xclean
	rm -f ${TARGET}.hex ${TARGET}.map ${OBJS}
	rm -f src/bsp/*.p1 src/services/*.p1 src/core/*.p1
	rm -f src/bsp/*.d src/services/*.d src/core/*.d
	rm -f src/bsp/*.pre src/services/*.pre src/core/*.pre

package: Makefile ${SRCS} ${INCS}
	tar -zcvf project.tgz $^

