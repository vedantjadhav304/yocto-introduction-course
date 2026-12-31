# Lecture 04 — Linux Kernel Modules Answers

**Author:** Vedant Jadhav
**Kernel:** 6.18.70-v8-vedant+ (arm64)

### Q1. Why did insmod /root/provided.ko fail even though provided.ko is an ARM64 module?
- insmod error: insmod: can't insert '/root/provided.ko': invalid module format
- dmesg reason: module provided: .gnu.linkonce.this_module section size must match the kernel's built struct module size at run time
- Explanation: Kernel modules have no stable binary ABI across different kernel builds or configs. The struct module embedded in provided.ko had a different size/layout than 6.18.70-v8-vedant+ expects, so the kernel rejected it before running its init function.

### Q2. What is the difference between insmod and modprobe?
- insmod takes a literal path to a .ko file (e.g., insmod /root/crashme.ko) and does not resolve dependencies.
- modprobe takes a module name (e.g., modprobe hello_vedant name=Vedant), looks it up in /lib/modules/$(uname -r)/modules.dep (built by depmod), loads dependencies first, and accepts parameters.

### Q3. Why did dmesg print "loading out-of-tree module taints kernel" for hello_vedant.ko?
Because hello_vedant.ko was built outside the main kernel tree (M=/home/vedant/l4/04-modules). The kernel sets the O (OOT_MODULE) taint flag (visible as hello_vedant(O) and Tainted: G O).

### Q4. Where is the name module parameter exposed at runtime in sysfs?
At /sys/module/hello_vedant/parameters/name. Reading it returned Vedant because rcS ran modprobe hello_vedant name=Vedant and the parameter mode was 0644.

### Q5. In the crashme.ko oops, what exact instruction caused the fault and what did the registers hold?
- Fault: Write to virtual address 0x0000000000000000 (WnR = 1, FSC = 0x06: level 2 translation fault)
- Location: crashme_init+0x28/0xff8 [crashme]
- Instruction: b9000001 (str w1, [x0])
- Registers: x0 = 0x0000000000000000 (NULL pointer), x1 = 0x000000000000002a (42)
- crashme(O+): O = out-of-tree, + = fault happened while the module was loading/initializing.

### Q6. Why did the QEMU shell stay alive after the crashme.ko oops instead of a full kernel panic?
Because the NULL dereference happened in process context (PID: 63 Comm: insmod), not in interrupt context or PID 1. The kernel killed only the insmod task (Segmentation fault) and returned control to the ~ # shell.
