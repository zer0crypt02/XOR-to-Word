#!/usr/bin/env python3
# Ghidra Smart XOR Decoder v2.0

def smart_xor_decryptor():
    print("=" * 50)
    print("   GHIDRA SMART XOR DECRYPTOR v2.0")
    print("   (Accepts both 0x10 and 16 formats)")
    print("=" * 50)

    # Paste the values from Ghidra
    raw_string = input('\n[?] Paste the values from Ghidra: ')

    # Enter the XOR key as 0x7A or 122 format
    key_raw = input("[?] Enter the XOR key: ")

    try:
        # Convert the key to an integer using int(key_raw, 0)
        # This handles both 0x7A and 122 formats automatically
        key = int(key_raw, 0)

        # Clean the string by removing quotes and commas, then split by spaces
        clean_array = raw_string.replace('"', '').replace("'", "").replace(",", " ").split()

        decrypted_text = ""

        for val_str in clean_array:
            # All values are converted to integers using int(val_str, 0)
            # This handles both 0x10 and 16 formats automatically
            val = int(val_str, 0)
            char = chr(val ^ key)
            decrypted_text += char

        print("\n" + "-" * 50)
        print("[+] DECRYPTED TEXT / FLAG:")
        print(decrypted_text)
        print("-" * 50 + "\n")

    except Exception as e:
        print(f"\n[!] Error: Check the Ghidra output. (Details: {e})")

if __name__ == "__main__":
    smart_xor_decryptor()
