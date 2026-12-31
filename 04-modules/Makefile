obj-m += hello_vedant.o crashme.o
KDIR ?= $(HOME)/linux

all:
	$(MAKE) -C $(KDIR) ARCH=arm64 CROSS_COMPILE=aarch64-linux- M=$(PWD) modules

clean:
	$(MAKE) -C $(KDIR) ARCH=arm64 CROSS_COMPILE=aarch64-linux- M=$(PWD) clean
