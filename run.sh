qemu-system-i386 \
  -m 256M \
  -display sdl \
  -cdrom acorn.iso \
  -boot d \
  -cpu pentium \
  -serial file:logs.txt \
  -no-reboot \
  -d cpu_reset,guest_errors \
  -D qemu.log
