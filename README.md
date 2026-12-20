# CipherForge-Multi-Algorithm-Text-Encryptor
CipherForge is a robust C++ command-line tool for securing text using classic algorithms like Caesar, Vigenère, Playfair, Rail Fence and XOR ciphers. Featuring file I/O, multidimensional arrays, and modular pointer-based design, it bridges core programming fundamentals with hands-on cryptography.

## Build & Run

### Windows

Open PowerShell in the project directory and run:

```powershell
g++ -std=c++17 -Wall -Wextra -O2 (Get-ChildItem src\*.cpp).FullName -o cipherforge.exe
.\cipherforge.exe
```

### macOS

Open the terminal in the project directory and run:

```bash
make clean
make
./cipherforge
```

| Option | What it does |
| :--- | :--- |
| **1–5** | Caesar, Vigenere, Playfair, Rail Fence, XOR. Type a message (or press Enter to load `message.txt`), enter the key, choose Encrypt or Decrypt. |
| **6** | Crack a Caesar-encrypted message using letter frequencies. |
| **7** | Load a message from a file (name or path), then choose a cipher to use on it. |
| **8** | Save a typed message to a file. |
| **9** | Exit. |

> **Output & Logging:** After each result, the program asks whether to save it and where. The default is `output.txt`, or the loaded file's own name when the message came from a file. If the file already exists, the program asks before replacing it. Every cipher operation is logged with a timestamp in `cipher_log.txt`.

---

## Source Layout

| File | Contents |
| :--- | :--- |
| `src/main.cpp` | Menu loop (`main`) |
| `src/common.h` | Shared constants (`MAXLEN`, `GRID_SIZE`) |
| `src/utils.cpp/.h` | Input helpers, menus, file load/save, overwrite check, logging, key check |
| `src/caesar.cpp/.h` | Caesar cipher |
| `src/vigenere.cpp/.h` | Vigenere cipher (recursive rounds) |
| `src/playfair.cpp/.h` | Playfair cipher |
| `src/railfence.cpp/.h` | Rail Fence cipher |
| `src/xor_cipher.cpp/.h` | XOR cipher (hex output) |
| `src/caesar_crack.cpp/.h` | Caesar cracker |
