
import os, re, socket, struct, sys
from pathlib import Path

HDR = "<HHI"
HDR_SZ = struct.calcsize(HDR)
SOCKET = os.environ.get("GLPROXY_SOCKET", "/tmp/halium-virgl.sock")


opcodes = {}
hdr = Path(__file__).resolve().parent.parent / "include" / "glproxy_proto.h"
for m in re.finditer(r"OP_(\w+)\s*=\s*(\d+)", hdr.read_text()):
    opcodes[int(m.group(2))] = m.group(1)

def recv_exact(s, n):
    buf = b""
    while len(buf) < n:
        chunk = s.recv(n - len(buf))
        if not chunk: return None
        buf += chunk
    return buf

def serve(c):
    while True:
        h = recv_exact(c, HDR_SZ)
        if h is None:
            print("[fake] client closed"); return
        op, flags, ln = struct.unpack(HDR, h)
        payload = recv_exact(c, ln) if ln else b""
        name = opcodes.get(op, f"OP_{op}")
        print(f"[fake] op={op:3d} {name:<28} flags={flags} len={ln} "
              f"payload={payload.hex()}")
        if flags & 0x1:
            c.sendall(struct.pack("<II", 0, 0))

def main():
    try: os.unlink(SOCKET)
    except FileNotFoundError: pass
    s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
    s.bind(SOCKET); s.listen(1)
    print(f"[fake] listening on {SOCKET} ({len(opcodes)} opcodes known)")
    while True:
        c, _ = s.accept()
        print("[fake] client connected")
        serve(c); c.close()

if __name__ == "__main__":
    main()
