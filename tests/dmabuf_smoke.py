
import os, fcntl, struct, socket, mmap, array

HEAP = "/dev/dma_heap/system"
SOCK = "/tmp/halium-virgl.sock"
W, H = 256, 256
STRIDE = W * 4
SIZE = STRIDE * H
DRM_FORMAT_ABGR8888 = 0x34324241


DMA_HEAP_IOCTL_ALLOC = 0xC0184800

OP_glp_set_output_dmabuf = 0x8000
OP_glp_present           = 0x8001
OP_glClear               = 15
OP_glClearColor          = 16
EXPECTS_REPLY = 0x1
HAS_FD        = 0x2

def alloc_dmabuf():
    h = os.open(HEAP, os.O_RDWR)
    data = struct.pack("<QIIQ", SIZE, 0, os.O_RDWR | os.O_CLOEXEC, 0)
    res = fcntl.ioctl(h, DMA_HEAP_IOCTL_ALLOC, data)
    _, dmafd, _, _ = struct.unpack("<QIIQ", res)
    os.close(h)
    print(f"alloc: dmabuf fd={dmafd} size={SIZE}")
    return dmafd

def send(s, opcode, payload=b"", flags=0, fd=None):
    hdr = struct.pack("<HHI", opcode, flags, len(payload))
    if fd is not None:
        s.sendmsg([hdr + payload],
                  [(socket.SOL_SOCKET, socket.SCM_RIGHTS,
                    array.array("i", [fd]).tobytes())])
    else:
        s.sendall(hdr + payload)

def recv_reply(s):
    hdr = s.recv(8)
    st, ln = struct.unpack("<II", hdr)
    return st, s.recv(ln) if ln else b""

def main():
    dmafd = alloc_dmabuf()

    s = socket.socket(socket.AF_UNIX); s.connect(SOCK)


    args = struct.pack("<IIII", W, H, STRIDE, DRM_FORMAT_ABGR8888)
    send(s, OP_glp_set_output_dmabuf, args,
         EXPECTS_REPLY | HAS_FD, fd=dmafd)
    st, body = recv_reply(s)
    rc = struct.unpack("<i", body)[0]
    print(f"set_output rc={rc}")
    if rc != 0: return


    send(s, OP_glClearColor, struct.pack("<ffff", 0.0, 0.0, 1.0, 1.0))

    send(s, OP_glClear, struct.pack("<I", 0x4000))

    send(s, OP_glp_present, b"", EXPECTS_REPLY)
    st, body = recv_reply(s)
    rc = struct.unpack("<i", body)[0]
    print(f"present rc={rc}")


    mm = mmap.mmap(dmafd, SIZE, mmap.MAP_SHARED, mmap.PROT_READ)
    px = mm[0:4]
    print(f"pixel[0,0] = {px.hex()}  (ABGR8888 expected ff ff 00 00 = blue)")
    mm.close()

if __name__ == "__main__":
    main()
