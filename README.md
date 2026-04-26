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
