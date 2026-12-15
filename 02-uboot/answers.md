# Assignment 02 — U-Boot Build from Source (Raspberry Pi 4)

**Target Hardware:** Raspberry Pi 4 Model B (`BCM2711`)  
**U-Boot Release:** `v2024.10`  
**Verification Method:** Physical SD card preparation + QEMU `raspi4b` (`qemu-system-aarch64`) serial console boot

---

## 🛠️ Part 1 — Build the Binaries

### Task 1.1 — Clone the Source
**Question:** *What is the trade-off between a full clone and a shallow, single-branch clone? When would each matter?*

* **Shallow, single-branch clone (`git clone --depth=1 --branch v2024.10 ...`):**
  * **Pros:** Downloads only the snapshot of a single tag/commit without the multi-year commit history or other branches. It is dramatically faster and uses a fraction of the disk space and bandwidth.
  * **Cons:** No commit history (`git log`), cannot run `git bisect` to track down regressions, cannot switch to older/newer tags without unshallowing, and cannot easily generate upstream patch series against `master`.
  * **When it matters:** Ideal for CI/CD pipelines, automated Yocto/Buildroot fetches, or building a known stable release (`v2024.10`) cleanly.
* **Full clone (`git clone https://source.denx.de/u-boot/u-boot.git`):**
  * **Pros:** Downloads the entire commit graph, all tags, and all branches. Enables `git log`, `git blame`, `git bisect`, cherry-picking fixes across versions, and submitting patches upstream.
  * **Cons:** Takes significantly longer to clone and consumes far more local storage.
  * **When it matters:** Essential when actively developing board support, debugging regressions between releases, or backporting drivers.

---

### Task 1.2 & 1.3 — Identify Board Architecture, `defconfig`, and Toolchain
From `doc/board/broadcom/raspberrypi.rst` and `doc/build/gcc.rst`:
* **Architecture:** 64-bit ARM (`arm64` / AArch64)
* **`defconfig` name:** `rpi_arm64_defconfig`
* **Cross-compiler toolchain:** ARM64 cross-toolchain (`gcc-aarch64-linux-gnu`), using prefix `aarch64-linux-gnu-`

---

### Task 1.4, 1.5 & 1.6 — Configure, Build, and Collect Outputs

Commands executed:
```bash
export ARCH=arm64
export CROSS_COMPILE=aarch64-linux-gnu-
make O=build rpi_arm64_defconfig
make O=build -j$(nproc)
