# ⚡ Potuzhnyaka Flash (Linux Version)

A lightweight, fast, and user-friendly GUI utility built with **C++** and **Qt6** for flashing and managing Android devices via **ADB** and **Fastboot** on Linux — without memorizing long terminal commands.

---

## ✨ Features

* **One-Click Linux Environment Setup:** Automatically detects your package manager (`apt`, `pacman`, or `dnf`) to install `adb` & `fastboot`, and configures universal `udev` rules for major Android brands (Google, Xiaomi, Samsung, OnePlus, Motorola, Nothing, Huawei, etc.).
* **ADB Tools:** Check connected devices, reboot to Bootloader or Recovery, and flash `.zip` packages via `adb sideload`.
* **Fastboot Flashing:** Flash `boot`, `init_boot`, `recovery`, `super`, and `vbmeta` (with `--disable-verity --disable-verification` flags) using a simple file picker.
* **Bootloader Control:** Unlock or lock your bootloader with built-in safety confirmation prompts.
* **Real-Time Console & Process Control:** Live color-coded output log and a **Stop Current Command** button to safely terminate hung `fastboot` or `adb` processes.

---

## 🚀 Quick Start (Pre-built Binary)

If you downloaded a pre-compiled release archive (or already built the binary), you don't need to compile anything:

```bash
# 1. Extract the archive and enter the folder
cd Potuzhnyaka-Flash

# 2. Make sure the binary is executable
chmod +x PotuzhnyakaFlash

# 3. Run the application
./PotuzhnyakaFlash
```

*(Note: Make sure Qt6 runtime libraries are installed on your system, e.g. `qt6-base` on Arch or `libqt6widgets6` on Ubuntu/Debian).*

---

## 🛠️ Building from Source

### 1. Install Dependencies

**Ubuntu / Debian / Linux Mint:**
```bash
sudo apt update && sudo apt install -y build-essential cmake qt6-base-dev
```

**Arch Linux / Manjaro:**
```bash
sudo pacman -S --needed base-devel cmake qt6-base
```

**Fedora:**
```bash
sudo dnf install -y gcc-c++ cmake qt6-qtbase-devel
```

### 2. Compile

```bash
git clone https://github.com/potuzhnyaka/Potuzhnyaka-Flash
cd Potuzhnyaka-Flash
cmake -B build && cmake --build build -j\$(nproc)
```

The compiled executable `./PotuzhnyakaFlash` will be placed directly in the root project folder:

```bash
./PotuzhnyakaFlash
```

---

## ⚠️ Disclaimer

Flashing firmware images and unlocking/locking the bootloader carries inherent risks and may void your warranty or wipe all user data. **Always double-check that the `.img` files match your exact device codename.** The author (`Potuzhnyaka`) is not responsible for bricked devices or lost data.

---

## 📄 License

This project is licensed under the **MIT License** — feel free to use, modify, and distribute it.

## 🙏 Acknowledgments

* Built with architecture, C++/Qt6 implementation, and documentation assistance from **Gemini (Google)**.

---

## 🌐 My telegram channel
https://t.me/+Mk7rCP_ytk0xN2Ji


---

## ⚠️Bug report
My discord
  ```TworkerPiece```
  or my tg channel private message
