# 📋 SQL Datasheet — Hoja de Referencia Rápida

> Tu cheat sheet para consultar cuando no recuerdes la sintaxis.
> Todos los ejemplos usan la tabla `accidentes` del curso.

---

## 🔤 Orden de las Cláusulas

SQL siempre sigue este orden. No puedes cambiarlo.

```sql
SELECT columnas          -- 1. ¿Qué quiero ver?
FROM tabla               -- 2. ¿De dónde?
WHERE condición          -- 3. ¿Qué filas? (filtro individual)
GROUP BY columnas        -- 4. ¿Cómo agrupo?
HAVING condición         -- 5. ¿Qué grupos? (filtro de grupo)
ORDER BY columna         -- 6. ¿En qué orden?
LIMIT cantidad;          -- 7. ¿Cuántas filas?
```

> **Solo SELECT y FROM son obligatorios.** Todo lo demás es opcional.

---

## 1️⃣ SELECT — Elegir Columnas

```sql
-- Todas las columnas
SELECT * FROM accidentes LIMIT 5;

-- Columnas específicas
SELECT Nombre_de_Estado, Muertes FROM accidentes LIMIT 5;

-- Con alias (nombre personalizado)
SELECT Nombre_de_Estado AS estado, Muertes AS fallecidos
FROM accidentes LIMIT 5;

-- Valores únicos
SELECT DISTINCT Clima FROM accidentes;

-- Contar valores únicos
SELECT COUNT(DISTINCT Nombre_de_Estado) AS total_estados FROM accidentes;
```

---

## 2️⃣ WHERE — Filtrar Filas

### Operadores de Comparación

| Operador | Significado | Ejemplo |
|----------|-------------|---------|
| `=` | Igual a | `WHERE Clima = 'Rain'` |
| `!=` o `<>` | Diferente de | `WHERE Clima != 'Clear'` |
| `>` | Mayor que | `WHERE Muertes > 3` |
| `<` | Menor que | `WHERE Hora < 6` |
| `>=` | Mayor o igual | `WHERE Hora >= 18` |
| `<=` | Menor o igual | `WHERE Muertes <= 2` |

### Operadores Lógicos

```sql
-- AND: ambas condiciones
WHERE Clima = 'Rain' AND Hora >= 18

-- OR: al menos una condición
WHERE Nombre_de_Estado = 'Texas' OR Nombre_de_Estado = 'California'

-- NOT: niega la condición
WHERE NOT Clima = 'Clear'

-- Paréntesis: agrupa condiciones (¡SIEMPRE usarlos con AND + OR!)
WHERE Muertes > 2 AND (Clima = 'Rain' OR Clima = 'Snow')
```

### Operadores Especiales

```sql
-- IN: valor dentro de una lista
WHERE Nombre_de_Estado IN ('Texas', 'California', 'Florida')

-- NOT IN: valor fuera de la lista
WHERE Clima NOT IN ('Clear', 'Cloudy')

-- BETWEEN: valor en un rango (incluye extremos)
WHERE Hora BETWEEN 18 AND 23

-- LIKE: patrón de texto
WHERE Calle LIKE '%HIGHWAY%'    -- contiene "HIGHWAY"
WHERE Nombre_de_Estado LIKE 'New%'   -- empieza con "New"
WHERE Calle LIKE '_-65'         -- un carácter + "-65"

-- NOT LIKE: no coincide con el patrón
WHERE Calle NOT LIKE '%INTERSTATE%'

-- IS NULL / IS NOT NULL: valores vacíos
WHERE Nombre_Ciudad IS NOT NULL
```

### Comodines de LIKE

| Comodín | Significado | Ejemplo | Coincide con |
|---------|-------------|---------|-------------|
| `%` | Cualquier cantidad de caracteres | `'Ca%'` | California, Carolina |
| `_` | Exactamente un carácter | `'_exas'` | Texas |

---

## 3️⃣ ORDER BY — Ordenar Resultados

```sql
-- Ascendente (A→Z, 0→9) — predeterminado
ORDER BY Nombre_de_Estado ASC

-- Descendente (Z→A, 9→0)
ORDER BY Muertes DESC

-- Múltiples columnas (ordena por la primera; si empata, por la segunda)
ORDER BY Nombre_de_Estado ASC, Muertes DESC
```

---

## 4️⃣ GROUP BY — Agrupar Filas

```sql
-- Contar accidentes por estado
SELECT Nombre_de_Estado, COUNT(*) AS total
FROM accidentes
GROUP BY Nombre_de_Estado;

-- Agrupar por múltiples columnas
SELECT Nombre_de_Estado, Clima, COUNT(*) AS total
FROM accidentes
GROUP BY Nombre_de_Estado, Clima;
```

> ⚠️ **Regla**: En SELECT solo puedes poner columnas del GROUP BY + funciones de agregación.

---

## 5️⃣ Funciones de Agregación

| Función | Qué hace | Ejemplo |
|---------|----------|---------|
| `COUNT(*)` | Cuenta filas | `SELECT COUNT(*) FROM accidentes` |
| `COUNT(col)` | Cuenta valores no nulos | `SELECT COUNT(Nombre_Ciudad) FROM accidentes` |
| `SUM(col)` | Suma valores | `SELECT SUM(Muertes) FROM accidentes` |
| `AVG(col)` | Promedio | `SELECT AVG(Muertes) FROM accidentes` |
| `MIN(col)` | Valor mínimo | `SELECT MIN(Hora) FROM accidentes` |
| `MAX(col)` | Valor máximo | `SELECT MAX(Muertes) FROM accidentes` |

```sql
-- Todas juntas
SELECT 
    COUNT(*)                   AS total,
    SUM(Muertes)               AS suma,
    ROUND(AVG(Muertes), 2)     AS promedio,
    MIN(Muertes)               AS minimo,
    MAX(Muertes)               AS maximo
FROM accidentes;
```

---

## 6️⃣ HAVING — Filtrar Grupos

```sql
-- Solo estados con más de 1000 accidentes
SELECT Nombre_de_Estado, COUNT(*) AS total
FROM accidentes
GROUP BY Nombre_de_Estado
HAVING COUNT(*) > 1000;

-- Solo climas con promedio de muertes > 1.1
SELECT Clima, ROUND(AVG(Muertes), 2) AS promedio
FROM accidentes
GROUP BY Clima
HAVING AVG(Muertes) > 1.1;
```

> **WHERE** filtra filas **antes** de agrupar.
> **HAVING** filtra grupos **después** de agrupar.

---

## 7️⃣ CASE WHEN — Crear Categorías

```sql
-- Básico
SELECT 
    CASE
        WHEN Hora BETWEEN 6 AND 11  THEN 'Mañana'
        WHEN Hora BETWEEN 12 AND 17 THEN 'Tarde'
        WHEN Hora BETWEEN 18 AND 23 THEN 'Noche'
        ELSE 'Madrugada'
    END AS periodo
FROM accidentes;

-- Contar con condición (CASE dentro de SUM)
SELECT 
    SUM(CASE WHEN Clima = 'Rain' THEN 1 ELSE 0 END) AS con_lluvia,
    SUM(CASE WHEN Clima = 'Clear' THEN 1 ELSE 0 END) AS cielo_despejado
FROM accidentes;
```

---

## 8️⃣ Columnas Calculadas

```sql
-- Operaciones aritméticas
SELECT Personas - Muertes AS sobrevivientes FROM accidentes;

-- Porcentaje
SELECT ROUND(CAST(Muertes AS REAL) / Personas * 100, 1) AS pct
FROM accidentes WHERE Personas > 0;

-- Concatenar textos
SELECT Nombre_Ciudad || ', ' || Nombre_de_Estado AS ubicacion
FROM accidentes;
```

---

## 9️⃣ Subconsultas

```sql
-- En WHERE (un valor)
SELECT * FROM accidentes
WHERE Muertes > (SELECT AVG(Muertes) FROM accidentes);

-- En WHERE con IN (una lista)
SELECT * FROM accidentes
WHERE Nombre_de_Estado IN (
    SELECT Nombre_de_Estado FROM accidentes
    GROUP BY Nombre_de_Estado
    ORDER BY COUNT(*) DESC LIMIT 5
);

-- Como porcentaje del total
SELECT 
    Nombre_de_Estado,
    COUNT(*) AS total,
    ROUND(100.0 * COUNT(*) / (SELECT COUNT(*) FROM accidentes), 2) AS pct
FROM accidentes
GROUP BY Nombre_de_Estado
ORDER BY pct DESC LIMIT 10;
```

---

## 🔧 Funciones Útiles

| Función | Qué hace | Ejemplo |
|---------|----------|---------|
| `ROUND(n, d)` | Redondea `n` a `d` decimales | `ROUND(3.14159, 2)` → `3.14` |
| `CAST(col AS tipo)` | Convierte tipo de dato | `CAST(Muertes AS REAL)` |
| `UPPER(texto)` | Convierte a MAYÚSCULAS | `UPPER('hola')` → `'HOLA'` |
| `LOWER(texto)` | Convierte a minúsculas | `LOWER('HOLA')` → `'hola'` |
| `LENGTH(texto)` | Longitud del texto | `LENGTH('SQL')` → `3` |
| `TRIM(texto)` | Quita espacios al inicio y final | `TRIM('  hola  ')` → `'hola'` |
| `REPLACE(t, a, b)` | Reemplaza `a` por `b` en `t` | `REPLACE('abc', 'b', 'X')` → `'aXc'` |
| `SUBSTR(t, i, n)` | Subcadena desde posición `i`, `n` caracteres | `SUBSTR('SQL', 1, 2)` → `'SQ'` |
| `COALESCE(a, b)` | Retorna el primer valor no nulo | `COALESCE(NULL, 'N/A')` → `'N/A'` |
| `ABS(n)` | Valor absoluto | `ABS(-5)` → `5` |
| `printf(fmt, v)` | Formatea un valor | `printf('%02d', 5)` → `'05'` |

---

## ⚡ Patrones Comunes para Análisis

### Top N
```sql
SELECT col, COUNT(*) AS total FROM tabla
GROUP BY col ORDER BY total DESC LIMIT 10;
```

### Distribución porcentual
```sql
SELECT col,
    COUNT(*) AS total,
    ROUND(100.0 * COUNT(*) / (SELECT COUNT(*) FROM tabla), 1) AS pct
FROM tabla GROUP BY col ORDER BY pct DESC;
```

### Comparar categorías
```sql
SELECT categoria,
    COUNT(*) AS total,
    SUM(valor) AS suma,
    ROUND(AVG(valor), 2) AS promedio
FROM tabla GROUP BY categoria ORDER BY total DESC;
```

### Contar condicionalmente
```sql
SELECT 
    SUM(CASE WHEN condicion THEN 1 ELSE 0 END) AS cumple,
    SUM(CASE WHEN NOT condicion THEN 1 ELSE 0 END) AS no_cumple
FROM tabla;
```

---

## 🚫 Errores Comunes

| Error | Problema | Solución |
|-------|----------|----------|
| `no such column` | Nombre de columna mal escrito | Revisa mayúsculas y guiones bajos |
| `no such table` | Tabla no existe o no elegiste la BD | Verifica que seleccionaste `accidentes_usa_2022.db` |
| `near "X": syntax error` | Falta coma, paréntesis o punto y coma | Revisa la sintaxis alrededor de "X" |
| `misuse of aggregate` | Columna sin GROUP BY junto a COUNT/SUM | Agrega la columna al GROUP BY |
| Resultados inesperados con OR | Falta de paréntesis | Agrupa condiciones con `()` |
| `'Texas'` vs `"Texas"` | Comillas incorrectas | Usa comillas **simples** para valores de texto |
