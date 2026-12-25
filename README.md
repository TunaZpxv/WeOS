# WeOS 1.0

<p align="center">
  <strong>A real, usable, Mac-like Linux operating system powered by Debian 13 (Trixie), the original Cutefish 1.0 Wayland+Skia desktop, and built-in <a href="https://github.com/TunaZpxv/zpxv">Zpxv v1.0</a>.</strong>
</p>

---

## What Makes WeOS 1.0 Real & Complete?

- **Real Linux Foundation (Debian 13 Trixie):** Full hardware support, Linux 6.x kernel, `PipeWire` audio, `NetworkManager`, `APT` package manager, `sudo`, `systemd`, `zram`, GPU acceleration (`Mesa` / `Vulkan`), **Chromium** browser, and a built-in **live-to-disk installer** (`cutefish-installer`).
- **Original Cutefish 1.0 Desktop:** Real `cutefish-compositor` + `cutefish-toolkit` (C++ / Wayland / Skia), real blurred top bar, animated dock, Control Center, full-screen Launcher, File Manager, System Settings, Terminal, Text Editor, Calculator, Calendar, Clock, System Monitor, Video Player (`mpv`), Image/PDF Preview, and Display Manager (`cutefish-dm`).
- **Bilingual From Boot (Turkish & English):**
  - Choose **WeOS 1.0 - Baslat (Turkce / TR Klavye)** or **WeOS 1.0 - Start (English / US Keyboard)** directly from the GRUB boot menu.
  - Switch anytime inside the OS via `weos-lang tr` or `weos-lang en`.
- **Built-in Zpxv v1.0 Environment:**
  - `/usr/local/bin/zpxv` compiler + `/usr/share/zpxv/std` standard library (`http`, `sqlite`, `discord`, `gfx`, `os`) + `clang`, `libcurl`, `sqlite3`, `openssl`.
  - `/usr/local/bin/wefetch` — Penguin system info tool written in Zpxv!

---

## Download Real Bootable ISOs

Built automatically via GitHub Actions on native `amd64` and `arm64` runners and published on **[Releases (`v1.0.0`)](https://github.com/TunaZpxv/WeOS/releases/tag/v1.0.0)**:

- **`WeOS-1.0-arm64.iso`** (~1.7 GB) — For Apple Silicon Macs (**UTM** / QEMU ARM64)
- **`WeOS-1.0-amd64.iso`** (~1.7 GB) — For Intel/AMD PCs, **VirtualBox**, **VMware**, **QEMU x86_64**, and USB drives

---

## Running WeOS 1.0 in UTM (Apple Silicon Mac)

1. Download **`WeOS-1.0-arm64.iso`** from the [v1.0.0 Release](https://github.com/TunaZpxv/WeOS/releases/tag/v1.0.0).
2. Open **UTM** → **Create a New Virtual Machine (+)**.
3. Select **Virtualize** → **Linux**.
4. Under **Boot ISO Image**, select `WeOS-1.0-arm64.iso`.
5. Hardware: **4096 MB RAM** (2048 MB minimum), **4 CPU cores**, **20+ GB disk** (if you want to install to disk using the built-in Cutefish installer).
6. In **Display**, enable **virtio-gpu-gl-pci** (or `virtio-ramfb`) for smooth Wayland + Skia graphics.
7. Click **Save** → **Play (▶)** and choose **Turkish** or **English** at the boot menu!

Default live user: **`weos`** (passwordless `sudo`, automatic desktop login).

## License

[MIT](LICENSE)
