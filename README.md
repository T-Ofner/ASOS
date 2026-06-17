# ASOS

ASOS is a small 16-bit x86 operating system that builds into a bootable FAT12
floppy image. The build is driven by the repository `Makefile`.

## Requirements

Install the host tools used by the build:

```sh
sudo apt update
sudo apt install -y build-essential make nasm qemu-system-x86 dosfstools mtools
```

Install Open Watcom V2 for the 16-bit C compiler and linker. The Makefile
defaults to these tool paths:

```sh
/home/ich/opt/watcom/binl64/wcc
/home/ich/opt/watcom/binl64/wlink
```

If Open Watcom is installed somewhere else, either add its `binl64` directory to
`PATH` or pass the tool paths to `make`:

```sh
make CC16=/path/to/wcc LD16=/path/to/wlink
```

## Build

From the repository root, build the floppy image:

```sh
make
```

The generated image is written to:

```text
build/img/asos_a02_floppy_b16_fat12.img
```

To rebuild from scratch:

```sh
make clean
make
```

## Run

Start ASOS in QEMU with a graphical display:

```sh
make gui
```

Start ASOS in QEMU using the terminal:

```sh
make cli
```

On Windows Terminal with WSL, the Makefile also provides:

```sh
make wtli
```
