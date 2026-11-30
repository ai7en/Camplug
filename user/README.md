# nocammic — отключение камеры и микрофона (taiHEN user plugin)
Сборка (Docker): docker run --rm -v "$PWD":/src -w /src vitasdk/vitasdk bash -c "mkdir -p build && cd build && cmake .. && make"
Установка: nocammic.suprx -> ur0:tai/ ; в ur0:tai/config.txt:
*ALL
ur0:tai/nocammic.suprx
Перезагрузить консоль. nids.h уже сгенерирован (python3 tools/gen_nids.py <vita-headers>/db/360 src/nids.h).
