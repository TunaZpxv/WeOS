# Running WeOS in UTM

## Apple Silicon (M1 / M2 / M3 / M4)

1. Install [UTM](https://mac.getutm.app/).
2. Download `WeOS-v0.1.0-arm64.iso` from [GitHub Releases](https://github.com/TunaZpxv/WeOS/releases/latest).
3. In UTM, click **+ (Create a New Virtual Machine)**.
4. Select **Virtualize** → **Other**.
5. For **Boot ISO Image**, browse and select `WeOS-v0.1.0-arm64.iso`.
6. Recommended settings:
   - **Memory:** `1024 MB`
   - **CPU:** `1` or `2` cores
   - **Storage:** `1 GB` (optional; WeOS runs in RAM)
7. Check **Open VM Settings** → ensure **UEFI Boot** is enabled under **System** and **Display** is set to `virtio-ramfb`.
8. Click **Save**, then click **Run (▶)**.

## Intel / x86_64 (UTM Emulate or QEMU)

Use `WeOS-v0.1.0-x86_64.iso` with **Emulate → Other** (or `qemu-system-x86_64` with OVMF UEFI firmware).

## Keyboard Shortcuts Inside WeOS

- **`L`** — Toggle language (**Türkçe ↔ English**)
- **`T`** — Toggle theme (**Dark ↔ Light**)
- **`1` / `2` / `3`** — Switch virtual workspaces
