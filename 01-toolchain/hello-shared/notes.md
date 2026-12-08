# Homework Notes — Cross-Compiled C Application and Shared Library

## 1. Toolchain & Build Environment
* **Host OS / Architecture:** Ubuntu Linux (`x86_64`)
* **Cross-Toolchain:** Bootlin `aarch64--glibc--stable-2026.08-1` (GCC 15.3.0)
* **Toolchain Prefix:** `CROSS_COMPILE=aarch64-linux-`
* **Target Architecture:** 64-bit ARM Linux (`ARM aarch64`)

---

## 2. Reproducible Build & Host-Side Verification Commands
Run the following commands in order from the `hello-shared/` project directory in Bash:

```bash
export PATH="$HOME/l1/aarch64--glibc--stable-2026.08-1/bin:$PATH"
export CROSS_COMPILE=aarch64-linux-

make clean
make

file hello libmessage.so

aarch64-linux-readelf -d hello
aarch64-linux-readelf -s hello | grep print_message
aarch64-linux-readelf -s libmessage.so | grep -E "print_message|puts|printf"
