# --- Target & Toolchain Configurations ---
CHIP         := 18F4580
CC           := xc8
TARGET       := pic${CHIP}
FLASH_REGION := 0-3000

# --- Directory Structures ---
SRC_DIRS     := src/bsp src/services src/core
INC_DIRS     := include/bsp include/core

# --- Include Flags ---
# Resolves both local header subfolders and the system's global toolchain path
SYS_INCLUDE  := /opt/microchip/xc8/v1.36/include/
INCLUDE_FLAGS:= -I${SYS_INCLUDE} $(addprefix -I,${INC_DIRS})

# --- Source and Object Code Mapping ---
SRCS         := $(foreach dir,$(SRC_DIRS),$(wildcard $(dir)/*.c))
INCS         := $(foreach dir,$(INC_DIRS),$(wildcard $(dir)/*.h))
# Maps C source blocks directly to XC8 intermediate object p1 chunks
OBJS         := $(SRCS:.c=.p1)

# --- Compiler Optimisation and Diagnostic Flags ---
MIN_CFLAGS   := --chip=${CHIP} ${INCLUDE_FLAGS} --ROM=${FLASH_REGION}
MSG_CFLAGS   := -Q
OPT_CFLAGS   := --opt=all
OUT_CFLAGS   := --asmlist --summary=psect,mem -M${TARGET}.map
EXTRA_CFLAGS += ${MSG_CFLAGS} ${OPT_CFLAGS} ${OUT_CFLAGS}
CFLAGS       := ${MIN_CFLAGS} ${EXTRA_CFLAGS}

# --- Core Build System Targets ---
.PHONY: all clean xclean

all: ${TARGET}.hex

# Links all mapped intermediate object p1 pieces into the Intel Hex flash image
${TARGET}.hex: ${OBJS}
	${CC} ${CFLAGS} -intel $^ -o$@
	${MAKE} xclean

# Compiles nested source scripts into their respective subdirectory objects
src/%.p1: src/%.c ${INCS}
	${CC} ${CFLAGS} --pass1 $< -O$@

# --- Internal Housekeeping & Cleaning ---
xclean:
	rm -f *.rlf src/bsp/*.rlf src/services/*.rlf src/core/*.rlf

clean: xclean
	rm -f ${TARGET}.hex ${TARGET}.map ${OBJS}
	rm -f src/bsp/*.p1 src/services/*.p1 src/core/*.p1
	rm -f src/bsp/*.d src/services/*.d src/core/*.d
	rm -f src/bsp/*.pre src/services/*.pre src/core/*.pre

