# Ghidra Smart XOR Decoder v1.0

> **Reverse Engineering Sidekick** — Instantly decrypt XOR-obfuscated byte arrays you find in Ghidra's decompiler output.

## Why This Tool Exists

When reversing binaries in **Ghidra**, you frequently encounter patterns like this in the decompiler:

```c
local_2c8[0] = 27;
local_2c8[1] = 16;
local_2c8[2] = 6;
local_2c8[3] = 22;
local_2c8[4] = 29;
local_2c8[5] = 71;
local_2c8[6] = 10;
local_2c8[7] = 28;
local_2c8[8] = 10;
local_2c8[9] = 27;
local_2c8[10] = 17;
local_2c8[0xb] = 30;
local_2c8[0xc] = 71;
local_2c8[0xd] = 0;
local_2c8[0xe] = 19;
local_2c8[0xf] = 22;
local_2c8[0x10] = 16;
local_2c8[0x11] = 0x15;
local_2c8[0x12] = 27;
local_2c8[0x13] = 71;
local_2c8[0x14] = 28;
local_2c8[0x15] = 29;
local_2c8[0x16] = 0x15;
local_2c8[0x17] = 17;
local_2c8[0x18] = 10;
local_2c8[0x19] = 28;
local_2c8[0x1a] = 22;
```

These are **XOR-obfuscated strings**. The binary initialises a local array with seemingly random numbers, then XORs each one with a key to produce readable text — a flag, a prompt, an API endpoint, or a config string.

Instead of manually decoding each value (`chr(27 ^ 122)`, `chr(16 ^ 122)`, …), this tool does it **instantly**.

---

## Features

| Feature | Description |
|---------|-------------|
| **Flexible input** | Accepts values in `0x10` (hex) **and** `16` (decimal) format — just paste whatever Ghidra shows |
| **Flexible key** | Enter the XOR key as `0x7A` or `122` — the tool auto-detects |
| **Smart cleaning** | Strips quotes, commas, and extra whitespace automatically |
| **Clean output** | Prints only the final decrypted string |

---

## How It Works

```
                        XOR Key
                          │
     Encrypted bytes ──── XOR ────→ Decrypted string
     (from Ghidra)       │
                         ↓
                  chr(byte ^ key)
```

The tool:
1. Reads the pasted Ghidra values and the XOR key
2. Converts every value to an integer (handles `0x10` and `16` formats transparently)
3. XORs each byte with the key via `chr(val ^ key)`
4. Concatenates and prints the final string

---

## Usage

### Step 1 — Paste the Ghidra values

Copy the **numbers** from the decompiler window. You can include or omit `0x` prefixes, commas, and quotes — the tool cleans them automatically.

```
27 16 6 22 29 71 10 28 10 27 17 30 71 0 19 22 16 0x15 27 71 28 29 0x15 17 10 28 22
```

### Step 2 — Enter the XOR key

You found the key in the binary — maybe it's loaded from a register or hardcoded. Enter it in either format:

```text
122    → decimal
0x7A   → hexadecimal (Ghidra-style)
```

### Step 3 — Read the result

```bash
$ python3 XORtoWord.py
==================================================
   GHIDRA SMART XOR DECRYPTOR v2.0
   (Accepts both 0x10 and 16 formats)
==================================================

[?] Paste the values from Ghidra: 27 16 6 22 29 71 10 28 10 27 17 30 71 0 19 22 16 21 27 71 28 29 21 17 10 28 22
[?] Enter the XOR key: 122

--------------------------------------------------
[+] DECRYPTED TEXT / FLAG:
aj|lg=pfpakd=ziljoa=fgokpfl
--------------------------------------------------
```

---

## Real Ghidra RE Workflow

### Step-by-step with the example

You're inside Ghidra's decompiler and you see this block:

```c
local_2c8[0] = 27;
local_2c8[1] = 16;
// ... 26 values total ...
local_2c8[0x1a] = 22;

xorKey = 0x7a;   // ← you found this
for (i = 0; i < 0x1b; i++) {
    local_2c8[i] = local_2c8[i] ^ xorKey;
    putchar((uint)(byte)local_2c8[i]);
}
```

**Step 1** — Select and copy the array values from Ghidra's listing window.

**Step 2** — Run the tool:

```bash
python3 XORtoWord.py
```

**Step 3** — Paste the values when prompted:

```
27 16 6 22 29 71 10 28 10 27 17 30 71 0 19 22 16 0x15 27 71 28 29 0x15 17 10 28 22
```

**Step 4** — Enter the XOR key from the disassembly:

```
122
```

**Step 5** — Read the decrypted string instantly.

### One-liner (non-interactive)

For scripting or quick use:

```bash
printf '27 16 6 22 29 71 10 28 10 27 17 30 71 0 19 22 16 0x15 27 71 28 29 0x15 17 10 28 22\n122\n' | python3 XORtoWord.py
```

---

## Input Format Cheat Sheet

| Ghidra Shows | Paste As | Works? |
|---|---|---|
| `27, 16, 6, 22` | `27 16 6 22` | ✅ |
| `0x10, 0x15, 0x7A` | `0x10 0x15 0x7A` | ✅ |
| `'A', 'B', 'C'` | `A B C` | ✅ (quotes stripped) |
| `"hello", "world"` | `hello world` | ✅ (quotes stripped) |
| Mixed formats | `16 0x15 22` | ✅ |
| Key `0x7A` | `0x7A` or `122` | ✅ |

---

## Requirements

- **Python 3.6+** (stdlib only — zero dependencies)
- OS: Windows / macOS / Linux

---

## Common Use Cases in Reverse Engineering

| Scenario | Why It Helps |
|---|---|
| **CTF flags** | Flags are often XOR-encoded in the binary. Paste → key → flag. |
| **Malware analysis** | Malware hides strings (C2 URLs, registry keys) with single-byte XOR. |
| **License checks** | Many license/keygen algorithms use XOR to compare user input. |
| **Firmware reversing** | Embedded devices frequently use XOR for lightweight obfuscation. |

---

## File Structure

```
Test01/
├── XORtoWord.py               # ← This tool
├── XORtoWord_README.md         # ← This documentation
├── xor_decoder.py              # Hex & XOR decoder (sibling tool)
├── Malware Sample.zip          # Sample binaries for analysis
├── malware_samples/
└── *.dll
```

---

> **Disclaimer**: This tool is intended for **educational purposes, forensic analysis, and security research** only.
