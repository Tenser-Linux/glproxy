#!/bin/bash
set -e
PHONE=192.168.1.148
SSH_OPTS="-o ConnectTimeout=10 -o ServerAliveInterval=5 -o ServerAliveCountMax=3"

cd "$(dirname "$0")"
python3 codegen/gen.py
make -j4

# Server binary (atomic replace — may be running)
scp $SSH_OPTS build/glproxy-srv root@$PHONE:/var/lib/machines/halium/usr/local/bin/glproxy-srv.new
ssh $SSH_OPTS root@$PHONE "mv /var/lib/machines/halium/usr/local/bin/glproxy-srv.new /var/lib/machines/halium/usr/local/bin/glproxy-srv && chmod +x /var/lib/machines/halium/usr/local/bin/glproxy-srv"

# Client libs (must stay in sync with server protocol structs)
scp $SSH_OPTS build/libGLESv2_proxy.arm64.so root@$PHONE:/usr/local/lib/glproxy/libGLESv2_proxy.arm64.so
scp $SSH_OPTS build/libEGL_proxy.arm64.so    root@$PHONE:/usr/local/lib/glproxy/libEGL_proxy.arm64.so

echo "deployed"
