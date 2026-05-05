-- ============================================================================
-- 📘 LECCIÓN 05: Funciones de Agregación
-- ============================================================================
--
-- Ya conoces COUNT(*) para contar filas. Pero SQL tiene más funciones para
-- hacer CÁLCULOS sobre grupos de datos:
--
--   COUNT(*)  → Cuenta cuántas filas hay
--   SUM()     → Suma todos los valores
--   AVG()     → Calcula el promedio (average en inglés)
--   MIN()     → Encuentra el valor más pequeño
--   MAX()     → Encuentra el valor más grande
--
-- Estas se llaman "funciones de agregación" porque AGREGAN (resumen)
-- muchos valores en uno solo.
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  ANALOGÍA: Imagina que tienes un grupo de números:          │
-- │                                                             │
-- │  Muertes: [1, 3, 1, 2, 5, 1, 1, 4, 2, 1]                  │
-- │                                                             │
-- │  COUNT = 10  (hay 10 números)                               │
-- │  SUM   = 21  (1+3+1+2+5+1+1+4+2+1)                         │
-- │  AVG   = 2.1 (21 ÷ 10)                                     │
-- │  MIN   = 1   (el más pequeño)                               │
-- │  MAX   = 5   (el más grande)                                │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: Resumen general del dataset
-- ---------------------------------------------------------------------------
-- Podemos usar varias funciones de agregación en un solo SELECT.

SELECT 
    COUNT(*)        AS total_accidentes,
    SUM(Muertes)    AS total_muertes,
    AVG(Muertes)    AS promedio_muertes,
    MIN(Muertes)    AS minimo_muertes,
    MAX(Muertes)    AS maximo_muertes
FROM accidentes;

-- 💡 Cada accidente en este dataset tuvo al menos 1 muerte.
--    El promedio te dice cuántas muertes hubo EN PROMEDIO por accidente.


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: Total de muertes por estado
-- ---------------------------------------------------------------------------
-- "¿Cuáles son los estados con más muertes totales?"
--
-- SUM(Muertes) suma todas las muertes de cada grupo (estado).

SELECT 
    Nombre_de_Estado,
    COUNT(*)       AS total_accidentes,
    SUM(Muertes)   AS total_muertes
FROM accidentes
GROUP BY Nombre_de_Estado
ORDER BY total_muertes DESC
LIMIT 10;

-- 📊 ¿Cuáles son los 3 estados más peligrosos?


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: Promedio de muertes por estado
-- ---------------------------------------------------------------------------
-- "¿En qué estados los accidentes son más graves EN PROMEDIO?"
--
-- Esto es diferente al total. Un estado puede tener pocos accidentes
-- pero cada uno ser muy grave.

SELECT 
    Nombre_de_Estado,
    COUNT(*)              AS total_accidentes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes,
    MAX(Muertes)          AS peor_accidente
FROM accidentes
GROUP BY Nombre_de_Estado
ORDER BY promedio_muertes DESC
LIMIT 15;

-- 📝 NOTA: ROUND(número, 2) redondea a 2 decimales.
--    Sin ROUND, el promedio tendría muchos decimales.


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: Estadísticas por mes
-- ---------------------------------------------------------------------------
-- "¿Cuál es el mes más peligroso del año?"

SELECT 
    Mes,
    Nombre_Mes,
    COUNT(*)           AS total_accidentes,
    SUM(Muertes)       AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes,
    MAX(Muertes)       AS peor_accidente
FROM accidentes
GROUP BY Mes, Nombre_Mes
ORDER BY Mes;


-- ---------------------------------------------------------------------------
-- EJEMPLO 5: Estadísticas por hora del día
-- ---------------------------------------------------------------------------
-- "¿A qué hora del día los accidentes son más mortales?"

SELECT 
    Hora,
    COUNT(*)           AS total_accidentes,
    SUM(Muertes)       AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
GROUP BY Hora
ORDER BY Hora;

-- 🔍 Compara las horas con más ACCIDENTES vs las horas con mayor PROMEDIO.
--    ¿Son las mismas?


-- ---------------------------------------------------------------------------
-- EJEMPLO 6: Comparación Rural vs Urbano
-- ---------------------------------------------------------------------------
-- "¿Dónde son más graves los accidentes, en zona rural o urbana?"

SELECT 
    Rural_o_Urbano,
    COUNT(*)                AS total_accidentes,
    SUM(Muertes)            AS total_muertes,
    ROUND(AVG(Muertes), 2)  AS promedio_muertes,
    MAX(Muertes)            AS peor_accidente,
    SUM(Peatones)           AS total_peatones
FROM accidentes
GROUP BY Rural_o_Urbano;


-- ---------------------------------------------------------------------------
-- EJEMPLO 7: Promedio de vehículos involucrados por tipo de accidente
-- ---------------------------------------------------------------------------
-- "¿Cuántos vehículos se involucran en promedio según el tipo de accidente?"

SELECT 
    Tipo_de_Accidente,
    COUNT(*)                           AS total_accidentes,
    ROUND(AVG(Vehiculos_automotores), 2) AS promedio_vehiculos,
    ROUND(AVG(Personas), 2)             AS promedio_personas,
    ROUND(AVG(Muertes), 2)             AS promedio_muertes
FROM accidentes
GROUP BY Tipo_de_Accidente
ORDER BY total_accidentes DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 8: Estadísticas por clima
-- ---------------------------------------------------------------------------
-- "¿Qué condición climática tiene los accidentes más graves?"

SELECT 
    Clima,
    COUNT(*)                AS total_accidentes,
    SUM(Muertes)            AS total_muertes,
    ROUND(AVG(Muertes), 2)  AS promedio_muertes,
    MAX(Muertes)            AS peor_accidente
FROM accidentes
GROUP BY Clima
ORDER BY total_accidentes DESC;


-- ============================================================================
-- 🧪 EJERCICIOS
-- ============================================================================

-- EJERCICIO 1:
-- ¿Cuál es el total de muertes y el promedio de muertes por cada condición
-- de luz (columna Luz)?
-- Ordena por total de muertes descendente.



-- EJERCICIO 2:
-- Para cada tipo de ruta (Nombre_Ruta), muestra:
-- - Total de accidentes
-- - Total de muertes
-- - Promedio de muertes (redondeado a 2 decimales)
-- - Máximo de muertes en un solo accidente
-- Ordena por total de muertes descendente.



-- EJERCICIO 3:
-- Muestra las estadísticas de accidentes por estado para Texas y California
-- solamente (usa WHERE con OR: WHERE Nombre_de_Estado = 'Texas' OR ...).
-- Incluye total accidentes, total muertes, promedio muertes.



-- EJERCICIO 4:
-- ¿Cuál es el promedio de personas involucradas en accidentes
-- por cada condición de clima? Ordena por promedio descendente.



-- EJERCICIO 5:
-- Para cada hora del día, calcula el MIN y MAX de muertes.
-- ¿Hay alguna hora donde el mínimo sea mayor que 1?
-- Ordena por hora ascendente.



-- EJERCICIO 6:
-- Calcula las estadísticas completas (COUNT, SUM, AVG, MIN, MAX de Muertes)
-- para los accidentes que involucraron peatones (Peatones >= 1).
-- No agrupes — muestra un solo resumen general.



-- EJERCICIO 7:
-- Para cada tipo de intersección (Tipo_Interseccion), muestra:
-- - Total de accidentes
-- - Promedio de vehículos automotores involucrados
-- - Promedio de muertes
-- Ordena por promedio de muertes descendente.



-- EJERCICIO 8 (Desafío):
-- Compara las estadísticas entre accidentes diurnos (Hora BETWEEN 6 AND 17)
-- y nocturnos (Hora < 6 OR Hora > 17). No uses CASE aquí — haz
-- DOS consultas separadas y compara los resultados manualmente.
-- Para cada una muestra: total accidentes, total muertes, promedio muertes.



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   COUNT(*)      → Cuenta filas
--   SUM(col)      → Suma valores
--   AVG(col)      → Promedio de valores
--   MIN(col)      → Valor mínimo
--   MAX(col)      → Valor máximo
--   ROUND(n, d)   → Redondea n a d decimales
--
-- Puedes usar VARIAS funciones en un solo SELECT:
--   SELECT COUNT(*) AS total, SUM(col) AS suma, AVG(col) AS promedio
--
-- ⚠️ RECUERDA: Las funciones de agregación resumen GRUPOS de filas
--   en un solo valor. Se usan con GROUP BY (o solas para todo el dataset).
--
-- ➡️ Siguiente: 06_filtros_avanzados.sql
-- ============================================================================
