-- ============================================================================
-- 🎓 LECCIÓN 09: Proyecto Final — Análisis Completo de Accidentes
-- ============================================================================
--
-- ¡Felicidades! Has aprendido todas las herramientas fundamentales de SQL.
-- Ahora es momento de usarlas todas juntas para hacer un análisis REAL.
--
-- Este proyecto te guiará para responder preguntas importantes sobre
-- seguridad vial en Estados Unidos usando los datos de 2022.
--
-- Cada sección tiene:
--   📋 La pregunta a responder
--   💡 Pistas de qué herramientas usar
--   📊 Espacio para que escribas tu consulta
--
-- ¡Intenta resolver cada pregunta TÚ MISMO antes de ver la solución!
--
-- ============================================================================


-- ============================================================================
-- PARTE 1: PANORAMA GENERAL
-- "¿Qué tan grande es el problema?"
-- ============================================================================

-- 📋 1.1: Resumen general del dataset
-- ¿Cuántos accidentes, muertes totales, y promedio de muertes hay?
-- ¿Cuál fue el accidente con más muertes?
-- ¿Cuántos estados, ciudades y condados diferentes hay?
-- 💡 Usa: COUNT, SUM, AVG, MAX, COUNT(DISTINCT)

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    COUNT(*)                              AS total_accidentes,
    SUM(Muertes)                          AS total_muertes,
    ROUND(AVG(Muertes), 2)                AS promedio_muertes_por_accidente,
    MAX(Muertes)                          AS peor_accidente_muertes,
    COUNT(DISTINCT Nombre_de_Estado)      AS estados_con_accidentes,
    COUNT(DISTINCT Nombre_Ciudad)         AS ciudades_afectadas
FROM accidentes;


-- 📋 1.2: Muertes por día
-- ¿Cuántas personas murieron POR DÍA en promedio en 2022?
-- 💡 Total de muertes / 365 días

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    ROUND(CAST(SUM(Muertes) AS REAL) / 365, 1) AS muertes_por_dia
FROM accidentes;


-- ============================================================================
-- PARTE 2: ANÁLISIS GEOGRÁFICO
-- "¿Dónde es más peligroso?"
-- ============================================================================

-- 📋 2.1: Top 10 estados más peligrosos
-- Ordénalos por total de muertes, mostrando también total de accidentes
-- y el promedio de muertes por accidente.

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Nombre_de_Estado,
    COUNT(*)                   AS total_accidentes,
    SUM(Muertes)               AS total_muertes,
    ROUND(AVG(Muertes), 2)     AS promedio_muertes,
    MAX(Muertes)               AS peor_accidente
FROM accidentes
GROUP BY Nombre_de_Estado
ORDER BY total_muertes DESC
LIMIT 10;


-- 📋 2.2: Las 15 ciudades con más accidentes fatales
-- (Excluye las que dicen "NOT APPLICABLE")

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Nombre_Ciudad,
    Nombre_de_Estado,
    COUNT(*)        AS total_accidentes,
    SUM(Muertes)    AS total_muertes
FROM accidentes
WHERE Nombre_Ciudad != 'NOT APPLICABLE'
GROUP BY Nombre_Ciudad, Nombre_de_Estado
ORDER BY total_accidentes DESC
LIMIT 15;


-- 📋 2.3: Rural vs Urbano — ¿Dónde es más peligroso?
-- Compara total de accidentes, muertes, promedio, y porcentaje de
-- accidentes con múltiples muertes.

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Rural_o_Urbano,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes,
    SUM(CASE WHEN Muertes >= 2 THEN 1 ELSE 0 END) AS accidentes_multiples_muertes,
    ROUND(100.0 * SUM(CASE WHEN Muertes >= 2 THEN 1 ELSE 0 END) / COUNT(*), 1) 
        AS pct_multiples_muertes
FROM accidentes
GROUP BY Rural_o_Urbano;


-- ============================================================================
-- PARTE 3: ANÁLISIS TEMPORAL
-- "¿Cuándo es más peligroso?"
-- ============================================================================

-- 📋 3.1: Muertes por mes
-- ¿Cuál es el mes más peligroso del año?

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Mes,
    Nombre_Mes,
    COUNT(*)        AS total_accidentes,
    SUM(Muertes)    AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
GROUP BY Mes, Nombre_Mes
ORDER BY Mes;


-- 📋 3.2: Perfil horario de accidentes
-- Clasifica las horas en periodos y analiza cuál es el más peligroso.

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    CASE
        WHEN Hora BETWEEN 6 AND 11  THEN '1. Mañana (6am-12pm)'
        WHEN Hora BETWEEN 12 AND 17 THEN '2. Tarde (12pm-6pm)'
        WHEN Hora BETWEEN 18 AND 23 THEN '3. Noche (6pm-12am)'
        ELSE '4. Madrugada (12am-6am)'
    END AS periodo,
    COUNT(*)                    AS total_accidentes,
    SUM(Muertes)                AS total_muertes,
    ROUND(AVG(Muertes), 2)     AS promedio_muertes,
    ROUND(100.0 * COUNT(*) / (SELECT COUNT(*) FROM accidentes), 1) AS pct_del_total
FROM accidentes
GROUP BY periodo
ORDER BY periodo;


-- 📋 3.3: La hora pico de accidentes fatales
-- ¿Cuáles son las 5 horas con más muertes?

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Hora,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes
FROM accidentes
GROUP BY Hora
ORDER BY total_muertes DESC
LIMIT 5;


-- ============================================================================
-- PARTE 4: ANÁLISIS DE CONDICIONES
-- "¿Qué factores aumentan el riesgo?"
-- ============================================================================

-- 📋 4.1: Impacto de la iluminación
-- ¿Cómo afecta la iluminación a la cantidad y gravedad de accidentes?

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Luz,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes,
    ROUND(100.0 * COUNT(*) / (SELECT COUNT(*) FROM accidentes), 1) AS pct_total
FROM accidentes
GROUP BY Luz
ORDER BY total_accidentes DESC;


-- 📋 4.2: Impacto del clima
-- ¿Qué condiciones climáticas están asociadas con más accidentes?

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Clima,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes,
    ROUND(AVG(Vehiculos_automotores), 2) AS promedio_vehiculos
FROM accidentes
GROUP BY Clima
ORDER BY total_accidentes DESC;


-- 📋 4.3: Combinaciones peligrosas de clima + luz
-- ¿Qué combinaciones de clima y luz son las más mortales?
-- (Solo las que tienen más de 100 accidentes)

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Clima,
    Luz,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
GROUP BY Clima, Luz
HAVING COUNT(*) > 100
ORDER BY promedio_muertes DESC;


-- ============================================================================
-- PARTE 5: CAUSAS DE ACCIDENTES
-- "¿Por qué ocurren los accidentes?"
-- ============================================================================

-- 📋 5.1: Las 10 causas de accidente más comunes
-- Muestra también el total de muertes y el promedio.

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Causa_del_Accidente,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes,
    MAX(Muertes) AS peor_caso
FROM accidentes
GROUP BY Causa_del_Accidente
ORDER BY total_accidentes DESC
LIMIT 10;


-- 📋 5.2: Peatones — ¿Dónde y cuándo es más peligroso ser peatón?

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Nombre_de_Estado,
    COUNT(*) AS accidentes_peatonales,
    SUM(Muertes) AS muertes_peatonales,
    ROUND(AVG(Hora), 0) AS hora_promedio
FROM accidentes
WHERE Peatones > 0
GROUP BY Nombre_de_Estado
ORDER BY accidentes_peatonales DESC
LIMIT 10;


-- 📋 5.3: Accidentes por tipo de calle
-- ¿Qué tipo de ruta es la más peligrosa?

-- TU CONSULTA:



-- ✅ SOLUCIÓN:
SELECT 
    Nombre_Ruta,
    Rural_o_Urbano,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
GROUP BY Nombre_Ruta, Rural_o_Urbano
ORDER BY total_accidentes DESC;


-- ============================================================================
-- PARTE 6: ANÁLISIS AVANZADO — DASHBOARD ESTATAL
-- "Crea un informe completo para un estado"
-- ============================================================================

-- 📋 6.1: Dashboard de Texas
-- Crea un análisis completo del estado de Texas que incluya:
-- - Resumen general (total accidentes, muertes, promedios)
-- - Top 5 ciudades más peligrosas
-- - Distribución por periodo del día
-- - Distribución por clima
-- - Top 5 causas de accidente

-- TU CONSULTAS (una para cada punto):



-- ✅ SOLUCIÓN:

-- 6.1a: Resumen general de Texas
SELECT 
    'Texas' AS estado,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes,
    MAX(Muertes) AS peor_accidente,
    COUNT(DISTINCT Nombre_Ciudad) AS ciudades_afectadas,
    SUM(Peatones) AS total_peatones_involucrados
FROM accidentes
WHERE Nombre_de_Estado = 'Texas';

-- 6.1b: Top 5 ciudades más peligrosas de Texas
SELECT 
    Nombre_Ciudad,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
  AND Nombre_Ciudad != 'NOT APPLICABLE'
GROUP BY Nombre_Ciudad
ORDER BY total_muertes DESC
LIMIT 5;

-- 6.1c: Distribución por periodo en Texas
SELECT 
    CASE
        WHEN Hora BETWEEN 6 AND 11  THEN '1. Mañana'
        WHEN Hora BETWEEN 12 AND 17 THEN '2. Tarde'
        WHEN Hora BETWEEN 18 AND 23 THEN '3. Noche'
        ELSE '4. Madrugada'
    END AS periodo,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
GROUP BY periodo
ORDER BY periodo;

-- 6.1d: Distribución por clima en Texas
SELECT 
    Clima,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
GROUP BY Clima
ORDER BY total_accidentes DESC;

-- 6.1e: Top 5 causas en Texas
SELECT 
    Causa_del_Accidente,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
GROUP BY Causa_del_Accidente
ORDER BY total_accidentes DESC
LIMIT 5;


-- ============================================================================
-- PARTE 7: PREGUNTAS ABIERTAS
-- ============================================================================
--
-- Ahora es tu turno. Usa todo lo que aprendiste para responder
-- estas preguntas. No hay solución incluida — ¡descúbrelo tú!
--
-- 📋 7.1: ¿Cuáles son los 5 estados con mayor porcentaje de accidentes
--          nocturnos (Hora >= 18 o Hora < 6)?
--
-- 📋 7.2: ¿En qué meses los accidentes involucran más peatones?
--
-- 📋 7.3: ¿Existe alguna relación entre el tipo de intersección y
--          la gravedad del accidente?
--
-- 📋 7.4: ¿Cuáles son las ciudades con más de 30 accidentes donde
--          el porcentaje de accidentes con lluvia es mayor al 15%?
--
-- 📋 7.5: Crea un "dashboard" completo para el estado donde TÚ quieras.
--          Analiza todas las dimensiones: tiempo, geografía, condiciones,
--          causas, y gravedad.
--


-- ============================================================================
-- 🎓 ¡FELICIDADES!
-- ============================================================================
--
-- Si llegaste hasta aquí, ya sabes:
--
--   ✅ SELECT, FROM, LIMIT         — Ver datos
--   ✅ WHERE                        — Filtrar datos
--   ✅ ORDER BY                     — Ordenar resultados
--   ✅ GROUP BY, COUNT              — Agrupar y contar
--   ✅ SUM, AVG, MIN, MAX           — Funciones de agregación
--   ✅ AND, OR, IN, BETWEEN, LIKE   — Filtros avanzados
--   ✅ HAVING, Subconsultas         — Análisis profundo
--   ✅ CASE WHEN, DISTINCT, AS      — Columnas calculadas
--
-- Estas son las herramientas que más se usan día a día en análisis de datos.
--
-- 📚 PRÓXIMOS PASOS:
--   - Aprende JOINs (unir múltiples tablas)
--   - Aprende CREATE TABLE e INSERT (crear tus propias tablas)
--   - Practica con otros datasets (Kaggle tiene miles gratis)
--   - Aprende a conectar SQL con Python (pandas + sqlite3)
--
-- ¡Buen trabajo! 💪
-- ============================================================================
