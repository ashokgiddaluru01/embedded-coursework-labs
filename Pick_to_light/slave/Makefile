# --- Target & Toolchain Configurations ---
CHIP         := 18F4580
CC           := xc8
TARGET       := pic${CHIP}
FLASH_REGION := 0-3000

# --- Directory Structures ---
SRC_DIRS     := src/bsp src/services src/core
INC_DIRS     := include/bsp include/core

# --- Include Flags ---
# Resolves local header paths and anchors the legacy XC8 system directory
SYS_INCLUDE  := /opt/microchip/xc8/v1.36/include/
INCLUDE_FLAGS:= -I${SYS_INCLUDE} $(addprefix -I,${INC_DIRS})

# --- Source and Object Code Mapping ---
SRCS         := $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
INCS         := $(foreach dir,$(INC_DIRS),$(wildcard $(dir)/*.h))
# Maps implementation code targets to individual XC8 object modules
OBJS         := $(SRCS:.c=.p1)

# --- Compiler Optimisation and Diagnostic Arrays ---
MIN_CFLAGS   := --chip=${CHIP} ${INCLUDE_FLAGS} --ROM=${FLASH_REGION}
MSG_CFLAGS   := -Q
OPT_CFLAGS   := --opt=all
OUT_CFLAGS   := --asmlist --summary=psect,mem -M${TARGET}.map
EXTRA_CFLAGS += ${MSG_CFLAGS} ${OPT_CFLAGS} ${OUT_CFLAGS}
CFLAGS       := ${MIN_CFLAGS} ${EXTRA_CFLAGS}

# --- Core Build System Targets ---
.PHONY: all clean xclean

all: ${TARGET}.hex

# Links all mapped intermediate object files into the Slave firmware hex file
${TARGET}.hex: ${OBJS}
	${CC} ${CFLAGS} -intel $^ -o$@
	${MAKE} xclean

# Compilation rule tracking subfolder source scripts to localized object positions
src/%.p1: src/%.c ${INCS}
	${CC} ${CFLAGS} --pass1 $< -O$@

# --- Housekeeping & Memory Sweeps ---
xclean:
	rm -f *.rlf src/bsp/*.rlf src/services/*.rlf src/core/*.rlf

clean: xclean
	rm -f ${TARGET}.hex ${TARGET}.map ${OBJS}
	rm -f src/bsp/*.p1 src/services/*.p1 src/core/*.p1
	rm -f src/bsp/*.d src/services/*.d src/core/*.d
	rm -f src/bsp/*.pre src/services/*.pre src/core/*.pre

