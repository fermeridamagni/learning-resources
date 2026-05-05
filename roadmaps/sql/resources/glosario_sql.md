# 📖 Glosario de Términos SQL

> Definiciones claras y simples de todos los conceptos que aparecen en el curso.
> Están ordenados alfabéticamente para que puedas buscar rápido.

---

### A

**Agregación (Aggregation)**
Proceso de resumir muchas filas en un solo valor. Por ejemplo, sumar todas las muertes de un estado para obtener un total. Las funciones de agregación son: `COUNT`, `SUM`, `AVG`, `MIN`, `MAX`.

**Alias (AS)**
Un "apodo" que le das a una columna o tabla para que el resultado sea más legible. Se escribe con la palabra `AS`.
```sql
SELECT COUNT(*) AS total_accidentes   -- "total_accidentes" es el alias
```

**AND**
Operador lógico que combina dos condiciones. Ambas deben ser verdaderas para que la fila se incluya.
```sql
WHERE Clima = 'Rain' AND Hora >= 18   -- lluvia Y de noche
```

**ASC (Ascendente)**
Orden de menor a mayor (A→Z, 0→9). Es el orden predeterminado de `ORDER BY`.
```sql
ORDER BY Nombre_de_Estado ASC
```

**AVG (Average / Promedio)**
Función de agregación que calcula el promedio (media aritmética) de una columna numérica.
```sql
SELECT AVG(Muertes) FROM accidentes   -- promedio de muertes por accidente
```

---

### B

**Base de datos (Database)**
Un archivo organizado que almacena datos en tablas. En este curso usamos SQLite, donde la base de datos es un solo archivo `.db`. En el mundo real, las bases de datos pueden ser enormes y vivir en servidores.

**BETWEEN**
Operador que filtra valores dentro de un rango, incluyendo ambos extremos.
```sql
WHERE Hora BETWEEN 18 AND 23   -- de 18 a 23 (incluye 18 y 23)
```

---

### C

**CASE WHEN**
Estructura condicional que permite crear categorías o valores personalizados. Funciona como un "si esto, entonces aquello".
```sql
CASE
    WHEN Hora < 12 THEN 'Mañana'
    WHEN Hora < 18 THEN 'Tarde'
    ELSE 'Noche'
END
```

**CAST**
Función que convierte un valor de un tipo de dato a otro. Útil para evitar divisiones enteras.
```sql
CAST(Muertes AS REAL)   -- convierte de entero a decimal
```

**Cláusula (Clause)**
Cada parte de una consulta SQL. Por ejemplo, `SELECT`, `FROM`, `WHERE`, `GROUP BY`, `ORDER BY` y `LIMIT` son cláusulas.

**Columna (Column)**
Un campo de datos en una tabla. Cada columna tiene un nombre y un tipo. Por ejemplo, `Muertes` es una columna de tipo INTEGER. Es el equivalente a una columna en Excel.

**Consulta (Query)**
Una instrucción que le das a la base de datos para obtener, modificar o eliminar datos. En este curso todas nuestras consultas son de lectura (`SELECT`).

**COUNT**
Función de agregación que cuenta cuántas filas hay (o cuántos valores no nulos tiene una columna).
```sql
SELECT COUNT(*) FROM accidentes           -- cuenta todas las filas
SELECT COUNT(DISTINCT Clima) FROM accidentes  -- cuenta climas diferentes
```

---

### D

**Dataset**
Un conjunto de datos organizados, generalmente en formato de tabla. Nuestro dataset contiene 39,221 accidentes de tránsito.

**DESC (Descendente)**
Orden de mayor a menor (Z→A, 9→0). Se usa con `ORDER BY`.
```sql
ORDER BY Muertes DESC   -- del que más muertes tuvo al que menos
```

**DISTINCT**
Palabra clave que elimina duplicados. Solo muestra valores únicos.
```sql
SELECT DISTINCT Clima FROM accidentes   -- cada clima aparece una sola vez
```

---

### F

**Fila (Row / Record)**
Una entrada individual en una tabla. Cada fila representa un accidente en nuestro dataset. Es el equivalente a una fila en Excel.

**Filtrar (Filter)**
Seleccionar solo las filas que cumplen cierta condición. Se hace con `WHERE` o `HAVING`.

**FROM**
Cláusula que indica de qué tabla se van a obtener los datos.
```sql
SELECT * FROM accidentes   -- "de la tabla accidentes"
```

**Función (Function)**
Una operación predefinida que realiza un cálculo. Puede ser de agregación (`COUNT`, `SUM`) o escalar (`ROUND`, `UPPER`, `LENGTH`).

---

### G

**GROUP BY**
Cláusula que agrupa filas que tienen el mismo valor en una o más columnas. Siempre se usa con funciones de agregación.
```sql
SELECT Clima, COUNT(*) FROM accidentes GROUP BY Clima
-- crea un grupo por cada clima diferente y cuenta cuántos hay en cada uno
```

---

### H

**HAVING**
Cláusula que filtra grupos después de que `GROUP BY` los ha creado. Es como un `WHERE` pero para grupos.
```sql
HAVING COUNT(*) > 100   -- solo grupos con más de 100 filas
```

> **WHERE** filtra filas individuales → **HAVING** filtra grupos.

---

### I

**IN**
Operador que verifica si un valor está dentro de una lista. Es un atajo para múltiples condiciones `OR`.
```sql
WHERE Nombre_de_Estado IN ('Texas', 'California', 'Florida')
-- equivale a: estado = 'Texas' OR estado = 'California' OR estado = 'Florida'
```

**INTEGER**
Tipo de dato que almacena números enteros (sin decimales). Ejemplo: `1`, `42`, `-3`.

---

### L

**LIKE**
Operador para buscar patrones de texto. Usa `%` (cualquier cantidad de caracteres) y `_` (exactamente un carácter).
```sql
WHERE Calle LIKE '%HIGHWAY%'     -- contiene "HIGHWAY"
WHERE Nombre_de_Estado LIKE 'C%' -- empieza con "C"
```

**LIMIT**
Cláusula que restringe cuántas filas se devuelven. Muy útil para ver solo una muestra de los datos.
```sql
LIMIT 10   -- solo muestra 10 filas
```

---

### M

**MAX**
Función de agregación que retorna el valor más grande de una columna.
```sql
SELECT MAX(Muertes) FROM accidentes   -- el accidente con más muertes
```

**MIN**
Función de agregación que retorna el valor más pequeño de una columna.
```sql
SELECT MIN(Hora) FROM accidentes   -- la hora más temprana registrada
```

---

### N

**NOT**
Operador que niega una condición. Invierte verdadero a falso y viceversa.
```sql
WHERE NOT Clima = 'Clear'         -- todo lo que NO sea "Clear"
WHERE Clima NOT IN ('Clear', 'Cloudy')  -- ni "Clear" ni "Cloudy"
WHERE Calle NOT LIKE '%HIGHWAY%'  -- no contiene "HIGHWAY"
```

**NULL**
Valor especial que significa "dato ausente" o "desconocido". No es lo mismo que cero o texto vacío. Para verificar NULL se usa `IS NULL` o `IS NOT NULL`.
```sql
WHERE Nombre_Ciudad IS NOT NULL   -- solo filas donde hay ciudad
```

---

### O

**Operador (Operator)**
Símbolo o palabra que realiza una comparación o cálculo. Ejemplos: `=`, `>`, `AND`, `LIKE`, `IN`, `+`, `-`.

**OR**
Operador lógico que combina condiciones. Basta con que una sea verdadera.
```sql
WHERE Clima = 'Rain' OR Clima = 'Snow'   -- lluvia O nieve
```

**ORDER BY**
Cláusula que ordena los resultados. Por defecto es ascendente (`ASC`). Usa `DESC` para descendente.
```sql
ORDER BY Muertes DESC   -- de mayor a menor
ORDER BY Nombre_de_Estado ASC, Muertes DESC   -- por estado A-Z, luego muertes ↓
```

---

### P

**Primary Key (Clave Primaria)**
Columna (o conjunto de columnas) que identifica de forma única cada fila de una tabla. En nuestro dataset, la combinación de `Estado` + `Numero_de_Caso` actúa como identificador único.

**Punto y coma (;)**
Carácter que marca el final de una consulta SQL. Cada consulta debe terminar con `;`.

---

### R

**REAL**
Tipo de dato que almacena números con decimales (números de punto flotante). Ejemplo: `3.14`, `34.667`.

**ROUND**
Función que redondea un número a la cantidad de decimales indicada.
```sql
ROUND(3.14159, 2)   -- resultado: 3.14
ROUND(AVG(Muertes), 2)   -- promedio redondeado a 2 decimales
```

---

### S

**SELECT**
Cláusula principal de SQL. Indica qué columnas o valores quieres ver en el resultado.
```sql
SELECT Nombre_de_Estado, Muertes FROM accidentes
SELECT * FROM accidentes           -- * = todas las columnas
SELECT COUNT(*) FROM accidentes    -- un valor calculado
```

**SQL (Structured Query Language)**
Lenguaje estándar para comunicarse con bases de datos relacionales. Se pronuncia "ese-cu-ele" o "síquel" (del inglés "sequel"). Fue creado en los años 70 y sigue siendo el lenguaje más usado para datos.

**SQLite**
Motor de base de datos ligero que guarda todo en un solo archivo `.db`. Es perfecto para aprender porque no requiere instalar un servidor. Se usa en millones de aplicaciones: tu teléfono, tu navegador, y muchas apps lo usan internamente.

**Subconsulta (Subquery)**
Una consulta dentro de otra consulta. La subconsulta se ejecuta primero y su resultado se usa en la consulta principal.
```sql
WHERE Muertes > (SELECT AVG(Muertes) FROM accidentes)
-- primero calcula el promedio, luego filtra los que lo superan
```

**SUM**
Función de agregación que suma todos los valores de una columna.
```sql
SELECT SUM(Muertes) FROM accidentes   -- total de muertes en todo el dataset
```

---

### T

**Tabla (Table)**
Estructura que almacena datos en filas y columnas, similar a una hoja de cálculo. Nuestra tabla `accidentes` tiene 45 columnas y 39,221 filas.

**TEXT**
Tipo de dato que almacena cadenas de texto (palabras, frases, etc.). Los valores de texto siempre van entre comillas simples: `'California'`.

**Tipo de dato (Data Type)**
Define qué clase de valor puede almacenar una columna. Los principales en SQLite son:
- `INTEGER` — Números enteros
- `REAL` — Números con decimales
- `TEXT` — Texto

---

### W

**WHERE**
Cláusula que filtra filas individuales según una condición. Solo las filas que cumplen la condición se incluyen en el resultado.
```sql
WHERE Nombre_de_Estado = 'Texas'   -- solo filas de Texas
WHERE Muertes > 3                  -- solo accidentes con más de 3 muertes
```

**Wildcard (Comodín)**
Caracteres especiales usados con `LIKE` para representar patrones:
- `%` — Cualquier cantidad de caracteres (incluyendo cero)
- `_` — Exactamente un carácter

---

## 🗺️ Mapa Conceptual

```
SQL
├── Consultar datos
│   ├── SELECT ← qué columnas
│   ├── FROM   ← de qué tabla
│   └── LIMIT  ← cuántas filas
│
├── Filtrar
│   ├── WHERE   ← filas individuales
│   │   ├── =, !=, >, <, >=, <=
│   │   ├── AND, OR, NOT
│   │   ├── IN, NOT IN
│   │   ├── BETWEEN
│   │   ├── LIKE, NOT LIKE
│   │   └── IS NULL, IS NOT NULL
│   │
│   └── HAVING  ← grupos
│
├── Agrupar y resumir
│   ├── GROUP BY ← crear grupos
│   └── Funciones de agregación
│       ├── COUNT(*)
│       ├── SUM()
│       ├── AVG()
│       ├── MIN()
│       └── MAX()
│
├── Ordenar
│   └── ORDER BY ← ASC / DESC
│
├── Transformar
│   ├── CASE WHEN ← categorías
│   ├── AS        ← alias
│   ├── DISTINCT  ← valores únicos
│   ├── CAST      ← conversión de tipo
│   ├── ROUND     ← redondeo
│   └── ||        ← concatenar texto
│
└── Avanzado
    └── Subconsultas ← consulta dentro de consulta
```
