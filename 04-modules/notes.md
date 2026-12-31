# Lecture 04 — Linux Kernel Modules Notes

**Author:** Vedant Jadhav
**Target Kernel:** 6.18.70-v8-vedant+ (#1 SMP PREEMPT, arm64)
**Toolchain:** Bootlin aarch64--glibc--stable-2026.08-1 (aarch64-linux-gcc 15.3.0)
**Host / Runtime:** WSL2 (Ubuntu) + QEMU virt (cortex-a72, 1024 MB RAM, -nic none, rdinit=/sbin/init)

## Checkpoint 0 — Kernel & Initramfs Boot
- Rebuilt ~/linux using Lecture 03 defconfig, olddefconfig, Image, and modules.
- Installed kernel modules to ~/work/rootfs/lib/modules/6.18.70-v8-vedant+/ with DEPMOD.
- Packed rootfs with ./mkrootfs.sh -> /home/vedant/work/rootfs.cpio.gz (24 MB, BusyBox 1.37.0).
- Boot verification: uname -r returned 6.18.70-v8-vedant+.
- QEMU flags note: Added -nic none (to skip missing efi-virtio.rom) and rdinit=/sbin/init.

## Checkpoint 1 — modinfo provided.ko
- Inspected ~/l4/provided/provided.ko on the host before loading (parm: name:who to greet (charp)).

## Checkpoint 2 — Loading provided.ko (ABI Mismatch)
- insmod output:
    insmod: can't insert '/root/provided.ko': invalid module format
- dmesg rejection reason:
    [   31.222446] module provided: .gnu.linkonce.this_module section size must match the kernel's built struct module size at run time
    [   31.228247] module provided: .gnu.linkonce.this_module section size must match the kernel's built struct module size at run time

## Checkpoint 3 — Building hello_vedant.ko
- Source: ~/l4/04-modules/hello_vedant.c (module_param(name, charp, 0644))
- Build: Out-of-tree kbuild Makefile against ~/linux with ARCH=arm64 CROSS_COMPILE=aarch64-linux-
- SHA-256: dea5a7bd10032558b18d52afea2390ce5457901f868d71989390c0c86c87e514  hello_vedant.ko
- vermagic: 6.18.70-v8-vedant+ SMP preempt mod_unload modversions aarch64

## Checkpoint 4 — Install, Autoload, Parameters & Unload
- Installed hello_vedant.ko into ~/work/rootfs/lib/modules/6.18.70-v8-vedant+/ via modules_install.
- Added to ~/work/rootfs/etc/init.d/rcS: modprobe hello_vedant name=Vedant
- dmesg | grep hello_vedant:
    [    4.719682] hello_vedant: loading out-of-tree module taints kernel.
    [    4.730618] hello_vedant: Hello, Vedant!
- lsmod:
    hello_vedant           12288  0
- cat /sys/module/hello_vedant/parameters/name:
    Vedant
- After rmmod hello_vedant:
    [  386.716021] hello_vedant: Goodbye, Vedant!

## Checkpoint 5 — Intentional Kernel Oops (crashme.ko)
- Built crashme.ko to dereference NULL (*bad_ptr = 42;) in crashme_init().
- Fault: Unable to handle kernel NULL pointer dereference at virtual address 0000000000000000
- Internal error: Oops: 0000000096000046 [#1]  SMP
- ESR = 0x0000000096000046 (WnR = 1 write abort, FSC = 0x06: level 2 translation fault)
- Modules linked in: crashme(O+) hello_vedant(O)
- CPU: 0 UID: 0 PID: 63 Comm: insmod Tainted: G           O        6.18.70-v8-vedant+ #1 PREEMPT
- pc : crashme_init+0x28/0xff8 [crashme], lr : crashme_init+0x20/0xff8 [crashme]
- x0 = 0000000000000000 (NULL), x1 = 000000000000002a (42)
- Code: 910003fd 94000007 d2800000 52800541 (b9000001)  [str w1, [x0]]
- Result: insmod (PID 63) killed with Segmentation fault; shell stayed alive.
