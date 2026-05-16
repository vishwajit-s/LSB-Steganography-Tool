# 🔐 LSB Steganography Tool

A C-based steganography tool that hides and retrieves secret text messages inside BMP image files using the **Least Significant Bit (LSB)** technique — without visually altering the image.

---

## 📖 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Project Structure](#project-structure)
- [Concepts Used](#concepts-used)
- [Technologies Used](#technologies-used)
- [How It Works](#how-it-works)
- [Getting Started](#getting-started)
- [Sample Input / Output](#sample-input--output)
- [Author](#author)

---

## Overview

This project implements image-based steganography where a secret text message is encoded into a BMP image by modifying the least significant bits of pixel data. The hidden message can later be decoded from the stego image using the reverse process.

The image appears completely unchanged to the human eye — the modification happens at the bit level, making it invisible. This project demonstrates core concepts of data security and low-level bit manipulation in C.

---

## Features

- 🔒 Hide secret text inside any BMP image
- 🔓 Extract hidden messages from stego images
- 🖼️ Works with standard BMP image format
- ⚡ Uses LSB (Least Significant Bit) encoding technique
- 🧠 No visible change to the output image
- 📦 Modular design with separate encode and decode modules

---

## Project Structure

```
LSB-Steganography/
│
├── main.c          # Entry point — argument parsing and flow control
├── encode.c        # Encodes secret message into BMP image
├── decode.c        # Extracts hidden message from stego image
├── encode.h        # Encoding function declarations
├── decode.h        # Decoding function declarations
├── common.h        # Shared structures and macros
├── types.h         # Custom data type definitions
│
├── beautiful.bmp   # Sample input image
├── secret.txt      # Input file containing the secret message
├── stego.bmp       # Output image with hidden data embedded
└── decoded.txt     # Output file with extracted message
```

---

## Concepts Used

| Concept                 | Usage                                                        |
|-------------------------|--------------------------------------------------------------|
| Bitwise Operations      | Modify LSB of each pixel byte to embed message bits          |
| BMP File Structure      | Parse BMP headers to locate and access raw pixel data        |
| File Handling           | Read/write BMP images and text files using file I/O          |
| Data Encoding/Decoding  | Convert message characters to binary and embed bit by bit    |
| Modular Programming     | Separate `.c` files for encoding and decoding logic          |
| Pointer Operations      | Byte-level traversal of image pixel buffer                   |

---

## Technologies Used

- **Language:** C (C99)
- **File Format:** BMP Image Processing
- **Compiler:** GCC
- **Platform:** Linux / Windows (GCC supported)

---

## How It Works

**Encoding**
1. Read the input BMP image
2. Parse BMP header to locate pixel data offset
3. Convert secret message characters into binary bits
4. Replace the LSB of each pixel byte with one message bit
5. Save the modified image as `stego.bmp`

**Decoding**
1. Read the stego BMP image
2. Extract the LSB from each pixel byte
3. Reconstruct the binary bits into characters
4. Write the recovered message to `decoded.txt`

---

## Getting Started

**Prerequisites**

Ensure GCC is installed:
```bash
gcc --version
```

**Compile**
```bash
gcc main.c encode.c decode.c -o stego
```

**Run — Encode**
```bash
./stego encode beautiful.bmp secret.txt stego.bmp
```

**Run — Decode**
```bash
./stego decode stego.bmp decoded.txt
```

On Windows:
```bash
stego.exe encode beautiful.bmp secret.txt stego.bmp
```

---

## Sample Input / Output

**📥 Input**
```
Image          : beautiful.bmp
Secret message : Hello, this is a hidden message!
```

**📤 Encode Output**
```
Opening source image    : beautiful.bmp       [Done]
Opening secret file     : secret.txt          [Done]
Encoding message into image...               [Done]
Stego image saved as    : stego.bmp
```

**📤 Decode Output**
```
Opening stego image     : stego.bmp           [Done]
Extracting hidden data...                    [Done]
Decoded message saved to: decoded.txt

Message : Hello, this is a hidden message!
```

**❌ Invalid Input**
```
Error : Insufficient pixels to hide the message.
        Use a larger image or shorter message.
```

---

## Author

**Vishwajit Sawant**
