# 🗃️ Curso de SQL para Análisis de Datos

## Bienvenido

Este curso te enseñará **SQL desde cero**. No necesitas saber programar — solo necesitas
curiosidad y ganas de aprender.

SQL (Structured Query Language) es el lenguaje que se usa para **hablar con bases de datos**.
Piensa en una base de datos como una hoja de Excel gigante, y SQL como las instrucciones que
le das para encontrar, filtrar y analizar información.

> **¿Por qué aprender SQL?**
> Es una de las habilidades más demandadas en análisis de datos, ciencia de datos, e
> ingeniería de software. Con SQL puedes responder preguntas como:
> - *"¿Cuántos accidentes ocurrieron en California?"*
> - *"¿A qué hora del día hay más accidentes fatales?"*
> - *"¿Cuáles son los estados más peligrosos para manejar?"*

---

## 📊 El Dataset

Trabajaremos con un dataset real: **Accidentes de tránsito fatales en Estados Unidos (2022)**.
Contiene **39,221 registros** del sistema FARS (Fatality Analysis Reporting System) del
Departamento de Transporte de EE.UU.

Cada fila representa un accidente donde al menos una persona falleció.

---

## 🛠️ Configuración Inicial

### Paso 1: Instalar la extensión de SQLite

1. Abre **VS Code**
2. Ve a **Extensiones** (Ctrl+Shift+X / Cmd+Shift+X)
3. Busca **"SQLite"** por **alexcvzz**
4. Haz clic en **Instalar**

### Paso 2: Cómo ejecutar las consultas

En cada lección encontrarás archivos `.sql`. Para ejecutar una consulta:

1. Abre el archivo `.sql` de la lección
2. **Selecciona** la consulta que quieres ejecutar (una consulta termina en `;`)
3. Presiona `Cmd+Shift+P` (Mac) o `Ctrl+Shift+P` (Windows)
4. Escribe **"SQLite: Run Selected Query"** y presiona Enter
5. Te pedirá seleccionar una base de datos → elige `accidentes_usa_2022.db`
6. ¡Los resultados aparecerán en una tabla abajo!

> **💡 Tip:** También puedes hacer clic derecho en el texto seleccionado y elegir
> "Run Selected Query".

### Paso 3: Verificar que todo funciona

Abre el archivo `lecciones/01_tu_primera_consulta.sql` y ejecuta la primera consulta.
Si ves una tabla con datos, ¡todo está listo!

---

## 📚 Lecciones

El curso está dividido en lecciones progresivas. **Sigue el orden** — cada lección
construye sobre la anterior.

| #  | Lección | Qué aprenderás |
|----|---------|-----------------|
| 01 | [Tu Primera Consulta](lecciones/01_tu_primera_consulta.sql) | SELECT, FROM, LIMIT — cómo pedir datos |
| 02 | [Filtrando Datos](lecciones/02_filtrando_datos.sql) | WHERE — cómo buscar datos específicos |
| 03 | [Ordenando Resultados](lecciones/03_ordenando_resultados.sql) | ORDER BY — cómo organizar resultados |
| 04 | [Contando y Agrupando](lecciones/04_contando_y_agrupando.sql) | COUNT, GROUP BY — resúmenes de datos |
| 05 | [Funciones de Agregación](lecciones/05_funciones_agregacion.sql) | SUM, AVG, MIN, MAX — cálculos sobre datos |
| 06 | [Filtros Avanzados](lecciones/06_filtros_avanzados.sql) | AND, OR, IN, BETWEEN, LIKE — filtros poderosos |
| 07 | [HAVING y Subconsultas](lecciones/07_having_y_subconsultas.sql) | HAVING, subconsultas — análisis más profundo |
| 08 | [Columnas Calculadas y Alias](lecciones/08_columnas_calculadas.sql) | AS, CASE, operaciones — crear nuevas columnas |
| 09 | [Proyecto Final](lecciones/09_proyecto_final.sql) | Análisis completo de accidentes |

---

## 🗂️ Estructura del Proyecto

```
sql/
├── README.md                 ← Estás aquí
├── datasets/
│   ├── accidentes_usa_2022.csv   ← Datos originales
│   └── accidentes_usa_2022.db    ← Base de datos SQLite
├── lecciones/
│   ├── 01_tu_primera_consulta.sql
│   ├── 02_filtrando_datos.sql
│   ├── 03_ordenando_resultados.sql
│   ├── 04_contando_y_agrupando.sql
│   ├── 05_funciones_agregacion.sql
│   ├── 06_filtros_avanzados.sql
│   ├── 07_having_y_subconsultas.sql
│   ├── 08_columnas_calculadas.sql
│   └── 09_proyecto_final.sql
└── referencia/
    └── diccionario_columnas.md   ← Qué significa cada columna
```

---

## 📖 Diccionario de Columnas

Consulta el [Diccionario de Columnas](referencia/diccionario_columnas.md) para entender
qué significa cada columna del dataset.

---

## 💪 Consejos para Aprender

1. **Escribe cada consulta tú mismo** — no copies y pegues. Escribir te ayuda a memorizar.
2. **Experimenta** — cambia valores, agrega condiciones, rompe cosas. Así se aprende.
3. **Lee los errores** — si algo falla, el error te dice qué salió mal.
4. **Ve en orden** — cada lección asume que entendiste las anteriores.
5. **No memorices, entiende** — SQL es lógico. Si entiendes la lógica, no necesitas memorizar.
