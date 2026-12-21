# sim - the core against the model

    verilator --cc --exe --build -O3 -Wno-fatal -Wno-WIDTH -Wno-lint ../rtl/doomsfx_core.sv tb_doomsfx.cpp ../model/doomsfx.c -o tb_doomsfx
    ./obj_dir/tb_doomsfx SFXBANK.BIN 3 out.wav          # random commands 20 times a second
    ./obj_dir/tb_doomsfx SFXBANK.BIN 3 - burst          # also six sounds started between two samples

21 Dec 2026 (the owner's SOUNDS.WAD, CARTSD V4's): 132,300 samples each run, **0 different** (55 commands, 6 bad bytes
counted alike; burst: 208 commands); status words equal. Six bank lookups in one sample period fit (burst).
