# Game Boy (DMG) Emulator

A Game Boy emulator in C++23 with SDL3. The graphics (background, window and sprites) are in under development. The CPU pass all 11 [blargg cpu_instrs tests](https://github.com/retrio/gb-test-roms/tree/master/cpu_instrs).

### Build
```bash
cmake -S . -B build && cmake --build build
```

### Run 
```bash
./build/gb_dmg_emulator <rom.gb>
```

With debug 
```bash
SPDLOG_LEVEL=debug ./build/gb_dmg_emulator <rom.gb>
```
