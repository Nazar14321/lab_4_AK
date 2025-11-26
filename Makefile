obj-m := hello1.o hello2.o

ccflags-y := -I$(PWD)/inc

KDIR ?= $(HOME)/Desktop/AK_Proc/lab3/repos/linux-stable
PWD  := $(shell pwd)
default:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- modules

clean:
	$(MAKE) -C $(KDIR) M=$(PWD) ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf- clean
