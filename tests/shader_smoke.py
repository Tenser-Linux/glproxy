
import socket, struct

SOCK = "/tmp/halium-virgl.sock"


OP_glCompileShader    = 20
OP_glCreateShader     = 26
OP_glDeleteShader     = 32
OP_glGetShaderiv      = 67
OP_glGetShaderInfoLog = 68
OP_glShaderSource     = 98

GL_VERTEX_SHADER   = 0x8B31
GL_FRAGMENT_SHADER = 0x8B30
GL_COMPILE_STATUS  = 0x8B81
GL_INFO_LOG_LENGTH = 0x8B84

EXPECTS_REPLY = 1

def send(s, op, payload=b"", flags=0):
    s.sendall(struct.pack("<HHI", op, flags, len(payload)) + payload)

def call(s, op, payload=b""):
    send(s, op, payload, EXPECTS_REPLY)
    st, ln = struct.unpack("<II", s.recv(8))
    return s.recv(ln) if ln else b""

VS = b"""#version 300 es
in vec2 pos;
void main() { gl_Position = vec4(pos, 0.0, 1.0); }
"""

FS_BAD = b"""#version 300 es
precision mediump float;
out vec4 frag;
void main() { frag = vec4(1.0, 0.5, 0.0  /* missing semicolon */
}
"""

FS_OK = b"""#version 300 es
precision mediump float;
out vec4 frag;
void main() { frag = vec4(0.0, 1.0, 0.0, 1.0); }
"""

def compile_one(s, kind, src, label):
    sh = struct.unpack("<I", call(s, OP_glCreateShader, struct.pack("<I", kind)))[0]
    print(f"{label}: shader id = {sh}")


    payload = struct.pack("<II", sh, 1) + struct.pack("<I", len(src)) + src
    send(s, OP_glShaderSource, payload)

    send(s, OP_glCompileShader, struct.pack("<I", sh))


    args = struct.pack("<II", sh, GL_COMPILE_STATUS)
    status = struct.unpack("<i", call(s, OP_glGetShaderiv, args))[0]
    print(f"{label}: compile status = {status}")

    args = struct.pack("<II", sh, GL_INFO_LOG_LENGTH)
    log_len = struct.unpack("<i", call(s, OP_glGetShaderiv, args))[0]
    print(f"{label}: info log length = {log_len}")

    if log_len > 0:

        args = struct.pack("<Ii", sh, log_len)
        body = call(s, OP_glGetShaderInfoLog, args)
        n = struct.unpack("<I", body[:4])[0]
        print(f"{label}: log: {body[4:4+n].decode(errors='replace').rstrip()}")

    send(s, OP_glDeleteShader, struct.pack("<I", sh))
    return status

def main():
    s = socket.socket(socket.AF_UNIX); s.connect(SOCK)
    print("--- valid vertex shader (expect status=1) ---")
    compile_one(s, GL_VERTEX_SHADER, VS, "VS")
    print("--- intentionally broken fragment shader (expect status=0 + log) ---")
    compile_one(s, GL_FRAGMENT_SHADER, FS_BAD, "FS_BAD")
    print("--- valid fragment shader (expect status=1) ---")
    compile_one(s, GL_FRAGMENT_SHADER, FS_OK, "FS_OK")

if __name__ == "__main__":
    main()
