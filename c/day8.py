# /// script
# requires-python = ">=3.12"
# dependencies = [
#     "zmunk-ui>=1.0.0",
# ]
# ///
from ui.colors import red, red_bg
from math import sqrt, floor

def generate_password(seed, num_steps):
    s = seed
    for i in range(num_steps):
        s = s + s[i:2 * i + 1][::-1]
    return s

def analysis1():
    s = "abcde"
    for i in range(100):
        s = s + s[i:2 * i + 1][::-1]
    print(s[-100:])
    s = s[-100:]
    sub = "acc"
    res = ""
    i = 0
    while i < len(s):
        if s[i:i+len(sub)] == sub:
            res += red_bg(sub)
            i += len(sub)
        else:
            res += s[i]
            i+=1
    print(res)
    print("---")

def get_diffs(arr):
    return [b - a for a, b in zip(arr[:-1], arr[1:])]

def display_grid(arr, row_width, cell_width=5, highlight_values=set()):
    for i, c in enumerate(arr):
        if i > 0 and i % row_width == 0:
            print()
        cell = format(c, f">{cell_width}")
        if c in highlight_values:
            cell = red_bg(cell)
        print(cell, end="")
    print()


def analysis2():
    s = "abcde"
    for i in range(1000):
        s = s + s[i:2 * i + 1][::-1]
    indices = [i for i,c in enumerate(s) if c == "a"]
    index_diffs_degree1 = get_diffs(indices)
    display_grid(index_diffs_degree1, 19, highlight_values={14})


def get_block_num(i, seedlen):
    return floor(sqrt(2 * i + 1/4 - 2 * seedlen) - 0.5)

def get_block_start(b, seedlen):
    return b * (b + 1) // 2 + seedlen

def get_char_offset(i, seedlen):
    b = get_block_num(i, seedlen)
    block_offset = i - get_block_start(b, seedlen)
    block_init_val = - b * b / 2 + 3 * b / 2 - seedlen
    return int(block_init_val - 2 * block_offset)

def get_password_classic(seed, pwstart, pwlen):
    s = generate_password(seed, 100)
    return s[pwstart - 1 : pwstart - 1 + pwlen]

def get_char_offset_v2(i, seedlen, verbose=False):
    b = floor(sqrt(2 * i + 1/4 - 2 * seedlen) - 0.5)
    block_offset = i - (b * (b + 1) // 2 + seedlen)
    block_init_val = - b * b / 2 + 3 * b / 2 - seedlen
    if verbose:
        print(f"{sqrt(2 * i + 1/4 - 2 * seedlen) - 0.5 = }")
        print(f"{b = }")
        print(f"{block_offset = }")
        print(f"{block_init_val = }")
        print(f"{int(block_init_val - 2 * block_offset) = }")
    return int(block_init_val - 2 * block_offset)


def get_password_new(seed, pwstart, pwlen):
    res = ""
    for i in range(pwstart - 1, pwstart - 1 + pwlen):
        print(f"{i = }")
        while not 0 <= i < len(seed):
            i += get_char_offset_v2(i, len(seed))
            # print(f"  iteration")
        print(f"{i = }")
        print()
        res += seed[i]
    return res

print(get_password_classic("abcde", 60, 8))
print(get_password_new("abcde", 60, 8))

print(get_password_new("abcde", 100000000000060, 8))


print(get_password_classic("mqgvswdt", 1243, 16))
print(get_password_new("mqgvswdt", 1243, 16))
print(get_password_new("mqgvswdt", 100000000000000 + 1243, 16))
seed = "mqgvswdt"
pwstart = 100000000000000 + 1243
pwlen = 16
# i = pwstart - 1
# o = get_char_offset_v2(i, len(seed), True)
# print(i + o)

print(f"{len(seed) = }")
print(get_char_offset_v2(9, len(seed), True))
exit()
i = 100000000001242 + 1
for _ in range(6):
    o = get_char_offset_v2(i, len(seed), False)
    i+=o
    print(f"{i = }")

# qgmtddgvmtdwsqgm



print("---")
