#!/usr/bin/env bash
set -eu
cd "$(dirname "$0")"
export PATH="$VITASDK/bin:$PATH"
mkdir -p build
lib="$VITADEPS"
flags="-O3 -mcpu=cortex-a9 -mfpu=neon -mfloat-abi=hard -ffunction-sections -fdata-sections -Ivendor -I../ff/include -I../ffmpeg-7.1.1 -I$lib/include"
for n in src/https.c src/images.c vendor/cJSON.c; do
 out=build/$(basename "$n").o
 if [ "$n" -nt "$out" ]; then arm-vita-eabi-gcc $flags -c "$n" -o "$out"; fi
done
arm-vita-eabi-g++ -std=gnu++17 $flags -L"$lib/lib" -Wl,--gc-sections -Wl,-q,-T,vita.ld -o build/app.elf src/main.cpp build/https.c.o build/images.c.o build/cJSON.c.o -Wl,--start-group -L../ff/lib -lavformat -lavcodec -lswresample -lavutil -lcurl -lmbedtls -lmbedx509 -lmbedcrypto -leverest -lp256m -lzstd -lz -lwebpdecoder -lsharpyuv -lpthread -lSceProcessmgr_stub -lSceSysmem_stub -lSceVideodec_stub -lScePower_stub -lSceAudio_stub -lSceSysmodule_stub -lSceAppUtil_stub -lSceTouch_stub -lSceDisplay_stub -lSceGxm_stub -lm -lSceNet_stub -lSceNetCtl_stub -lSceRtc_stub -lSceLibKernel_stub $(arm-vita-eabi-pkg-config --libs sdl2) -Wl,--end-group
vita-elf-create build/app.elf build/app.velf
vita-make-fself -s -c build/app.velf build/eboot.bin
vita-mksfoex -s TITLE_ID=STRFLX001 -s APP_VER=00.61 'VitaFlix' build/param.sfo
vita-pack-vpk -s build/param.sfo -b build/eboot.bin -a assets/data=data -a assets/icon0.png=sce_sys/icon0.png -a assets/livearea=sce_sys/livearea VitaFlix-0.6.1-PTBR.vpk
