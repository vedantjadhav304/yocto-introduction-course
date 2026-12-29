1. Get the right source
I git cloned downstreamed version of raspberrypi/linux
for documentation i will be using - https://www.raspberrypi.com/documentation/computers/linux_kernel.html

2. Configure it for this board
in arch/arm64/configs/ when u do make bcm2711_defconfig it products .config
after that run make menuconfig to open the configuration menu 

3. Make it identifiably yours 
For this we can do menuconfig , than go to  general -> Local version (click on it) , it wil open a interface with -v8 replace that with 
-v8-yourname here i have put -v8-vedant
than press save and exit 
verify the changes with  make -s kernelrelease
it should output - 6.18.70-v8-vedant+


4. Compile / build
use make -j6 Image.gz modules dtbs for 64bit build 
 

5. Issues encountered and fixed
- Fixed typo in environment variable (`CRPSS_COMPILE` -> `CROSS_COMPILE`) and re-exported `PATH` / `ARCH` / `CROSS_COMPILE` when opening a new terminal session.
- Resolved `GCC_PLUGINS` / `mpc.h` build dependency error during compilation.
- On real hardware (Raspberry Pi 4B), the FT232R USB-UART adapter experienced USB disconnects (`Unable to read latency timer: -32`) and the SD card reader stopped detecting `/dev/mmcblk0` after removal while mounted.

6. Boot & verification (QEMU virt)
Booted the compiled `Image` directly in QEMU (`-M virt -cpu cortex-a72 -m 1024 -nographic`) and saved the serial console output to `qemu-boot.log`.

Confirmed kernel version banner:
Linux version 6.18.70-v8-vedant+ (vedant@vedantOMEN) (aarch64-linux-gcc.br_real (toolchains.bootlin.com 2026.08-1) 15.3.0, GNU ld (GNU Binutils) 2.45.1) #1 SMP PREEMPT Tue Dec 29 13:19:28 IST 2026
