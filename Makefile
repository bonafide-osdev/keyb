MODULE_NAME = keyb
C_CODE = main.c
ASM_CODE = 
CLEAN = 
ALL_TARGETS =

all: $(MODULE_NAME).bin

USER_BIN_FILE = $(MODULE_NAME)
INSTALL_BINS = $(MODULE_NAME).bin

include $(BUILD_HELPERS)/Makefile.common
include $(BUILD_HELPERS)/Makefile.user
