TARGET = SCPPIXEL
OBJS = src/main.o
CFLAGS = -O2 -G0 -Wall -Wextra
LIBS = -lpspgu -lpspgum -lpspdisplay -lpspge -lpspctrl -lpspkernel
EXTRA_TARGETS = EBOOT.PBP
PSP_EBOOT_TITLE = SCP: Pixel Breach
PSPSDK = $(shell psp-config --pspsdk-path)
include $(PSPSDK)/lib/build.mak
