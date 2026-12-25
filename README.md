# WeOS

<p align="center">
  <strong>A modern, CutefishOS-inspired frosted-glass operating system written from scratch in <a href="https://github.com/TunaZpxv/zpxv">Zpxv (.zpx)</a>.</strong>
</p>

<p align="center">
  <img src="assets/weos-desktop.png" alt="WeOS Desktop running in QEMU UEFI" width="760"/>
</p>

---

## Highlights

- **100% Zpxv Native Kernel & Desktop:** Compiled with `zpxv --freestanding` to native `x86_64` and `arm64` UEFI PE/COFF executables (`BOOTX64.EFI` and `BOOTAA64.EFI`) — no Linux kernel, no libc.
- **CutefishOS-Inspired Frosted-Glass UI (`WeWM`):**
  - Translucent top panel with **Workspace Switcher (`1 · 2 · 3`)**, live **TR / EN language toggle**, **Light / Dark theme toggle**, and live **RTC clock**.
  - Floating bottom dock with hover lift and running-app indicator dots.
  - Rounded, shadowed windows with traffic-light controls (Close / Minimize / Maximize) and smooth dragging.
- **Bilingual Operating System (English & Turkish):** Switch between **Türkçe** and **English** instantly from the top bar, `WeSettings`, or by pressing `L`.
- **7 Built-in Apps:**
  1. `WeTerm` (Terminal with `wefetch` system info)
  2. `WeFiles` (Cutefish-style sidebar file manager)
  3. `WePad` (Notes & welcome viewer)
  4. `WeSettings` (Language, Dark/Light theme, 4 wallpapers, 6 accent colors, Reboot & Shutdown)
  5. `WeCalc` (Calculator)
  6. `WeMon` (Live System Monitor)
  7. `Penguin Dive` (Playable mini-game right inside a WeOS window!)

---

## Download Bootable ISOs

Prebuilt dual-architecture UEFI ISOs are published on the [Releases](https://github.com/TunaZpxv/WeOS/releases) page:

- **`WeOS-v0.1.0-arm64.iso`** — For Apple Silicon Macs (**UTM** / `qemu-system-aarch64`)
- **`WeOS-v0.1.0-x86_64.iso`** — For Intel/AMD PCs, **VirtualBox**, **VMware**, **QEMU x86_64**, and USB drives

---

## Running WeOS in UTM (Apple Silicon Mac)

1. Download **`WeOS-v0.1.0-arm64.iso`** from the [latest release](https://github.com/TunaZpxv/WeOS/releases/latest).
2. Open **UTM** and click **Create a New Virtual Machine**.
3. Choose **Virtualize** → **Other**.
4. Under **Boot ISO Image**, select `WeOS-v0.1.0-arm64.iso`.
5. Hardware: **1024 MB RAM**, **1–2 CPU cores**.
6. Storage: you can leave it small or skip (WeOS runs entirely from memory).
7. Click **Save** → **Play (▶)** and enjoy WeOS!

*(Press `L` anytime to toggle Turkish/English, `T` to toggle Dark/Light theme, or `1`/`2`/`3` to switch workspaces.)*

See [docs/UTM-GUIDE.md](docs/UTM-GUIDE.md) for detailed instructions.

---

## Building From Source

Prerequisites: `zpxv` compiler (`v1.0.0+`), `clang`, `lld`, `mtools`, `xorriso`.

```bash
./scripts/build_iso.sh
```

This outputs:
- `build/WeOS-v0.1.0-x86_64.iso`
- `build/WeOS-v0.1.0-arm64.iso`
- `build/SHA256SUMS.txt`

---

## License

[MIT](LICENSE)
