# Roadmap & Entorno de C (macOS)

Entorno de desarrollo moderno, rápido y minimalista para programar en C usando **Clang**, **Zed**, **AddressSanitizer** y **LLDB**.

---

## 🛠️ Estructura del Proyecto

```text
c/
├── .clang-format        # Reglas de estilo y formateo automático
├── .clangd              # Configuración del LSP (diagnósticos, C17, flags)
├── .gitignore           # Exclusión de binarios y símbolos temporales
├── .zed/
│   └── tasks.json       # Tareas de compilación y ejecución integradas en Zed
├── Makefile             # Automatización de compilación con ASan
├── include/             # Archivos de cabecera (.h)
│   └── utils.h
└── src/                 # Código fuente (.c)
    ├── main.c
    └── utils.c
```

---

## 🚀 Comandos Rápidos

| Comando | Acción |
| :--- | :--- |
| `make` o `make run` | Compila en modo depuración (con **AddressSanitizer**) y ejecuta el binario. |
| `make release` | Compila la versión optimizada para producción (`-O3`). |
| `make lldb` | Compila e inicia la depuración paso a paso con **LLDB**. |
| `make fmt` | Aplica el formateo automático con `clang-format` a todos los `.c` y `.h`. |
| `make check` | Verifica si el código cumple las reglas de formato sin modificar archivos. |
| `make clean` | Elimina las carpetas `build/` y `bin/`. |

---

## 🧠 Depuración y Manejo de Memoria

### 1. AddressSanitizer (Detección de Fugas y Falsos Punteros)
Por defecto, el `Makefile` compila con `-fsanitize=address,undefined`. Si accedes a un índice fuera del arreglo, usas memoria liberada o tienes un memory leak, la terminal imprimirá el informe del error y la línea exacta.

### 2. Comandos Esenciales de LLDB
Si necesitas pausar la ejecución e inspeccionar variables:
```bash
make lldb
(lldb) breakpoint set --name main    # O simplemente: b main
(lldb) run                           # Inicia el programa
(lldb) n                             # Next (siguiente línea)
(lldb) s                             # Step in (entrar a la función)
(lldb) p variable_nombre             # Imprime el valor de una variable
(lldb) frame variable                # Muestra todas las variables del scope actual
(lldb) continue                      # Continuar ejecución
(lldb) quit                          # Salir de LLDB
```

---

## ⚡ Integración con Zed
- **Autocompletado y Tipado**: Controlado automáticamente por `clangd` (usando `.clangd`).
- **Formateo al Guardar**: Configurado mediante `clang-format` (basado en `.clang-format`).
- **Tareas**: Ejecuta las tareas configuradas desde la paleta de comandos de Zed (`Cmd + Shift + P` -> `task: spawn`).
