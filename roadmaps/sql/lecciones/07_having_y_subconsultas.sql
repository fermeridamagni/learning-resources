-- ============================================================================
-- 📘 LECCIÓN 07: HAVING y Subconsultas
-- ============================================================================
--
-- Esta lección introduce dos conceptos que llevan tu análisis al siguiente nivel:
--
-- 1. HAVING: Filtrar DESPUÉS de agrupar (WHERE filtra ANTES)
-- 2. Subconsultas: Usar una consulta DENTRO de otra consulta
--
-- ============================================================================


-- ┌─────────────────────────────────────────────────────────────┐
-- │  WHERE vs HAVING — ¿Cuál es la diferencia?                 │
-- │                                                             │
-- │  WHERE  filtra filas INDIVIDUALES antes de agrupar          │
-- │  HAVING filtra GRUPOS después de agrupar                    │
-- │                                                             │
-- │  Ejemplo de la vida real:                                   │
-- │  "De los estudiantes que pasaron el examen (WHERE),         │
-- │   muéstrame solo los grupos con promedio > 90 (HAVING)"     │
-- │                                                             │
-- │  WHERE:  "Solo accidentes con lluvia"                       │
-- │  HAVING: "Solo estados con más de 1000 accidentes"          │
-- └─────────────────────────────────────────────────────────────┘


-- ---------------------------------------------------------------------------
-- EJEMPLO 1: HAVING — Filtrar grupos
-- ---------------------------------------------------------------------------
-- "¿Qué estados tienen más de 1000 accidentes fatales?"
--
-- No podemos usar WHERE aquí porque queremos filtrar por COUNT(*),
-- que es un resultado de la agrupación.
--
-- ❌ WHERE COUNT(*) > 1000    ← ESTO NO FUNCIONA
-- ✅ HAVING COUNT(*) > 1000   ← ESTO SÍ FUNCIONA

SELECT 
    Nombre_de_Estado,
    COUNT(*) AS total_accidentes,
    SUM(Muertes) AS total_muertes
FROM accidentes
GROUP BY Nombre_de_Estado
HAVING COUNT(*) > 1000
ORDER BY total_accidentes DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 2: HAVING con promedio
-- ---------------------------------------------------------------------------
-- "¿Qué estados tienen un promedio de muertes por accidente mayor a 1.1?"
--
-- Esto nos dice en qué estados los accidentes tienden a ser más graves.

SELECT 
    Nombre_de_Estado,
    COUNT(*) AS total_accidentes,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
GROUP BY Nombre_de_Estado
HAVING AVG(Muertes) > 1.1
ORDER BY promedio_muertes DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 3: WHERE + HAVING juntos
-- ---------------------------------------------------------------------------
-- "De los accidentes nocturnos (WHERE), ¿qué estados tienen más de
--  200 accidentes nocturnos (HAVING)?"
--
-- WHERE filtra primero → GROUP BY agrupa → HAVING filtra los grupos

SELECT 
    Nombre_de_Estado,
    COUNT(*) AS accidentes_nocturnos,
    SUM(Muertes) AS muertes_nocturnas
FROM accidentes
WHERE Hora >= 20 OR Hora <= 5
GROUP BY Nombre_de_Estado
HAVING COUNT(*) > 200
ORDER BY accidentes_nocturnos DESC;


-- ---------------------------------------------------------------------------
-- EJEMPLO 4: Causas de accidente que son realmente comunes
-- ---------------------------------------------------------------------------
-- "Muéstrame solo las causas de accidente que aparecen más de 500 veces"

SELECT 
    Causa_del_Accidente,
    COUNT(*) AS total,
    ROUND(AVG(Muertes), 2) AS promedio_muertes
FROM accidentes
GROUP BY Causa_del_Accidente
HAVING COUNT(*) > 500
ORDER BY total DESC;


-- ============================================================================
-- SUBCONSULTAS (Subqueries)
-- ============================================================================
--
-- Una subconsulta es una consulta DENTRO de otra consulta.
-- Es como hacer una pregunta cuya respuesta usas en otra pregunta.
--
-- "¿Cuál es el promedio de muertes?" → 1.08
-- "Muéstrame accidentes CON MÁS muertes que ese promedio"
--
-- En vez de hacer 2 consultas separadas, las combinamos en una.


-- ---------------------------------------------------------------------------
-- EJEMPLO 5: Subconsulta en WHERE
-- ---------------------------------------------------------------------------
-- "Muéstrame los accidentes que tuvieron más muertes que el promedio"
--
-- La subconsulta (SELECT AVG(Muertes) FROM accidentes) calcula el promedio,
-- y la consulta principal usa ese resultado como filtro.

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Causa_del_Accidente
FROM accidentes
WHERE Muertes > (SELECT AVG(Muertes) FROM accidentes)
ORDER BY Muertes DESC
LIMIT 20;

-- 💡 La subconsulta se ejecuta PRIMERO. SQL calcula el promedio,
--    y luego busca todas las filas donde Muertes > ese promedio.


-- ---------------------------------------------------------------------------
-- EJEMPLO 6: Subconsulta para encontrar el estado más peligroso
-- ---------------------------------------------------------------------------
-- "¿Cuáles son los detalles de los accidentes en el estado con más muertes?"
--
-- Paso 1 (subconsulta): ¿Cuál es el estado con más muertes?
-- Paso 2 (consulta principal): Muéstrame los accidentes de ese estado

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Hora, Clima
FROM accidentes
WHERE Nombre_de_Estado = (
    SELECT Nombre_de_Estado
    FROM accidentes
    GROUP BY Nombre_de_Estado
    ORDER BY SUM(Muertes) DESC
    LIMIT 1
)
ORDER BY Muertes DESC
LIMIT 20;


-- ---------------------------------------------------------------------------
-- EJEMPLO 7: Subconsulta con IN
-- ---------------------------------------------------------------------------
-- "Muéstrame accidentes de los 5 estados con más accidentes"
--
-- La subconsulta genera una LISTA de estados, y usamos IN para filtrar.

SELECT Nombre_de_Estado, Nombre_Ciudad, Muertes, Clima, Hora
FROM accidentes
WHERE Nombre_de_Estado IN (
    SELECT Nombre_de_Estado
    FROM accidentes
    GROUP BY Nombre_de_Estado
    ORDER BY COUNT(*) DESC
    LIMIT 5
)
ORDER BY Muertes DESC
LIMIT 30;


-- ---------------------------------------------------------------------------
-- EJEMPLO 8: Subconsulta para comparar con grupos
-- ---------------------------------------------------------------------------
-- "¿Qué accidentes tienen más muertes que el promedio de su estado?"
--
-- ⚠️ Este es un poco más avanzado. Primero, veamos el promedio de Texas:

SELECT ROUND(AVG(Muertes), 2) FROM accidentes WHERE Nombre_de_Estado = 'Texas';

-- Ahora, busquemos accidentes en Texas que superen ese promedio:
SELECT Nombre_Ciudad, Muertes, Causa_del_Accidente
FROM accidentes
WHERE Nombre_de_Estado = 'Texas'
  AND Muertes > (
    SELECT AVG(Muertes) 
    FROM accidentes 
    WHERE Nombre_de_Estado = 'Texas'
  )
ORDER BY Muertes DESC
LIMIT 15;


-- ============================================================================
-- 🧪 EJERCICIOS
-- ============================================================================

-- EJERCICIO 1:
-- ¿Qué condiciones climáticas han causado más de 100 accidentes?
-- Muestra el clima, total de accidentes y total de muertes.
-- (Pista: GROUP BY Clima HAVING COUNT(*) > 100)



-- EJERCICIO 2:
-- ¿Qué ciudades tienen más de 50 accidentes fatales?
-- Muestra nombre de ciudad, estado, total de accidentes y total de muertes.
-- Ordena por total de muertes descendente.



-- EJERCICIO 3:
-- Muestra los accidentes que tuvieron más vehículos automotores
-- que el promedio general.
-- (Pista: WHERE Vehiculos_automotores > (SELECT AVG(...) FROM ...))



-- EJERCICIO 4:
-- ¿Qué horas del día tienen un promedio de muertes superior a 1.1?
-- Muestra hora, total accidentes, promedio muertes.



-- EJERCICIO 5:
-- ¿Qué tipos de ruta (Nombre_Ruta) tienen más de 2000 accidentes?
-- Muestra nombre de ruta, total accidentes, total muertes y
-- promedio de muertes. Ordena por total de muertes descendente.



-- EJERCICIO 6:
-- Muestra los accidentes que ocurrieron en el mes con más muertes.
-- Usa una subconsulta para encontrar ese mes primero.
-- Muestra estado, ciudad, día, hora y muertes. Limita a 20.
-- (Pista: WHERE Mes = (SELECT Mes FROM accidentes GROUP BY Mes
--   ORDER BY SUM(Muertes) DESC LIMIT 1))



-- EJERCICIO 7:
-- ¿Qué estados tienen más de 100 accidentes con peatones (Peatones >= 1)?
-- Muestra estado, total accidentes con peatones y total de muertes
-- en esos accidentes. Ordena por total descendente.
-- (Pista: usa WHERE Peatones >= 1 ANTES de GROUP BY, y HAVING después)



-- EJERCICIO 8 (Desafío):
-- Encuentra los accidentes en California que ocurrieron en horas 
-- donde el promedio general de muertes (todos los estados) es mayor a 1.1.
-- Primero averigua qué horas son esas, luego úsalas como filtro.
-- Muestra ciudad, hora, muertes y causa. Ordena por muertes DESC.
-- (Pista: WHERE Hora IN (SELECT Hora FROM accidentes GROUP BY Hora
--   HAVING AVG(Muertes) > 1.1))



-- ============================================================================
-- 📝 RESUMEN
-- ============================================================================
--
-- Lo que aprendiste:
--
--   HAVING condición   → Filtra GRUPOS (después de GROUP BY)
--   WHERE vs HAVING:
--     WHERE  → filtra filas individuales (ANTES de agrupar)
--     HAVING → filtra grupos (DESPUÉS de agrupar)
--
--   Subconsultas → Una consulta dentro de otra:
--     WHERE col > (SELECT ...)      → Comparar con un valor calculado
--     WHERE col IN (SELECT ...)     → Comparar con una lista calculada
--
-- Orden COMPLETO de las cláusulas:
--
--   SELECT columnas
--   FROM tabla
--   WHERE condición        ← Filtra filas
--   GROUP BY columnas      ← Agrupa
--   HAVING condición       ← Filtra grupos
--   ORDER BY columna
--   LIMIT cantidad
--
-- ➡️ Siguiente: 08_columnas_calculadas.sql
-- ============================================================================
