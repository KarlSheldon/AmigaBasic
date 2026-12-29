# AmigaBasic Native IDE Guide

Launch the IDE by running `AmigaBasic` with no arguments from CLI, or by double-clicking `AmigaBasic.info` on Workbench.

## Layout
- **Toolbar**: `New`, `Open`, `Save`, `Run`, `Step`, `Stop`, `Find`, `Vars`, `Out`, `Help`.
- **List Window (top)**: Line-number-free program editor with syntax highlighting (keywords, strings, numbers, comments, labels), red breakpoint gutter, error line highlighting, and Enter auto-indent.
- **Output / Immediate (`Ok`) Window (bottom)**: Program stdout/error output plus an interactive immediate-mode prompt (`>`).
- **Status Bar**: Active display mode (`RTG`/`AGA`), cursor line/column, line count, and active pane (`EDITOR`/`IMMEDIATE`).

## GadTools Pull-Down Menus (Right Mouse Button)
- **Project**: New, Open..., Save, Save As..., Quit
- **Edit**: Cut Line, Copy Line, Paste, Clear Line
- **Search**: Find..., Find Next
- **Run**: Start (`F5`), Step (`F8`), Continue, Stop, Toggle Break, Check Syntax
- **Windows**: Variables (`F6`), Output (`F10`), Quick Ref (`F1`), About
- **Display**: Cycle Theme, RTG/AGA Info

## Keyboard Shortcuts
| Key | Action |
|-----|--------|
| `F1` | Quick Reference |
| `F5` | Run program |
| `F6` | Variables Watch |
| `F8` | Step program |
| `F10` | Toggle Graphics Output Screen |
| `Tab` | Switch focus between List & Immediate panes |
| `Ctrl+N` / `Ctrl+O` / `Ctrl+S` | New / Open / Save |
| `Ctrl+X` / `Ctrl+C` / `Ctrl+V` | Cut / Copy / Paste current line |
| `Ctrl+F` | Find text |
| `Ctrl+B` | Toggle breakpoint on current line |
| `Ctrl+T` | Cycle theme (Classic AmigaBASIC Blue, WB 3.1 Grey, Modern Dark) |
| `Ctrl+Q` | Quit IDE |
