# Roadmap & Entorno de C (macOS)

Entorno de desarrollo moderno, modular y rápido para aprender y practicar C en macOS usando **Clang**, **Zed**, **AddressSanitizer** y **LLDB**.

---

## 🛠️ Estructura y Funcionamiento

El entorno está preparado tanto para **ejercicios independientes** (cada archivo `.c` con su propio `main`) como para programas modulares con librerías:

```text
c/
├── .clang-format        # Reglas de estilo y formateo (LLVM, 4 espacios)
├── .clangd              # Configuración del LSP (C17, flags estrictos)
├── .gitignore           # Exclusión de binarios y símbolos
├── .zed/
│   └── tasks.json       # Tareas integradas para Zed
├── Makefile             # Compilación multi-ejercicio con AddressSanitizer
├── include/             # Cabeceras compartidas (.h)
└── src/                 # Cada archivo .c genera su propio ejecutable en bin/
```

---

## 🚀 Comandos Rápidos en Terminal

| Comando | Acción |
| :--- | :--- |
| `make` o `make all` | Compila **todos** los ejercicios de `src/` en binarios independientes dentro de `bin/`. |
| `make run` | Ejecuta automáticamente el **último archivo `.c` modificado**. |
| `make run FILE=pitagoras` | Compila y ejecuta un ejercicio específico (acepta nombre o ruta). |
| `make lldb FILE=pitagoras` | Inicia **LLDB** directamente en el ejercicio indicado. |
| `make fmt` | Formatea todos los `.c` y `.h` usando `clang-format`. |
| `make clean` | Limpia los binarios en `bin/` y objetos en `build/`. |

---

## ⚡ Tareas en Zed (`Cmd + Shift + P` -> `task: spawn`)

1. **`C: Run Active File`**: Compila y corre el archivo que tengas abierto actualmente en el editor (usando `$ZED_FILE`).
2. **`C: Build All Exercises`**: Compila todos los `.c` de la carpeta `src/`.
3. **`C: Debug Active File (LLDB)`**: Abre el depurador LLDB para el archivo activo.
4. **`C: Format Code`**: Aplica `clang-format` a todo el código.
5. **`C: Clean Binaries`**: Limpia los ejecutables compilados.
