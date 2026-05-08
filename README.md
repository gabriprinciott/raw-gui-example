# raw-gui-example

This is a didactic example project of a counter app, made without any framework, strict low-level.

## Architecture
Main loop:
1. Wait for X11 event
2. Update state
3. Redraw entire UI manually

## Limitations
- No automatic layout system
- No UI widgets
- No retained UI tree
- No scaling or responsiveness

## Learning goal
Understand how modern UI frameworks (Qt, Flutter, React) abstract this low-level model.

## Requirements

- X11 Libraries

```bash
sudo apt install libx11-dev # Or alternative for your OS
```

## Build
### Compile

```bash
make
```

### Run

```bash
make run
```

### Clean

```bash
make clean
```