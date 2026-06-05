# ASOS

## A Shitty Operating System

> A tiny x86 OS written in NASM.
> ASOS currently builds a bootable 1.44 MB FAT12 floppy image, writes a 16-bit boot sector into it, and runs it in QEMU,
> although the .img file is bootable.
---
Features
16-bit real-mode boot sector
FAT12-compatible BIOS Parameter Block
NASM flat-binary build output
QEMU i386 boot test
Simple `make` workflow
Clean generated build output under `build/`
---

### Required project layout

The included `Makefile` expects this exact structure:

```text
ASOS/
├── Makefile
├── README.md
└── src/
    └── boot/
        └── bootloader.asm
```

---

### Install requirements

ASOS is easiest to build inside Ubuntu/Debian on WSL2 or native Ubuntu/Debian Linux.
Windows 10/11 with WSL2
Open PowerShell as Administrator and install Ubuntu/Debian:

```powershell
wsl --install -d Ubuntu
```

Restart Windows if prompted. Then open the Ubuntu app or native Linux and run the following commands:

```bash
sudo apt update
sudo apt upgrade -y
sudo apt install -y make nasm qemu-system-x86 dosfstools
```

Verify everything is installed:

```bash
make --version
nasm --version
qemu-system-i386 --version
mkfs.fat -V
```

Build and run
From the project root, run:

```bash
make run
```

---

### Useful make commands

Command – What it does  
`make`    Builds the floppy image.  
`make bootloader`    Builds only the bootloader binary.  
`make floppy_image`    Builds the bootloader and creates the floppy image.  
`make run`    Builds the floppy image and boots it in QEMU.  
`make clean`    Deletes the `build/` directory.
---

### Build output

After building, generated files appear here:

```text
build/
├── binaries/
│   └── bootloader.bin
└── img/
    └── main_floppy.img
```

---
Troubleshooting
`nasm: command not found`
Install NASM:

```bash
sudo apt install -y nasm
```

`qemu-system-i386: command not found`
Install the x86 QEMU system emulator package:

```bash
sudo apt install -y qemu-system-x86
```

`mkfs.fat: command not found`
Install `dosfstools`:

```bash
sudo apt install -y dosfstools
```

`No rule to make target 'src/boot/bootloader.asm'`
The bootloader file is in the wrong place. Fix the layout:

```bash
mkdir -p src/boot
mv bootloader.asm src/boot/bootloader.asm
```

QEMU opens no window in WSL2
Use Windows 11 with WSLg, or run the project on native Linux. The current bootloader prints through BIOS video output,
so a graphical QEMU display is required to see the message.
---

### Clean rebuild

For a completely fresh build:

```bash
make clean
make run
```

---

## References

Microsoft: Install Linux on Windows with WSL
NASM: The Netwide Assembler
QEMU downloads and Linux package notes
Ubuntu package: qemu-system-x86
Ubuntu package: make
Ubuntu manpage: mkfs.fat
---

# License

```text
MIT License

Copyright (c) 2026 Thomas C. Ofner

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```