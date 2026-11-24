"""Decode a Homeland .smb script into plain text (port of CMessageNode::ReadLineUnscrambled)."""
import sys

IA, IM, IQ, IR, MASK = 16807, 2147483647, 127773, 2836, 123459876


def s32(x):
    x &= 0xFFFFFFFF
    return x - (1 << 32) if x & 0x80000000 else x


def ran0(idum):
    idum = s32(idum ^ MASK)
    k = int(idum / IQ)  # C truncating division
    idum = s32(IA * (idum - k * IQ) - IR * k)
    if idum < 0:
        idum += IM
    idum = s32(idum ^ MASK)
    return idum, idum & 0xFF


def decode(data):
    pos, line, out = 0, 0, []
    while pos < len(data):
        seed, key = ran0(line)
        size = data[pos] ^ key
        chunk = data[pos + 1 : pos + 1 + size]
        pos += 1 + size
        chars = []
        for b in chunk:
            seed, key = ran0(seed)
            chars.append(b ^ key)
        out.append(bytes(chars))
        line += 1
    return b"\n".join(out)


if __name__ == "__main__":
    src, dst = sys.argv[1], sys.argv[2]
    open(dst, "wb").write(decode(open(src, "rb").read()))
