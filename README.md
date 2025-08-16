# SimpleCalculator-raylib-C

# 📟 Raylib Calculator

A simple calculator built in **C** using the [Raylib](https://www.raylib.com/) graphics library.  
It supports basic arithmetic operations, **clear**, **backspace**, and comes with a modern UI featuring rounded buttons.

---

## 🚀 Requirements
- **MinGW GCC** installed (make sure `gcc` is available in your PATH).  
- **Raylib** installed or downloaded:
  - `include/` → contains `raylib.h`.  
  - `lib/` → contains Raylib libraries (`raylib.dll`, `libraylib.a`, etc).  

---

## 🛠️ Build Instructions (Windows)

Run the following command in the project folder:

```sh
gcc main.c -o app.exe -O1 -Wall -std=c99 -Wno-missing-braces -I include/ -L lib/ -lraylib -lopengl32 -lgdi32 -lwinmm
# or 
run.ps1; ./app.exe