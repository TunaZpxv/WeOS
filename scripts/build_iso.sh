#!/usr/bin/env bash
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
ZPXV="/Users/tunasia/.gemini/antigravity/scratch/zpxv/compiler/target/release/zpxv"
LLD_LINK="/opt/homebrew/opt/lld/bin/lld-link"
BUILD="$ROOT/build"
mkdir -p "$BUILD"

build_arch() {
    local arch="$1"       # x86_64 or aarch64
    local out_name="$2"   # WeOS-v0.1.0-x86_64.iso or arm64
    local efi_name="$3"   # BOOTX64.EFI or BOOTAA64.EFI
    local target="${arch}-unknown-windows"
    local extra_cflags=""
    if [ "$arch" = "x86_64" ]; then
        extra_cflags="-mno-red-zone"
    fi

    echo "==> Building WeOS for ${arch}..."
    "$ZPXV" build "$ROOT/kernel/weos_kernel.zpx" \
        --freestanding --target "$target" --emit-obj \
        -o "$BUILD/kernel_${arch}.obj"

    clang --target="$target" -std=c11 -ffreestanding -fno-stack-protector $extra_cflags -O2 \
        -c "$ROOT/boot/uefi_shim.c" -o "$BUILD/shim_${arch}.obj"

    clang --target="$target" -std=c11 -ffreestanding -fno-stack-protector $extra_cflags -O2 \
        -c "$ROOT/boot/weos_assets.c" -o "$BUILD/assets_${arch}.obj"

    "$LLD_LINK" /subsystem:efi_application /entry:efi_main \
        /out:"$BUILD/${efi_name}" \
        "$BUILD/shim_${arch}.obj" "$BUILD/assets_${arch}.obj" "$BUILD/kernel_${arch}.obj"

    # Build FAT16/FAT32 EFI System Partition image
    local esp="$BUILD/esp_${arch}.img"
    local iso_dir="$BUILD/iso_${arch}"
    rm -rf "$esp" "$iso_dir"
    mkdir -p "$iso_dir/EFI/BOOT"
    cp "$BUILD/${efi_name}" "$iso_dir/EFI/BOOT/${efi_name}"

    dd if=/dev/zero of="$esp" bs=1m count=8 2>/dev/null
    mformat -i "$esp" ::
    mmd -i "$esp" ::/EFI
    mmd -i "$esp" ::/EFI/BOOT
    mcopy -i "$esp" "$BUILD/${efi_name}" "::/EFI/BOOT/${efi_name}"
    cp "$esp" "$iso_dir/esp.img"

    # Build bootable UEFI ISO via xorriso (standard EFI System Partition + El Torito 0xEF)
    xorriso -as mkisofs \
        -iso-level 3 \
        -full-iso9660-filenames \
        -volid "WEOS_${arch}" \
        -e esp.img \
        -no-emul-boot \
        -efi-boot-part --efi-boot-image \
        -isohybrid-gpt-basdat \
        -o "$BUILD/${out_name}" \
        "$iso_dir" 2>&1 | tail -n 5

    echo "==> Ready: $BUILD/${out_name}"
}

build_arch "x86_64" "WeOS-v0.1.0-x86_64.iso" "BOOTX64.EFI"
build_arch "aarch64" "WeOS-v0.1.0-arm64.iso" "BOOTAA64.EFI"

(cd "$BUILD" && shasum -a 256 WeOS-v0.1.0-*.iso > SHA256SUMS.txt)
ls -lh "$BUILD"/WeOS-v0.1.0-*.iso "$BUILD"/BOOT*.EFI "$BUILD"/SHA256SUMS.txt
