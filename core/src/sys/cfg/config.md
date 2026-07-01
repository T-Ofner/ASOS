# Syntax Description and Naming Convention


Comments begin with `#`.

```cfg
# This is a comment
```

Comments are ignored by the parser.

---

## 1. File header

Header attributes are written before all blocks.

Syntax:

```cfg
:KEY VALUE:
```

Required header attributes:

```cfg
:BITS 16:
:VERS 2026.06.27:
:SIZE 7:
```

| Field  | Meaning                                                          |
|--------|------------------------------------------------------------------|
| `BITS` | Target bit mode or parser mode. Example: `16` meaning `16 bits`. |
| `VERS` | Syntax or configuration version. Format: `YYYY.MM.DD`.           |
| `SIZE` | Fixed file size in sectors. Remaining space is zeroized.         |

Optional header attributes:

```cfg
:SECTOR 512:
:ENC ASCII:
:ENDIAN LE:
```

| Field    | Meaning                                          |
|----------|--------------------------------------------------|
| `SECTOR` | Sector size in bytes. Usually `512`.             |
| `ENC`    | Text encoding. Recommended: `ASCII`.             |
| `ENDIAN` | Byte order. Recommended: `LE` for little-endian. |

Recommended full header:

```cfg
:BITS 16:
:VERS 2026.06.27:
:SIZE 7:
:SECTOR 512:
:ENC ASCII:
:ENDIAN LE:
```

---

## 2. Blocks

A block groups related configuration entries.

Syntax:

```cfg
.BLOCK_NAME <attributes> {
    ...
}
```

Example:

```cfg
.SYSTEM <(*PRIO=0), (*PERM=RO)> {
    ...
}
```

Naming convention:

```cfg
.UPPER_SNAKE_CASE
```

Examples:

```cfg
.SYSTEM
.BOOT
.SECURITY
.FILESYSTEM
```

The `.` prefix is required.

---

## 3. Attributes

Attributes are written inside angle brackets.

Syntax:

```cfg
<(KEY=VALUE), (KEY=VALUE), ...>
```

Example:

```cfg
<(*PRIO=0), (*PERM=RO), (DESC="System Attributes."), (AUTH="TCO")>
```

### Parser-reserved attributes

Attributes beginning with `*` are special parser-relevant attributes.

Example:

```cfg
(*PRIO=0)
(*PERM=RO)
```

These are reserved and are generally required by the parser.

Recommended reserved attributes:

| Attribute | Meaning                                      |
|-----------|----------------------------------------------|
| `*PRIO`   | CPU priority; akin to ring levels.           |
| `*PERM`   | Access permission. Values: `RO`, `WO`, `RW`. |

Naming convention:

```cfg
*UPPER_SNAKE_CASE
```

### User-defined attributes

Attributes without `*` are user-defined and optional.

Example:

```cfg
(DESC="System Attributes.")
(AUTH="TCO")
(DATE="27 Jun 2026")
```
---

## 4. Subgroups

A subgroup groups a fixed number of following entries.

Syntax:

```cfg
_GROUP_NAME[n]
```

Example:

```cfg
_BPB[13]
```

Meaning:

```txt
The subgroup _BPB contains the next 13 entries.
```

Naming convention:

```cfg
_UPPER_SNAKE_CASE[n]
```

Examples:

```cfg
_BPB[13]
_EBR[6]
_BOOT_SECURITY[4]
```

The `_` prefix is required.

---

## 5. Rule-only groups

The special subgroup name `;;` applies attributes to the next `n` entries without creating a named subgroup.

Syntax:

```cfg
_;;[n] <attributes>
```

Example:

```cfg
_;;[2] <(PERM=RW)>
```

Meaning:

```txt
Apply PERM=RW to the next 2 entries, but do not create a subgroup.
```

This is useful when multiple entries share the same temporary rules, but no real subgroup exists.

---

## 6. Entries

An entry contains a descriptor, value, optional flags, optional constraints, and a terminating semicolon.

Syntax:

```cfg
DESCRIPTOR: VALUE FLAGS CONSTRAINTS;
```

Example:

```cfg
BYTES_PER_SECTOR: 512 -f 2B +0;
```

Naming convention:

```cfg
UPPER_SNAKE_CASE
```

Examples:

```cfg
OEM
BYTES_PER_SECTOR
MEDIA_DESCRIPTOR_TYPE
VOLUME_SERIAL_NUMBER
```

The parser does not reject other casing, but `UPPER_SNAKE_CASE` is recommended for descriptors.

Every entry must end with `;`.

---

## 7. Value types

### Strings

Strings use double quotes.

```cfg
OEM: "ASOS A02";
```

### Characters

Characters use single quotes.

```cfg
MAIN_DRIVE: 'A';
```

### Decimal numbers

Decimal numbers are written normally.

```cfg
FAT_COUNT: 2;
```

### Hexadecimal numbers

Hexadecimal numbers use the suffix `h`.

Recommended style:

```cfg
MEDIA_DESCRIPTOR_TYPE: 0xF0h;
VOLUME_SERIAL_NUMBER: 0x0000_1161h;
```

### Binary numbers

Binary numbers use the suffix `b`.

```cfg
FLAGS: 10110000b;
```

### Digit separators

Underscores may be used inside numeric values for readability.

```cfg
VOLUME_SERIAL_NUMBER: 0x0000_1161h;
```

---

## 8. Flags and constraints

### Fixed-size flag

Syntax:

```cfg
-f nB
```

Meaning:

```txt
Force the value to occupy n bytes.
```

Example:

```cfg
BYTES_PER_SECTOR: 512 -f 2B;
```

Bit-sized form:

```cfg
-f nb
```

Example:

```cfg
FLAGS: 1010b -f 4b;
```

`B` denotes bytes.  
`b` denotes bits.

### Padding flag

Syntax:

```cfg
-p nB -> 'c'
```

Meaning:

```txt
Pad the value to n bytes using character c.
```

Example:

```cfg
OEM: "ASOS A02" -p 8B -> ' ';
```

Another example:

```cfg
DISK_VOLUME_LABEL: "ASOS" -p 11B -> ' ';
```

### Positive constraint

Syntax:

```cfg
+0
```

Meaning:

```txt
The value must be greater than 0.
```

Example:

```cfg
SECTORS_PER_CLUSTER: 1 -f 1B +0;
```

The same applies to negative constraints.

### Character range constraint

Syntax:

```cfg
A-Z
```

Meaning:

```txt
The character must be inside the given range.
```

Example:

```cfg
MAIN_DRIVE: 'A' -f 1B A-Z;
```

---

## 9. General naming convention

### File

```txt
8.3
```

### Blocks

```cfg
.UPPER_SNAKE_CASE
```

Examples:

```cfg
.SYSTEM
.BOOT
.SECURITY
```

### Subgroups

```cfg
_UPPER_SNAKE_CASE[n]
```

Examples:

```cfg
_BPB[13]
_EBR[6]
```

### Rule-only groups

```cfg
_;;[n] <attributes>
```

Example:

```cfg
_;;[2] <(PERM=RW)>
```

### Descriptors

```cfg
UPPER_SNAKE_CASE
```

Examples:

```cfg
BYTES_PER_SECTOR
MEDIA_DESCRIPTOR_TYPE
```

### Reserved parser attributes

```cfg
*UPPER_SNAKE_CASE
```

Examples:

```cfg
*PRIO
*PERM
```

### User-defined attributes

Any character-only name is valid.

Readable uppercase names are recommended:

```cfg
DESC
AUTH
DATE
```

but arbitrary names are allowed:

```cfg
description
author
date
```

### Strings

```cfg
"TEXT"
```

### Characters

```cfg
'C'
```

### Hexadecimal

```cfg
0xVALUEh
```

### Binary

```cfg
VALUEb
```

---

## 10. Complete example

```cfg
:BITS 16:
:VERS 2026.06.27:
:SIZE 7:
:SECTOR 512:
:ENC ASCII:
:ENDIAN LE:

.SYSTEM <(*PRIO=0), (*PERM=RO), (DESC="System Attributes."), (AUTH="TCO"), (DATE="27 Jun 2026")> {

_BPB[13]
OEM: "ASOS A02" -p 8B -> ' ';
BYTES_PER_SECTOR: 512 -f 2B +0;
SECTORS_PER_CLUSTER: 1 -f 1B +0;
RESERVED_SECTOR_COUNT: 2 -f 2B +0;
FAT_COUNT: 2 -f 1B +0;
DIRECTORY_ENTRY_COUNT: 224 -f 2B +0;
TOTAL_SECTOR_COUNT: 2880 -f 2B +0;
MEDIA_DESCRIPTOR_TYPE: 0xF0h -f 1B;
SECTORS_PER_FAT: 9 -f 2B +0;
SECTORS_PER_TRACK: 18 -f 2B +0;
MAGNETIC_HEAD_COUNT: 2 -f 2B +0;
HIDDEN_SECTOR_COUNT: 0 -f 4B;
LARGE_SECTOR_COUNT: 0 -f 4B;

_EBR[6]
BIOS_DRIVE_NUMBER: 0x0h -f 1B;
RESERVED: 0 -f 1B;
EXTENDED_BOOT_SIGNATURE: 0x29h -f 1B;
VOLUME_SERIAL_NUMBER: 0x0000_1161h -f 4B;
DISK_VOLUME_LABEL: "ASOS" -p 11B -> ' ';
FILE_SYSTEM_TYPE: "FAT12" -p 8B -> ' ';

_;;[2] <(PERM=RW)>
MAIN_DRIVE: 'A' -f 1B A-Z;
MAX_ATTEMPTS: 4 -f 1B +0;
}
```
