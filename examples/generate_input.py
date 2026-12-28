from pathlib import Path

# Slice 0 contains 1s, slice 1 contains 2s, ... slice 11 contains 12s.
output = Path(__file__).with_name("numbers.txt")
output.write_text("\n".join(str(slice_id + 1) for slice_id in range(12) for _ in range(1000)) + "\n", encoding="utf-8")
print(output)
