#!/usr/bin/env python3
# Ghidra Smart XOR Decoder v4.0 (Tam Kontrol)

def smart_xor_decryptor():
    print("=" * 50)
    print("   GHIDRA SMART XOR DECODER v4.0")
    print("=" * 50)
    print("[1] Static XOR")
    print("[2] Rolling XOR")

    mode = input("\n[?] Select mode: ")
    raw_string = input('[?] Paste the values from Ghidra: ')

    clean_array = raw_string.replace('"', '').replace("'", "").replace(",", " ").split()

    try:
        decrypted_text = ""

        if mode == '1':
            key_raw = input("[?] Enter the XOR key: ")
            key = int(key_raw, 0)

            for val_str in clean_array:
                val = int(val_str, 0)
                char = chr(val ^ key)
                decrypted_text += char

        elif mode == '2':
            base_key_raw = input("[?] Enter the BASE key: ")
            base_key = int(base_key_raw, 0)

            # İSTEDİĞİN ŞEY BURASI: Döngü sayısını bizzat soruyoruz!
            max_loops_str = input("[?] Enter the MAX LOOP COUNT: ")
            max_loops = int(max_loops_str)

            # Senin belirlediğin kadar döner (Ghidra'daki for döngüsünün limiti gibi)
            for index in range(max_loops):
                # Eğer yapıştırdığın sayı döngü sayısından azsa program çökmesin diye kontrol
                if index >= len(clean_array):
                    print("\n[!] Warning: Loop count exceeds pasted values.")
                    break

                val_str = clean_array[index]
                val = int(val_str, 0)
                current_key = (base_key + index) % 256
                char = chr(val ^ current_key)
                decrypted_text += char

        else:
            print("\n[!] Invalid mode selected.")
            return

        print("\n" + "-" * 50)
        print("[+] DECRYPTED TEXT / PASSWORD / FLAG:")
        print(decrypted_text)
        print("-" * 50 + "\n")

    except Exception as e:
        print(f"\n[!] Error: {e}")

if __name__ == "__main__":
    smart_xor_decryptor()
