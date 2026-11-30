# nocammic_k — kernel plugin: camera + microphone off system-wide (FW 3.60 / 3.65)
Build (Docker):
docker run --rm -v "$PWD":/src -w /src vitasdk/vitasdk bash -c "mkdir -p build && cd build && cmake .. && make"
Install: nocammic_k.skprx -> ur0:tai/ ; ur0:tai/config.txt:
*KERNEL
ur0:tai/nocammic_k.skprx
Recovery: if something goes wrong, remove the line from ur0:tai/config.txt (the Enso recovery menu / a config.txt backup helps; make the backup BEFORE installing).
Test first on a spare console. Do not run together with nocammic.suprx (not needed).
